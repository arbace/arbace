// Unix-domain sockets inside the sandbox's read-write mounts (doc/js/SPEC.md §17.4, JS11.4 U; the user's JSS87 (a), 2026-12-13):
// Bun.serve's, Bun.listen's and Bun.connect's unix, fetch's unix (the request's and a FetchSession's, a relative path against the
// working directory at fetch(), the keep-alive pool keyed by the socket's path, a redirect that leaves the socket), node:net's
// path (Server.listen, address(), connect) and node:http's socketPath; a path past sun_path's 107 bytes; the sandbox's answers
// elsewhere: ENOENT outside the mounts (JSS82 (a): the sandbox absent there), EROFS for a server and EACCES for a client in a
// read-only mount, ENAMETOOLONG for a name past 107 bytes; the abstract namespace the run's own (JSS92 (a)): its servers and
// clients, a child Bun process's too, see each other, the host's abstract sockets never ("\0arbace-host-probe", which the
// controls' check makes on the host). /app is read-only, /tmp read-write.
import net from "node:net";
import http from "node:http";
import { mkdirSync, writeFileSync } from "node:fs";

const out: string[] = [];
const say = (...a: any[]) => out.push(a.join(" "));
const code = (e: any) => (e && e.code) || String(e);
mkdirSync("/tmp/s", { recursive: true });

