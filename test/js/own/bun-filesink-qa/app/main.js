// JS11.4 QA (filesink.test.ts, bun-write.test.js): the guest's /proc/self/fd (JSS99 (a), the user 2026-12-13): /proc lists self,
// /proc/self lists fd, /proc/self/fd the Bun host's own descriptor table alone (0, 1, 2 and what the guest opened, nothing of the
// host's), each a link to the guest path it was opened at; the rest of /proc absent. /dev/full beside /dev/null: a write is
// ENOSPC, a read zeros. FileSink as Bun's tests state it: the bytes held until flush(), the high water mark, the end of the tick
// or the process's exit (after the "exit" listeners); end() and close() detach the sink; start() re-points it, its options
// checked; the class not constructible; fileSinkInternals.liveCount; a socket's sink and stream (createSocketPair); a child's stdin
// pipe's backpressure. Bun.write into a sliced destination, and a body streamed into a file.
const fs = require("fs");
const { fileSinkInternals } = require("bun:internal-for-testing");
const code = f => {
  try {
    const v = f();
    return "ok " + v;
  } catch (e) {
    return (e.code ?? "") + " " + (e.syscall ?? "") + " " + e.message.split(".")[0];
  }
};

// the view: the guest's table alone (the driver holds its executable, the tree and more: none of them shows)
console.log("proc:", fs.readdirSync("/proc").join(","), fs.readdirSync("/proc/self").join(","));
console.log("fds at start:", fs.readdirSync("/proc/self/fd").join(","));
fs.mkdirSync("/tmp/qa", { recursive: true });
const fd = fs.openSync("/tmp/qa/a.txt", "w");
console.log("fds open:", fs.readdirSync("/proc/self/fd").join(","), fs.readlinkSync("/proc/self/fd/" + fd));
console.log("lstat link:", fs.lstatSync("/proc/self/fd/" + fd).isSymbolicLink(), "stat file:", fs.statSync("/proc/self/fd/" + fd).isFile());
console.log("std link:", code(() => fs.readlinkSync("/proc/self/fd/1")));
fs.closeSync(fd);
console.log("fds closed:", fs.readdirSync("/proc/self/fd").join(","));
for (const p of ["/proc/self/environ", "/proc/self/maps", "/proc/1", "/proc/self/cwd", "/proc/self/fd/" + fd]) {
  console.log("absent", p, code(() => fs.statSync(p)));
}

// /dev/full
console.log("full write:", code(() => fs.writeFileSync("/dev/full", "x")));
const ffd = fs.openSync("/dev/full", "r");
const zeros = Buffer.alloc(4, 7);
fs.readSync(ffd, zeros);
fs.closeSync(ffd);
console.log("full read:", [...zeros].join(","));

// FileSink
const base = fileSinkInternals.liveCount();
const w = Bun.file("/tmp/qa/sink.txt").writer({ highWaterMark: 1024 });
console.log("opened at writer():", fs.existsSync("/tmp/qa/sink.txt"), "live:", fileSinkInternals.liveCount() - base);
console.log("write:", w.write("héllo "), "held:", fs.readFileSync("/tmp/qa/sink.txt", "utf8").length);
console.log("flush:", w.flush(), "on disk:", fs.readFileSync("/tmp/qa/sink.txt", "utf8"));
w.write("first ");
w.start({ path: "/tmp/qa/moved.txt" });
w.write("second");
console.log("end:", w.end(), "moved:", fs.readFileSync("/tmp/qa/moved.txt", "utf8"), "live:", fileSinkInternals.liveCount() - base);
console.log("after end:", code(() => w.write("x")), "|", code(() => w.flush()), "|", String(w.end()));
const v = Bun.file("/tmp/qa/v.txt").writer();
console.log("bad path:", code(() => v.start({ path: 123 })));
console.log("bad fd:", code(() => v.start({ fd: "3" })));
console.log("getter closes:", code(() => v.start({ get path() { v.close(); return "/tmp/qa/w.txt"; } })));
const C = v.constructor;
console.log("construct:", code(() => new C()), "|", code(() => C()));
console.log("live after close:", fileSinkInternals.liveCount() - base);

