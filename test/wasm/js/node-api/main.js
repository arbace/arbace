// node-api: the forms of Node's fs, process, path and os that Go's port never uses, called from JavaScript: what is here answers as
// Node's documentation (v24's "File system", "Process", "Errors") says, what is not is refused by name, never a silent answer.
// want.out and want.err are written from that documentation, not from a run (no Node on this host). Every call is awaited, so the
// lines before "== Arbace's own" are those Node must print too (run in an empty directory, umask 022); that section, Arbace's
// limits and its directories (/tmp and /ro are one directory, /ro read-only), is left out where process.pid is a process's. Outside
// the directories the script only asks and reads: were the world's walk of a path wrong, no file of the host's would be written.
const fs = require("fs"), path = require("path"), os = require("os");
const D = process.cwd(), A = D + "/a";
const line = (what, ...v) => console.log(what + ":", ...v);
const thrown = (e) => "throws " + e.name + " " + e.code;
// call: the member called with a callback, its answer or its error's code; "throws" when the call itself throws
const call = (name, ...args) => new Promise((done) => {
  try {
    fs[name](...args, (e, v) => done(e ? e.code : v === undefined ? "ok" : v));
  } catch (e) { done(thrown(e)); }
});
const sync = (f) => { try { return f(); } catch (e) { return thrown(e); } };
const text = (p) => { const b = sync(() => fs.readFileSync(p)); return typeof b === "string" ? b : new TextDecoder().decode(b); };
const bytes = (s) => new TextEncoder().encode(s);
const put = async (p, flag, s) => {
  const f = await call("open", p, flag);
  if (typeof f !== "number") return f;
  const n = await call("write", f, bytes(s));
  await call("close", f);
  return n;
};
const perm = async (p) => ((await call("stat", p)).mode & 0o7777).toString(8);
const times = async (p) => { const s = await call("stat", p); return s.atimeMs + " " + s.mtimeMs; };

