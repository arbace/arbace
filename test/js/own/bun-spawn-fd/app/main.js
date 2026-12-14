// JS11.4 QE (filesink.test.ts): a child's standard streams that are open files of its parent's. A number is a descriptor of the
// guest's own table (a file it opened, one end of createSocketPair): the child gets that open file, with its access and its
// position; a number the table does not hold is EBADF in spawn and spawnSync, whatever the host's process has open under it.
// "inherit" is the stream itself: what a child writes after its parent ended still arrives. A sink over a socket given as the
// standard output (flush's promise, EPIPE), Bun.file(fd) reading a socket to its end, and closeStdinWriter.
const fs = require("fs");
const cp = require("child_process");
const { createSocketPair, subprocessInternals } = require("bun:internal-for-testing");
const bun = process.execPath;
const code = f => {
  try {
    const v = f();
    return "ok " + v;
  } catch (e) {
    return (e.code ?? "") + " " + e.name + ": " + e.message;
  }
};
const text = s => new Response(s).text();
const read = p => fs.readFileSync(p, "utf8");

// a file the guest opened: the child writes to it at the one position the two share
const out = fs.openSync("/tmp/out.txt", "w");
fs.writeSync(out, "parent, before\n");
let p = Bun.spawn({ cmd: [bun, "-e", "console.log('child')"], stdout: out, stderr: "pipe" });
console.log("the stream is the number:", p.stdout === out, "stdio:", p.stdio[1] === out);
console.log("exit:", await p.exited, JSON.stringify(await text(p.stderr)));
fs.writeSync(out, "parent, after\n");
let r = Bun.spawnSync({ cmd: [bun, "-e", "console.log('sync child'); console.error('its error')"], stdout: out, stderr: out });
console.log("sync:", r.exitCode, r.stdout === out, r.stderr === out);
r = cp.spawnSync(bun, ["-e", "console.log('node child')"], { stdio: ["ignore", out, "inherit"] });
console.log("child_process:", r.status, r.stdout);
fs.closeSync(out);
console.log(read("/tmp/out.txt"));

// as the standard input, from where the parent's reading stopped
const inp = fs.openSync("/tmp/out.txt", "r");
fs.readSync(inp, Buffer.alloc(8));
r = Bun.spawnSync({ cmd: [bun, "-e", "console.log(JSON.stringify((await Bun.stdin.text()).slice(0, 14)))"], stdin: inp, stdout: "pipe" });
console.log("stdin:", r.stdout.toString().trim(), "the parent is at its end:", fs.readSync(inp, Buffer.alloc(8)));

// a descriptor opened to read stays one
r = Bun.spawnSync({
  cmd: [bun, "-e", "try { require('fs').writeSync(1, 'x'); } catch (e) { console.error(e.code); }"],
  stdout: inp, stderr: "pipe",
});
console.log("read-only:", r.stderr.toString().trim(), "unchanged:", read("/tmp/out.txt").startsWith("parent, before"));
fs.closeSync(inp);

// the host's process has descriptors of its own from 3 on (its executable's, its event loop's): none can be given, nor one closed
const probe = [bun, "-e", "console.log('ran')"];
let given = 0;
const refusals = new Set();
for (let fd = 3; fd < 40; fd++) {
  for (const f of [() => Bun.spawn({ cmd: probe, stdout: fd }), () => Bun.spawnSync({ cmd: probe, stderr: fd }), () => Bun.spawn({ cmd: probe, stdin: fd })]) {
    try {
      f();
      given++;
    } catch (e) {
      refusals.add([e.code, e.errno, e.syscall, e.message].join(" "));
    }
  }
}
console.log("host numbers given:", given, [...refusals].join(" | "));
// the child holds its three alone
const other = fs.openSync("/tmp/out.txt", "r");
r = Bun.spawnSync({ cmd: [bun, "-e", "const fs = require('fs'); console.log(fs.readdirSync('/proc/self/fd').join()); try { fs.fstatSync(" + other + "); } catch (e) { console.log(e.code); }"], stdout: "pipe" });
console.log("the child's:", r.stdout.toString().trim().split("\n").join(" "));
fs.closeSync(other);
for (const o of [{ stdout: -1 }, { stdout: 0 }, { stdin: 1 }, { stderr: 2147483647 }]) console.log(JSON.stringify(o), code(() => Bun.spawn({ cmd: probe, ...o })));