// a sliced destination: at most its window, at its start
fs.writeFileSync("/tmp/qa/dst.bin", "DDDDDDDDDD");
const rfd = fs.openSync("/tmp/qa/dst.bin", "r+");
Bun.write(Bun.file(rfd).slice(2, 5), "SSSSSSSS").then(async n => {
  fs.closeSync(rfd);
  console.log("fd slice:", n, fs.readFileSync("/tmp/qa/dst.bin", "utf8"));
  console.log("path slice:", await Bun.write(Bun.file("/tmp/qa/dst.bin").slice(0, 4), "PPPPPPPP"), fs.readFileSync("/tmp/qa/dst.bin", "utf8"));
  // a socket's sink (createSocketPair): a write the socket cannot take whole answers a promise, settled with the chunk's bytes
  // once a reader drained it; a read that would wait is EAGAIN; with the reader gone the outstanding promise rejects (EPIPE)
  const { createSocketPair } = require("bun:internal-for-testing");
  const [r, wfd] = createSocketPair();
  console.log("empty read:", code(() => fs.readSync(r, Buffer.alloc(8))));
  const sink = Bun.file(wfd).writer();
  const big = sink.write(Buffer.alloc(1 << 22, 97));
  console.log("backed up:", big instanceof Promise, "same promise:", sink.write("x") === big);
  let got = 0;
  const reading = (async () => {
    for await (const part of Bun.file(r).stream()) got += part.byteLength;
  })();
  console.log("settled:", await big);
  sink.end();
  fs.closeSync(wfd);
  await reading;
  fs.closeSync(r);
  console.log("received:", got);
  const [r2, w2] = createSocketPair();
  const s2 = Bun.file(w2).writer();
  const p2 = s2.write(Buffer.alloc(1 << 22, 98));
  fs.closeSync(r2);
  console.log("reader gone:", await p2.then(() => "resolved", e => e.code), "end:", typeof s2.end(), "live:", fileSinkInternals.liveCount() - base);
  fs.closeSync(w2);
  // a child's stdin pipe: a write the pipe cannot take at once answers a promise, settled with its bytes once the pipe took them
  const child = Bun.spawn({ cmd: [process.execPath, "-e", "console.log((await Bun.stdin.bytes()).length)"], stdin: "pipe", stdout: "pipe" });
  const queued = child.stdin.write(Buffer.alloc(1 << 22, 99));
  console.log("stdin backed up:", queued instanceof Promise, "a later write joins it:", child.stdin.write("!") === queued);
  child.stdin.end();
  console.log("stdin settled:", await queued, "child read:", (await child.stdout.text()).trim(), "exit:", await child.exited);
  // Bun.write streams a body into the file as it arrives: a write the file refuses (/dev/full) cancels the body (an async
  // iterable closed by its return()) and is the rejection; a direct stream's controller is the file's sink, closed once pull()
  // returns
  const calls = [];
  const iter = {
    [Symbol.asyncIterator]() { return this; },
    next: async () => ({ done: false, value: "chunk\n" }),
    return: async () => (calls.push("return"), { done: true, value: undefined }),
  };
  console.log("full body:", await Bun.write("/dev/full", new Response(iter)).then(() => "resolved", e => e.code));
  for (let i = 0; i < 5 && !calls.length; i++) await new Promise(res => setImmediate(res));
  console.log("iterator closed by:", calls.join(","));
  let ctl;
  const direct = new ReadableStream({ type: "direct", async pull(c) { ctl = c; c.write("first "); await c.flush(); c.write("second"); } });
  console.log("direct:", await Bun.write("/tmp/qa/direct.txt", new Response(direct)), fs.readFileSync("/tmp/qa/direct.txt", "utf8"));
  console.log("late:", code(() => ctl.write("x")), "|", code(() => ctl.flush()), "|", String(ctl.end()));
  const used = new Response("used");
  await used.text();
  console.log("used body:", await Bun.write("/tmp/qa/used.txt", used).then(() => "resolved", e => e.code));
  // held bytes reach their file at the exit, after the "exit" listeners, a listener's write too
  const out = Bun.stdout.writer();
  process.on("exit", () => out.write("from the exit listener\n"));
  out.write("held until the exit\n");
  process.exit(0);
});