// Bun.serve over a unix socket, fetched over it: the request's unix, whatever the URL's host; no port and no hostname
{
  using server = Bun.serve({
    unix: "/tmp/s/serve.sock",
    async fetch(req) {
      const u = new URL(req.url);
      if (u.pathname === "/away") return Response.redirect("http://127.0.0.1:" + tcp.port + "/landed", 302);
      return new Response("unix " + req.method + " " + u.pathname + u.search + " host " + req.headers.get("host") + " body " + (await req.text()));
    },
  });
  using tcp = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: req => new Response("tcp " + new URL(req.url).pathname) });
  say("serve: address", server.address, "port", server.port, "hostname", server.hostname, "url", server.url.href);
  say("fetch:", await (await fetch("http://anything.invalid/x?y=1", { unix: "/tmp/s/serve.sock" })).text());
  say("fetch POST:", await (await fetch("http://localhost/p", { method: "POST", body: "abc", unix: "/tmp/s/serve.sock" })).text());
  // a relative path is resolved against the working directory at fetch()
  process.chdir("/tmp/s");
  const p = fetch("http://localhost/rel", { unix: "serve.sock" });
  process.chdir("/app");
  say("fetch relative:", await (await p).text());
  // a FetchSession's unix
  using session = new Bun.FetchSession({ unix: "/tmp/s/serve.sock" });
  say("session:", await (await fetch("http://origin.invalid/s", { session })).text());
  // a redirect leaves the socket: the next hop is the Location's origin
  const r = await fetch("http://localhost/away", { unix: "/tmp/s/serve.sock" });
  say("redirect:", r.redirected, r.url.replace(/:\d+\//, ":PORT/"), await r.text());
  // node:http's socketPath
  const body = await new Promise<string>((resolve, reject) => {
    const req = http.request({ socketPath: "/tmp/s/serve.sock", path: "/node", method: "POST" }, res => {
      let d = "";
      res.on("data", c => (d += c));
      res.on("end", () => resolve(res.statusCode + " " + d));
    });
    req.on("error", reject);
    req.end("xyz");
  });
  say("node:http:", body);
}

// the keep-alive pool is keyed by the socket's path: two servers, one URL; each over one connection
{
  const conns = { a: 0, b: 0 };
  const open: any[] = [];
  const mk = (name: "a" | "b") =>
    Bun.listen({
      unix: "/tmp/s/" + name + ".sock",
      socket: {
        open(s) { conns[name]++; open.push(s); },
        data(s, d) {
          if (d.toString("latin1").includes("\r\n\r\n")) s.write("HTTP/1.1 200 OK\r\nContent-Length: 1\r\n\r\n" + name);
        },
      },
    });
  using a = mk("a");
  using b = mk("b");
  const got: string[] = [];
  for (let i = 0; i < 3; i++) for (const n of ["a", "b"]) got.push(await (await fetch("http://localhost/k", { unix: "/tmp/s/" + n + ".sock" })).text());
  say("pool:", got.join(""), "connections", conns.a, conns.b, "listener", a.unix, a.port, a.hostname);
  for (const s of open) s.end();
}

// Bun.listen and Bun.connect: an echo over a unix socket
{
  using l = Bun.listen({ unix: "/tmp/s/echo.sock", socket: { data(s, d) { s.write("echo " + d); s.end(); } } });
  const got = await new Promise<string>((resolve, reject) => {
    let d = "";
    Bun.connect({ unix: "/tmp/s/echo.sock", socket: { open(s) { s.write("hi"); }, data(_s, c) { d += c; }, close() { resolve(d); } } }).catch(reject);
  });
  say("Bun.connect:", got);
}

// node:net: listen(path), address(), connect(path)
{
  const accepted: net.Socket[] = [];
  const srv = net.createServer(s => (accepted.push(s), s.end("net " + s.remoteAddress)));
  await new Promise<void>(r => srv.listen("/tmp/s/net.sock", () => r()));
  say("net address:", JSON.stringify(srv.address()));
  const got = await new Promise<string>((resolve, reject) => {
    const c = net.connect("/tmp/s/net.sock");
    let d = "";
    c.on("data", x => (d += x));
    c.on("end", () => (c.destroy(), resolve(d)));
    c.on("error", reject);
  });
  say("net.connect:", got);
  for (const s of accepted) s.destroy();
  srv.close();
}

// a path past sun_path's 107 bytes: through its directory's descriptor; a name past them: ENAMETOOLONG
{
  let dir = "/tmp/s";
  while (dir.length < 120) dir += "/" + "d".repeat(30);
  mkdirSync(dir, { recursive: true });
  const unix = dir + "/long.sock";
  using server = Bun.serve({ unix, fetch: () => new Response("long ok") });
  say("long path:", unix.length, await (await fetch("http://localhost/", { unix })).text());
  try {
    Bun.serve({ unix: "/tmp/s/" + "n".repeat(108), fetch: () => new Response("") });
    say("long name: served");
  } catch (e) {
    say("long name:", code(e), /too long/.test((e as Error).message));
  }
}

// the abstract namespace, the run's own: Bun.serve and fetch, node:net, a child Bun process's client; the host's never
{
  using server = Bun.serve({ unix: "\0arbace-u", fetch: req => new Response("abstract " + new URL(req.url).pathname) });
  say("abstract serve: url", server.url.href, "address", JSON.stringify(server.address), "port", server.port);
  say("abstract fetch:", await (await fetch("http://localhost/a", { unix: "\0arbace-u" })).text());
  const accepted: net.Socket[] = [];
  const srv = net.createServer(s => (accepted.push(s), s.end("abstract net")));
  await new Promise<void>(r => srv.listen("\0arbace-net", () => r()));
  const got = await new Promise<string>((resolve, reject) => {
    const c = net.connect("\0arbace-net");
    let d = "";
    c.on("data", x => (d += x));
    c.on("end", () => (c.destroy(), resolve(d)));
    c.on("error", reject);
  });
  say("abstract net.connect:", got);
  for (const s of accepted) s.destroy();
  srv.close();
  const child = Bun.spawn({
    cmd: [process.execPath, "-e", 'console.log(await (await fetch("http://localhost/child", { unix: "\\0arbace-u" })).text())'],
    stdout: "pipe",
    stderr: "pipe",
  });
  const [out1, err1, st] = await Promise.all([child.stdout.text(), child.stderr.text(), child.exited]);
  say("abstract from a child:", out1.trim(), err1.trim(), st);
  try {
    Bun.serve({ unix: "\0" + "n".repeat(108), fetch: () => new Response("") });
    say("abstract long name: served");
  } catch (e) {
    say("abstract long name:", code(e));
  }
}

// the sandbox's answers elsewhere
{
  const tries: [string, () => any][] = [
    ["serve outside the mounts", () => Bun.serve({ unix: "/outside/x.sock", fetch: () => new Response("") })],
    ["serve at the root", () => Bun.serve({ unix: "/root.sock", fetch: () => new Response("") })],
    ["serve in a read-only mount", () => Bun.serve({ unix: "/app/x.sock", fetch: () => new Response("") })],
    ["serve where no directory is", () => Bun.serve({ unix: "/tmp/nodir/x.sock", fetch: () => new Response("") })],
    ["listen outside the mounts", () => Bun.listen({ unix: "/outside.sock", socket: { data() {} } })],
  ];
  for (const [name, f] of tries) {
    try {
      const s = f();
      say(name + ": listening");
      s.stop(true);
    } catch (e) {
      say(name + ":", code(e), (e as any).syscall, (e as Error).message.includes("no such file or directory") || (e as Error).message.includes("read-only"));
    }
  }
  writeFileSync("/tmp/s/plain", "not a socket");
  for (const unix of ["/outside.sock", "/root.sock", "/app/main.ts", "/tmp/s/missing.sock", "/tmp/s/plain", "\0arbace-u", "\0arbace-host-probe"]) {
    const f = await fetch("http://localhost/", { unix }).then(r => "answered " + r.status, e => code(e));
    const c = await Bun.connect({ unix, socket: { data() {} } }).then(s => (s.end(), "connected"), e => code(e));
    const n = await new Promise<string>(resolve => {
      const s = net.connect(unix);
      s.on("connect", () => (s.destroy(), resolve("connected")));
      s.on("error", e => resolve(code(e)));
    });
    say("connect " + JSON.stringify(unix) + ": fetch", f, "Bun.connect", c, "net", n);
  }
  const srv = net.createServer(() => {});
  const e = await new Promise<any>(r => { srv.once("error", r); srv.once("listening", () => r(null)); srv.listen("/app/n.sock"); });
  say("net listen in a read-only mount:", code(e), e && e.syscall);
  srv.close();
}

console.log(out.join("\n"));
