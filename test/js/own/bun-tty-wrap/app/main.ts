// own/bun-tty-wrap (JS11.4, the util sweep): node:tty (isatty, ReadStream, WriteStream and its colour and cursor functions), Bun.wrapAnsi
// (escape grammar, SGR and hyperlink closing at row breaks, real row widths), and the hashers' lengths.
import tty from "node:tty";
import { isatty, ReadStream, WriteStream } from "node:tty";
import { writeFileSync } from "node:fs";

const show = (label: string, v: any) => console.log(label, JSON.stringify(v));

// node:tty: no descriptor of the sandbox is a terminal; a stream over a file is not isTTY, its size undefined
show("tty exports", [typeof isatty, typeof ReadStream, typeof WriteStream, tty.isatty === isatty]);
show("isatty", [isatty(0), isatty(1), isatty(2), isatty(-1), isatty(1.5), isatty("1" as any), isatty(99)]);
writeFileSync("/tmp/tty-out.txt", "");
import { openSync } from "node:fs";
const fd = openSync("/tmp/tty-out.txt", "w");
const ws: any = new WriteStream(fd);
show("write stream", [ws.isTTY, ws.columns, ws.rows, typeof ws.getWindowSize, ws instanceof WriteStream]);
show("hasColors", [ws.hasColors(), ws.hasColors(2), ws.hasColors(16777216, {})]);
show("depth env", [
  ws.getColorDepth({ FORCE_COLOR: "3" }),
  ws.getColorDepth({ FORCE_COLOR: "0" }),
  ws.getColorDepth({ NO_COLOR: "1" }),
  ws.getColorDepth({ TERM: "xterm-256color" }),
  ws.getColorDepth({ COLORTERM: "truecolor" }),
  ws.getColorDepth({ TERM: "xterm" }),
  ws.getColorDepth({ TERM: "dumb" }),
  ws.getColorDepth({}),
]);
show("hasColors env", [ws.hasColors(256, { TERM: "xterm-256color" }), ws.hasColors(256, { TERM: "xterm" }), ws.hasColors({ TERM: "xterm" })]);
const rs: any = new ReadStream(fd);
show("read stream", [rs.isTTY, rs.isRaw, rs.setRawMode(true) === rs, rs.isRaw]);
for (const bad of [-1, 1.5, undefined, "x"]) {
  try {
    new (WriteStream as any)(bad);
    console.log("no throw", bad);
  } catch (e: any) {
    console.log("invalid fd", String(bad), e.code, e.name);
  }
}

// Bun.wrapAnsi
const esc = (t: string) => t.replace(/[\x7f-\x9f]/g, c => "\\u00" + c.charCodeAt(0).toString(16));
const w = (s: string, n: number, o?: any) => esc(JSON.stringify(Bun.wrapAnsi(s, n, o)));
console.log("wrap basic", w("hello world foo", 8), w("abcdefgh", 3, { hard: true }), w("hello world", 3, { wordWrap: false }));
console.log("wrap trim", w("  hello", 10), w("  hello", 10, { trim: false }), w("hello world", 5, { trim: false }));
console.log("wrap tab", w("\x1b[31m\tab cd", 2), w("\x1b[2J\tab cd", 2), w("\tab cd", 2, { trim: false }));
console.log("wrap sgr", w("\x1b[31mhello world\x1b[39m", 5), w("\x1b[1m\x1b[31mBold Red text\x1b[0m", 5), w("\x1b[38;5;196mRed text here\x1b[0m", 5));
console.log("wrap close codes", w("\x1b[22mabc def", 3), w("\x1b[1mabc def", 3), w("\x1b[42mab\x1b[49mcd ef", 4), w("\x1b[100mabc def", 3));
console.log("wrap link", w("\x1b]8;;file:///a b.txt\x07link text\x1b]8;;\x07", 5));
console.log("wrap link id", w("\x1b]8;id=foo;http://x\x07ab cd\x1b]8;;\x07", 2));
console.log("wrap c1", w("\x9b31mabc def", 3), w("\x9d8;;http://x\x9cab cd", 2), w("\x9b2Kabcdef", 3, { hard: true }));
console.log("wrap abort", w("\x1b]8;;http://x\x18clickable words here", 9), w("ab \x1bPfoo bar\x1b\\cd ef", 5));
console.log("wrap cr", w("AA\rBB\rCC", 100), w("abc\r", 10), w("a\r\nb", 10));
console.log("wrap wide", w("日本語", 4, { hard: true }), w("\x1b[31m日本語\x1b[39m", 4, { hard: true }), w("あいうえお", 4, { hard: true }));
console.log("wrap fused", w("aa ⃣bb cc", 7, { wordWrap: false, trim: false }), w("؀ \u{1F44D}\u{1F3FF}ab cd", 7), w("aa\tz ️bb cc", 8, { wordWrap: false }));
console.log("wrap columns", w("hello world", 0), w("hello world", Infinity), w("hello world", NaN), w("hello world", -5));
console.log("wrap fits", w("  a  b  ", 20), w("a  b", 20, { trim: false }));

// the hashers: one required argument, a String-object encoding converted before the input is read
show("hash lengths", [Bun.hash.length, Bun.hash.wyhash.length, Bun.hash.crc32.length, Object.values(Bun.hash).every((f: any) => f.length === 1)]);
{
  const buf = new Uint8Array(1024).fill(7);
  const enc: any = new String("hex");
  enc.toString = () => {
    buf.buffer.transfer(0);
    return "hex";
  };
  show("hash detaches input", [Bun.SHA256.hash(buf, enc), buf.byteLength]);
  const h = new Bun.SHA1().update("a");
  const input: any = new String("b");
  input.toString = () => {
    h.digest();
    return "b";
  };
  try {
    h.update(input);
  } catch (e: any) {
    show("update after digest", e.message);
  }
}
