// JS11.4 STREAM: process.stdin, process.stdout and process.stderr are Node streams: stdin.pipe(stdout) gives what went in, a
// Transform between them too, with console's lines in their order; the first look makes them, a script that does not read its
// input ends though the input stays open (untouched, paused, unref'd), one that reads ends at its end; writes just before
// process.exit and in an "exit" listener arrive; a reader that left is one EPIPE 'error'.
import { Readable, Writable } from "node:stream";

const run = async (code: string, input: "open" | string | Uint8Array, read?: (out: ReadableStream<Uint8Array>) => any) => {
  const p = Bun.spawn({ cmd: [process.execPath, "-e", code], stdin: "pipe", stdout: "pipe", stderr: "pipe" });
  if (input !== "open") {
    p.stdin.write(input);
    await p.stdin.end();
  }
  const out = read ? await read(p.stdout) : await p.stdout.bytes();
  const err = await p.stderr.text();
  return { out, err, code: await p.exited };
};
const said = async (code: string, input: string) => {
  const r = await run(code, input);
  return JSON.stringify(Buffer.from(r.out).toString()) + " " + r.code + (r.err ? " " + JSON.stringify(r.err) : "");
};

console.log("streams:", process.stdin instanceof Readable, process.stdout instanceof Writable, process.stderr instanceof Writable, process.stdout.fd);
const big = new Uint8Array(3_000_001).map((_, i) => i * 7);
const r = await run("process.stdin.pipe(process.stdout)", big);
console.log("stdin.pipe(stdout):", r.out.length, Buffer.compare(r.out, big) === 0, r.code);
console.log("through a Transform:", await said(`
  const { Transform } = require("node:stream");
  console.log("first");
  const up = new Transform({ transform(c, e, cb) { cb(null, String(c).toUpperCase()); } });
  process.stdin.pipe(up).pipe(process.stdout);
  process.stdin.on("end", () => setImmediate(() => { process.stdout.write("after "); console.log("the end"); }));`, "some text\n"));
console.log("lines:", await said("process.stdin.setEncoding('utf8'); let s = ''; process.stdin.on('data', c => s += c); process.stdin.on('end', () => console.log(s.split('\\n').length))", "1\n2\n3"));
console.log("iterated:", await said("for await (const c of process.stdin) console.log(c.constructor.name, String(c))", "x"));
console.log("untouched:", await said("process.stdin; console.log('done')", "open"));
console.log("unref'd:", await said("process.stdin.on('data', () => {}).unref(); console.log('done')", "open"));
console.log("paused:", await said("process.stdin.on('data', () => {}); process.stdin.pause(); console.log('done')", "open"));
console.log("at the exit:", await said(`
  process.on("exit", () => { process.stdout.write("listener\\n"); });
  console.log("log"); process.stdout.write("write "); process.stderr.write(""); process.stdout.write("6f6e0a", "hex"); process.exit(3);`, ""));
console.log("callbacks:", await said("process.stdout.write('a', () => process.stdout.write('b', 'utf8', () => process.stdout.end('c\\n', () => console.log('finished'))))", ""));
const gone = await run(`
  let n = 0;
  process.stdout.on("error", e => { console.error("error", ++n, e.code, e.syscall); });
  const line = Buffer.alloc(16 * 1024, "x");
  let i = 0;
  (function more() { process.stdout.write(line); if (++i < 200) setTimeout(more, 1); else console.error("alive"); })();`, "", async (out) => {
  const reader = out.getReader();
  await reader.read();
  await reader.cancel();
});
console.log("the reader left:", JSON.stringify(gone.err), gone.code);
