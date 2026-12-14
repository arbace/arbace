import { connect } from "node:net";

// wire: the requests' bytes written at once on one connection, the last asking for its close: every byte the server sent, its Date
// masked. A response whose framing is not what it says leaves bytes before the next status line, or takes some of them
export function wire(port: number, ...requests: string[]): Promise<string> {
  return new Promise((resolve, reject) => {
    const parts: Buffer[] = [];
    const s = connect(port, "127.0.0.1", () => {
      s.write(requests.map((r, i) => r.replace("\n", " HTTP/1.1\r\nHost: x\r\n").replace(/([^\r])\n/g, "$1\r\n") + (i === requests.length - 1 ? "Connection: close\r\n" : "") + "\r\n").join(""));
    });
    s.on("data", (d: Buffer) => parts.push(d));
    s.on("error", reject);
    s.on("close", () => resolve(Buffer.concat(parts).toString("latin1").replace(/^date: .*\r\n/gim, "")));
  });
}
// show: the responses as text, CRLF a line's end and the body's end marked
export const show = (name: string, text: string) => console.log("--- " + name + "\n" + text.replace(/\r\n/g, "\n") + "|");
