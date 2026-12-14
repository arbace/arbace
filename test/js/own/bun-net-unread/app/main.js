// JS11.4: a node:net server that answers without reading the request: once both ends have finished, the connection no longer keeps
// the program running, though nobody read what it holds (it never exited). What came before the end stays readable, the server's
// 'close' still waits for the sockets, and a socket with one end open holds the program as before.
import net from "node:net";
import { once } from "node:events";

const conns = [];
const answer = "HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok";
const server = net.createServer(s => { conns.push(s); s.on("error", () => {}); s.end(answer); });
server.listen(0, "127.0.0.1");
await once(server, "listening");
const { port } = server.address();
for (let i = 0; i < 3; i++) console.log("fetch", await fetch(`http://127.0.0.1:${port}/${i}`, { keepalive: false }).then(r => r.text()));

// the first's request is read after the connection's end
await Bun.sleep(100);
const late = conns[0];
const closed = once(late, "close");
console.log("read late:", String(late.read()).split("\r\n")[0], "destroyed", late.destroyed);
late.resume();
await closed;
console.log("closed, destroyed", late.destroyed);

// a connection whose client has not finished yet holds the program until it has
const half = net.connect({ port, host: "127.0.0.1", allowHalfOpen: true });
half.resume();
await once(half, "end");
console.log("the server's end alone");
server.close(() => console.log("the server's close: not while two sockets are unread"));
setTimeout(() => half.end(() => console.log("the client's end")), 50).unref();
process.on("exit", c => console.log("exit", c, conns.slice(1).map(s => s.readyState + " " + s.destroyed).join(", ")));