const node = async () => {
  line("== flags by name");
  line("w", await put(A, "w", "abc"), text(A));
  line("wx", await put(A, "wx", "zzz"), text(A));
  line("a", await put(A, "a", "def"), text(A));
  line("r+", await put(A, "r+", "X"), text(A));
  line("r", await put(A, "r", "Q"), text(A));
  line("rs+", await put(A, "rs+", "Y"), text(A));
  line("as", await put(A, "as", "g"), text(A));
  line("as+", await put(A, "as+", "h"), text(A));
  line("a wrong name", await call("open", A, "q"));
  line("no flags", typeof await call("open", A));

  line("== modes");
  line("octal strings", await call("chmod", A, "600"), await call("mkdir", D + "/m", "0711"));
  line("give", await perm(A), await perm(D + "/m"));
  line("no octal string", await call("chmod", A, "9"), await perm(A));
  line("no mode", await call("chmod", A, undefined));

  line("== lengths");
  line("a size that is none", await call("truncate", A, "2"), await call("truncate", A, 1.5), text(A));
  line("a negative size", await call("truncate", A, -1), text(A).length);
  await put(A, "w", "abc");
  const g = await call("open", A, "r+");
  line("a descriptor's", await call("ftruncate", g, -5), text(A).length, await call("close", g));
  await put(A, "w", "abc");
  line("no size", await call("truncate", A), text(A).length);

  line("== times");
  line("fractions", await call("utimes", A, 1.5, 2.25), await times(A));
  line("Dates", await call("utimes", A, new Date(3500), new Date(4250)), await times(A));
  line("strings", await call("utimes", A, "123", "5.75"), await times(A));
  await put(D + "/now", "w", "");
  const was = await call("utimes", A, -1, -1), now = (await call("stat", D + "/now")).mtimeMs;
  line("a negative number, now", was, Math.abs((await call("stat", A)).mtimeMs - now) < 60000);
  line("a time that is none", await call("utimes", A, {}, 0), await call("utimes", A, 0, NaN), await call("utimes", A, "x", 0));

  line("== paths");
  line("bytes", await put(bytes(A), "w", "bytes"), text(A));
  await put(D + "/a b", "w", "url");
  line("a URL", text(new URL("file://" + D + "/a%20b")), (await call("stat", new URL("file://" + A))).size);
  line("a URL that is no file's", await call("stat", new URL("http://localhost/a")), await call("stat", new URL("file:///a%2Fb")));
  line("a link's target", await call("symlink", bytes("a"), D + "/l"), await call("readlink", D + "/l"));
  line("a path that is none", await call("stat", 5), await call("unlink", undefined), await call("rename", A, null));
  line("an empty path", await call("stat", ""), "a null byte", await call("stat", A + "\0b"));

  line("== text");
  const f = await call("open", A, "w+");
  line("write", await call("write", f, "h\u00e9llo"), text(A));
  line("at a position, its encoding named", await call("write", f, "J", 0, "utf8"), text(A));
  line("writeSync", fs.writeSync(f, "!"), fs.writeSync(f, "K", 0), fs.writeSync(f, bytes("xyz"), 1, 1, 5), text(A));
  line("options", await call("write", f, bytes("pq"), { offset: 1, position: 1 }), text(A));
  line("the buffer given back", await new Promise((done) => { const b = bytes("z"); fs.write(f, b, (e, n, c) => done(c === b)); }));
  line("close without a callback", sync(() => fs.close(f)), sync(() => fs.writeSync(1, "sync\n")));
  line("a descriptor that is not open", sync(() => fs.writeSync(9999, "x")), await call("write", 9999, "x"));

  line("== arguments");
  line("no callback", sync(() => fs.stat(A)));
  line("a descriptor that is none", await call("fsync", "3"), await call("fsync", 1.5), await call("fsync", 9999));
  line("no buffer", await call("read", 0, "abc", 0, 1, null), "past its end", await call("write", 1, new Uint8Array(2), 1, 2, null));
  line("an owner that is none", await call("chown", A, "0", 0), await call("chown", A, -2, 0));

  line("== process, path, os");
  let after = false;
  const wrote = process.stdout.write("to stdout\n", () => { after = true; });
  line("stdout.write", wrote, "its callback now", after);
  line("bytes and an encoding", await new Promise((done) => process.stdout.write(bytes("bytes\n"), () => done("called"))), process.stdout.write("utf8\n", "utf8"));
  line("no chunk", sync(() => process.stdout.write(5)), sync(() => process.stdout.write(null)));
  line("stderr.write", process.stderr.write("to stderr\n"), process.stdout.fd, process.stderr.fd);
  line("listeners that nothing calls", ["SIGINT", "SIGTERM", "uncaughtException", "unhandledRejection"].map((e) => process.on(e, () => {}) === process).join());
  line("no listener", sync(() => process.on("exit")));
  line("chdir to a number", sync(() => process.chdir(5)), process.cwd() === D);
  line("resolve", path.resolve("b", "../c") === D + "/c", path.resolve("/x", "y", "/z", ".", "w"), sync(() => path.resolve(1)));
  process.env.TMPDIR = "/tmp/t/";
  line("tmpdir", os.tmpdir());
  line("Node's own modules", require("node:fs") === fs, require("node:path") === path, require("process") === process);
  line("no module", sync(() => require("nothing-here")), sync(() => require("node:nothing-here")));
  line("exit with a string", sync(() => process.exit("1x")));
};