// inherit: the grandchild writes once its parent has ended (the flag is written then)
p = Bun.spawn({
  cmd: [bun, "-e", `
    Bun.spawn([process.execPath, "-e", "const fs = require('fs'); while (!fs.existsSync('/tmp/flag')) Bun.sleepSync(2); console.log('after the parent ended'); console.error('on its error too')"],
      { stdout: "inherit", stderr: 1 }).unref();
    console.log("the parent ends");
  `],
  stdout: "pipe", stderr: "inherit",
});
const said = text(p.stdout);
console.log("parent:", await p.exited);
fs.writeFileSync("/tmp/flag", "");
console.log(await said);
r = Bun.spawnSync({ cmd: [bun, "-e", "console.log('straight to the output')"], stdout: "inherit" });
console.log("inherited:", r.stdout, r.exitCode);

// a socket as the child's output: read to its end by the parent
const pair = () => {
  const [a, b] = createSocketPair();
  return { a, b };
};
let s = pair();
p = Bun.spawn({ cmd: [bun, "-e", "const w = Bun.stdout.writer(); w.write('over '); w.write('a socket'); await w.end()"], stdout: s.b });
fs.closeSync(s.b);
console.log("socket:", await Bun.file(s.a).text(), await p.exited);
fs.closeSync(s.a);
// its reader gone: flush() throws
s = pair();
fs.closeSync(s.a);
p = Bun.spawn({ cmd: [bun, "-e", "const w = Bun.stdout.writer(); w.write('x'); try { w.flush(); } catch (e) { console.error(e.code); }"], stdout: s.b, stderr: "pipe" });
console.log("reader gone:", (await text(p.stderr)).trim(), await p.exited);
fs.closeSync(s.b);
// full: flush() and end() answer promises, settled once the reader has made room; a body too
for (const [what, script] of [
  ["flush", "const w = Bun.stdout.writer(); w.write('tail'); const f = w.flush(); console.error(f instanceof Promise); f.then(n => console.error('settled', n));"],
  ["end", "const w = Bun.stdout.writer(); w.write('tail'); const f = w.end(); console.error(f instanceof Promise); f.then(n => console.error('settled', n));"],
  ["body", "const f = Bun.write(Bun.stdout, new Response(new ReadableStream({ start(c) { c.enqueue('ta'); c.enqueue('il'); c.close(); } }))); console.error(true); f.then(n => console.error('settled', n));"],
]) {
  s = pair();
  const filler = Buffer.alloc(65536, 46);
  let filled = 0;
  try {
    for (;;) filled += fs.writeSync(s.b, filler);
  } catch (e) {
    if (e.code !== "EAGAIN") throw e;
  }
  p = Bun.spawn({ cmd: [bun, "-e", script], stdout: s.b, stderr: "pipe" });
  fs.closeSync(s.b);
  const reader = p.stderr.getReader();
  let err = new TextDecoder().decode((await reader.read()).value);
  const got = Buffer.from(await Bun.file(s.a).bytes());
  for (;;) {
    const { done, value } = await reader.read();
    if (done) break;
    err += new TextDecoder().decode(value);
  }
  console.log("full,", what + ":", JSON.stringify(err), got.length - filled, got.subarray(filled).toString(), await p.exited);
  fs.closeSync(s.a);
}

// closeStdinWriter: the pipe's end, whether proc.stdin was read or not
const untilEnd = { cmd: [bun, "-e", "process.stdin.on('data', () => {}).on('end', () => process.exit(7))"], stdin: "pipe", stdout: "ignore", stderr: "ignore" };
p = Bun.spawn(untilEnd);
console.log("closed:", subprocessInternals.closeStdinWriter(p), typeof p.stdin, subprocessInternals.closeStdinWriter(p), await p.exited);
p = Bun.spawn(untilEnd);
const sink = p.stdin;
console.log("closed:", subprocessInternals.closeStdinWriter(p), p.stdin === sink, await p.exited);
p = Bun.spawn({ ...untilEnd, stdin: "ignore" });
console.log("no pipe:", subprocessInternals.closeStdinWriter(p), await p.exited);
console.log("no child:", code(() => subprocessInternals.closeStdinWriter({})));
