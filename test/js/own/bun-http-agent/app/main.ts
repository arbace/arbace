// JS11.4 slice NPM: node:http's Agent as Node's http.md states it for the agents npm packages build on it: a request is given to its
// agent's addRequest, which asks createSocket(req, options, cb) for a socket (a subclass overrides it, and answers later, with an
// error, or with an agent that takes the request on), the options carrying the request's host and port (and its protocol, which this host adds so that an agent can tell http from https); a socket that is
// not writable (new net.Socket({ writable: false }) filled with a canned reply) is read from and never written to; a response that is
// whole before the peer's end is a response, not a hang up.
import http from "node:http";
import net from "node:net";
const out: string[] = [];
const say = (k: string, v: unknown) => out.push(k + ": " + JSON.stringify(v));

const origin = http.createServer((req, res) => res.end("origin " + req.url));
await new Promise<void>(r => origin.listen(0, "127.0.0.1", r));
const port = (origin.address() as net.AddressInfo).port;

const get = (options: any, lateEnd = false) =>
  new Promise<any>(resolve => {
    const events: string[] = [];
    const req = http.request(options, res => {
      let body = "";
      res.on("data", d => (body += d));
      res.on("end", () => events.push(`response ${res.statusCode} ${JSON.stringify(body)}`));
    });
    req.on("error", e => events.push("error " + (e as any).code));
    req.on("close", () => setTimeout(() => resolve(events), 30));
    if (lateEnd) setTimeout(() => req.end(), 50);
    else req.end();
  });

// 1. createSocket overridden: called once for the request, with its host, port and protocol, answered after a tick
class Late extends http.Agent {
  calls: any[] = [];
  createSocket(req: any, options: any, cb: any) {
    this.calls.push([options.host, options.port === port, options.protocol, typeof req.setHeader]);
    setTimeout(() => cb(null, net.connect(port, "127.0.0.1")), 10);
  }
}
const late = new Late();
say("late socket", [await get({ host: "127.0.0.1", port, path: "/a", agent: late }), late.calls]);

// 2. createSocket's error is the request's
class Failing extends http.Agent {
  createSocket(_req: any, _options: any, cb: any) {
    cb(Object.assign(new Error("no socket for you"), { code: "ENOSOCKET" }));
  }
}
say("createSocket error", await get({ host: "127.0.0.1", port, path: "/b", agent: new Failing() }));

// 3. an agent that hands the request to another agent
class Handoff extends http.Agent {
  other = new http.Agent();
  createSocket(_req: any, _options: any, cb: any) {
    cb(null, this.other);
  }
}
say("handed on", await get({ host: "127.0.0.1", port, path: "/c", agent: new Handoff() }));

// 4. createConnection alone, as before (the default createSocket)
class Plain extends http.Agent {
  createConnection(options: any) {
    return net.connect(options.port, "127.0.0.1");
  }
}
say("createConnection", await get({ host: "example.test", port, path: "/d", agent: new Plain() }));

// 5. a detached socket that is not writable, filled with a reply: read from, never written to
class Replay extends http.Agent {
  wrote = 0;
  delay = 0;
  createSocket(req: any, _options: any, cb: any) {
    const s = new net.Socket({ writable: false });
    const w = s.write.bind(s);
    (s as any).write = (...a: any[]) => (this.wrote++, w(...a));
    req.once("socket", (sock: any) =>
      setTimeout(() => {
        sock.push('HTTP/1.1 407 Proxy Authentication Required\r\nProxy-Authenticate: Basic realm="t"\r\nContent-Length: 0\r\n\r\n');
        sock.push(null);
      }, this.delay),
    );
    cb(null, s);
  }
}
const replay = new Replay();
const ev = await get({ host: "example.test", port: 80, path: "/", agent: replay });
const replayLate = new Replay();
replayLate.delay = 150;
const evLate = await get({ host: "example.test", port: 80, path: "/", agent: replayLate }, true);
say("replayed reply", [ev, replay.wrote, evLate, replayLate.wrote]);
say("not writable", [new net.Socket({ writable: false }).writable, new net.Socket({ readable: false }).readable, new net.Socket().writable]);

// 6. a plain request still reuses and works
say("default agent", await get({ host: "127.0.0.1", port, path: "/e" }));

// 7. a whole response with the peer's end right behind it
const closer = net.createServer(s => {
  s.on("error", () => {});
  s.once("data", () => s.end("HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok"));
});
await new Promise<void>(r => closer.listen(0, "127.0.0.1", r));
say("whole before end", await get({ host: "127.0.0.1", port: (closer.address() as net.AddressInfo).port, path: "/f", agent: false }));
closer.close();
origin.close();
console.log(out.join("\n"));