const NOT = "ERR_FEATURE_UNAVAILABLE_ON_PLATFORM";
const arbace = async () => {
  line("== Arbace's own");
  line("not here, each", NOT);
  const not = (r) => typeof r === "string" && r.endsWith(NOT) ? "refused" : r;
  line("a flag", not(await call("open", A, 0o400000)));
  line("options", not(await call("readdir", D, { withFileTypes: true })), not(await call("mkdir", D + "/x/y", { recursive: true })), not(await call("stat", A, { bigint: true })));
  line("reads", not(await call("read", 0, { buffer: new Uint8Array(1) })), not(await call("read", 0)), not(sync(() => fs.readFileSync(A, "utf8"))), not(sync(() => fs.readFileSync(0))));
  line("encodings", not(await call("write", 1, "00", null, "hex")), not(sync(() => fs.writeSync(1, "00", null, "base64"))), not(sync(() => process.stdout.write("00", "hex"))));
  line("a BigInt position, an invalid Date", not(await call("write", 1, "x", 1n)), not(await call("utimes", A, new Date(NaN), 0)));
  line("modules", ["net", "node:net", "http", "child_process", "node:test"].map((m) => not(sync(() => require(m)))).join());
  line("events", ["beforeExit", "warning"].map((e) => not(sync(() => process.on(e, () => {})))).join());
  line("getgroups and umask", sync(() => process.getgroups()), sync(() => process.umask()));
  line("ids", process.getuid(), process.getgid(), process.geteuid(), process.getegid(), process.pid, process.ppid, process.platform);
  // stack switching's cont.new, which wai has not: no feature, so false, and no module
  const cont = new Uint8Array([0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 0xe0, 0, 11]);
  line("a module past wai", WebAssembly.validate(cont), await WebAssembly.compile(cont).catch((e) => e.name), await WebAssembly.instantiate(cont).catch((e) => e.name));

  line("== a read-only directory");
  await put("/tmp/r", "w", "r");
  line("read", text("/ro/r"));
  line("written", await put("/ro/r", "w", "x"), await call("unlink", "/ro/r"), await call("mkdir", "/ro/d"), await call("rename", "/tmp/r", "/ro/s"), await call("chmod", "/ro/r", 0o600),
    await call("truncate", "/ro/r", 0), await call("utimes", "/ro/r", 0, 0), await call("chown", "/ro/r", -1, -1), await call("symlink", "r", "/ro/l"), await call("link", "/tmp/r", "/ro/l"));
  const ro = await call("open", "/ro/r", "r");
  line("by its descriptor", await call("fchmod", ro, 0o600), await call("fchown", ro, -1, -1), await call("ftruncate", ro, 0), await call("close", ro), text("/tmp/r"));

  line("== outside the directories");
  line("links out", await call("symlink", "/etc/passwd", "/tmp/out"), await call("symlink", "../../../../../../../../../../etc/passwd", "/tmp/up"));
  line("nothing is there", await call("stat", "/etc/passwd"), await call("stat", "/tmp/../etc/passwd"), await call("stat", "/tmp/out"), await call("stat", "/tmp/up"), await call("open", "/tmp/out", "r"));
  line("by bytes or a URL", await call("stat", bytes("/etc/passwd")), await call("stat", new URL("file:///etc/passwd")));

  line("== standard streams");
  const st = await call("fstat", 1);
  line("fstat", st.isDirectory(), st.isFile(), st.isSymbolicLink());
  line("no files", await call("fsync", 1), await call("ftruncate", 1, 0), await call("fchmod", 1, 0), await call("fchown", 1, -1, -1));

  // fetch over the files beside this script; the values by hand from the Encoding standard's "UTF-8 decode" (one byte order mark
  // left out, each maximal subpart of a malformed run one U+FFFD), which Fetch's text() and json() and File API's Blob.text() are
  line("== the page's fetch");
  const units = (s) => [...s].map((c) => c.codePointAt(0).toString(16)).join(" ");
  // fetch-marks.bin: EF BB BF EF BB BF 78
  line("text of two marks", units(await (await fetch("fetch-marks.bin")).text()));
  line("a blob's text of two marks", units(await (await (await fetch("fetch-marks.bin")).blob()).text()));
  // fetch-malformed.bin: a FF FF b E2 82 c F0 80 80 d ED A0 80 e
  line("text of malformed bytes", units(await (await fetch("fetch-malformed.bin")).text()));
  // fetch-json.bin: EF BB BF {"a":"  FF FF  "}
  line("json after a mark", await (await fetch("fetch-json.bin")).json().then((v) => units(v.a), (e) => e.name));
};

(async () => {
  await node();
  if (process.pid === -1) await arbace();
  process.on("exit", (code) => line("the exit listener", code));
  process.exitCode = 5;
})();
