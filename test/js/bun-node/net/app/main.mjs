// node:net (doc/js/SPEC.md §17.2's JS10.13): the address helpers, a server and a client on loopback (an echo with the
// half-close: the client's end is the server's 'end', its reply's end the client's), events in Node's order, the server's
// close after its last connection, fetch's idle connection closed when the server ends it (the server sees its 'end'), and a
// connection outside loopback refused by the sandbox.
import net from "node:net";
const log = [];
console.log(net.isIP("127.0.0.1"), net.isIP("::1"), net.isIP("x"), net.isIPv4("1.2.3.4"), net.isIPv6("1.2.3.4"));
const bl = new net.BlockList();
bl.addSubnet("10.0.0.0", 8);
bl.addAddress("::1", "ipv6");
console.log(bl.check("10.1.2.3"), bl.check("11.0.0.1"), bl.check("::1", "ipv6"));
const sa = new net.SocketAddress({ address: "127.0.0.1", port: 80 });
console.log(sa.address, sa.port, sa.family);

const server = net.createServer(sock => {
  let got = "";
  sock.setEncoding("utf8");
  sock.on("data", d => (got += d));
  sock.on("end", () => {
    log.push("server end " + got);
    sock.end("echo:" + got);
  });
  sock.on("close", () => log.push("server close"));
});
await new Promise(r => server.listen(0, "127.0.0.1", r));
const { port, family, address } = server.address();
console.log(address, family, port > 0, server.listening);
const reply = await new Promise((resolve, reject) => {
  const c = net.connect(port, "127.0.0.1");
  let r = "";
  c.on("connect", () => {
    log.push("client connect " + (c.remoteAddress === "127.0.0.1") + " " + (c.remotePort === port));
    c.write("hi");
    c.end("bye");
  });
  c.on("data", d => (r += d));
  c.on("end", () => log.push("client end"));
  c.on("close", hadError => {
    log.push("client close " + hadError);
    resolve(r);
  });
  c.on("error", reject);
});
console.log(reply);
await new Promise(r => server.close(r));
console.log(log.sort().join(" | "));

let rawEnd = false;
const raw = net.createServer(sock => {
  sock.once("data", () => sock.end("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nok"));
  sock.on("end", () => (rawEnd = true));
});
await new Promise(r => raw.listen(0, "localhost", r));
const res = await fetch(`http://localhost:${raw.address().port}/`);
console.log(res.status, await res.text());
await new Promise(r => raw.close(r));
console.log("the server saw the idle connection end:", rawEnd);

const out = net.connect(80, "10.0.0.1");
const err = await new Promise(r => out.on("error", r));
console.log(err.code, out.destroyed);
