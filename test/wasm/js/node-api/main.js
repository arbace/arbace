// node-api: the forms of Node's fs, process, path and os that Go's port never uses, called from JavaScript: what is here answers as
// Node's documentation (v24's "File system", "Process", "Errors") says, what is not is refused by name, never a silent answer.
// want.out is written from that documentation, not from a run (no Node on this host); a line "not here" is Arbace's own limit, its
// code ERR_FEATURE_UNAVAILABLE_ON_PLATFORM where Node would do it. /tmp and /ro are one empty directory, /ro read-only. Outside
// them the script only asks and reads: were the world's walk of a path wrong, no file of the host's would be written.
const fs = require("fs"), path = require("path"), os = require("os");
const line = (what, ...v) => console.log(what + ":", ...v);
// call: the member called with a callback, its answer or its error's code; "throws" when the call itself throws
const call = (name, ...args) => {
  let r = "no callback";
  try {
    fs[name](...args, (e, v) => { r = e ? e.code : v === undefined ? "ok" : v; });
  } catch (e) { r = "throws " + e.name + " " + e.code; }
  return r;
};
const sync = (f) => { try { return f(); } catch (e) { return "throws " + e.name + " " + e.code; } };
const text = (p) => { const b = sync(() => fs.readFileSync(p)); return typeof b === "string" ? b : new TextDecoder().decode(b); };
const bytes = (s) => new TextEncoder().encode(s);
const put = (p, flag, s) => { const f = call("open", p, flag); if (typeof f !== "number") return f; const n = call("write", f, bytes(s)); call("close", f); return n; };

line("== flags by name");
line("w", put("/tmp/a", "w", "abc"), text("/tmp/a"));
line("wx", put("/tmp/a", "wx", "zzz"), text("/tmp/a"));
line("a", put("/tmp/a", "a", "def"), text("/tmp/a"));
line("r+", put("/tmp/a", "r+", "X"), text("/tmp/a"));
line("r", put("/tmp/a", "r", "Q"), text("/tmp/a"));
line("a wrong name", call("open", "/tmp/a", "q"));
line("no flags", typeof call("open", "/tmp/a"));
line("a flag fs.constants does not give, not here", call("open", "/tmp/a", 0o4010000));

line("== modes");
line("octal strings", call("chmod", "/tmp/a", "600"), call("mkdir", "/tmp/m", "0711"));
const perm = (p) => { let m; fs.stat(p, (e, s) => { m = (s.mode & 0o7777).toString(8); }); return m; };
line("give", perm("/tmp/a"), perm("/tmp/m"));
line("no octal string", call("chmod", "/tmp/a", "9"), perm("/tmp/a"));
line("no mode", call("chmod", "/tmp/a", undefined));
line("a size that is none", call("truncate", "/tmp/a", "2"), call("truncate", "/tmp/a", 1.5), text("/tmp/a"));
line("no size", call("truncate", "/tmp/a"), text("/tmp/a").length);

line("== arguments");
line("no callback", sync(() => fs.stat("/tmp/a")));
line("a path that is no string", call("stat", 5), call("unlink", undefined), call("rename", "/tmp/a", null));
line("an empty path", call("stat", ""), "a null byte", call("stat", "/tmp/a\0b"));
line("a descriptor that is none", call("fsync", "3"), call("fsync", 1.5), call("fsync", 99));
line("no buffer", call("read", 0, "abc", 0, 1, null), "past its end", call("write", 1, new Uint8Array(2), 1, 2, null));
line("an owner that is none", call("chown", "/tmp/a", "0", 0), call("chown", "/tmp/a", -2, 0));
line("a time that is none, not here", call("utimes", "/tmp/a", new Date(0), 0), call("utimes", "/tmp/a", 0, NaN));
line("options, not here", call("readdir", "/tmp", { withFileTypes: true }), call("mkdir", "/tmp/x/y", { recursive: true }), call("stat", "/tmp/a", { bigint: true }));
line("readFileSync with an encoding, not here", sync(() => fs.readFileSync("/tmp/a", "utf8")));
line("writeSync", sync(() => fs.writeSync(1, bytes("sync\n"))), sync(() => fs.writeSync(99, bytes("x"))));
line("writeSync with an offset, not here", sync(() => fs.writeSync(1, bytes("x"), 1)));

line("== a read-only directory");
put("/tmp/r", "w", "r");
line("read", text("/ro/r"));
line("written", put("/ro/r", "w", "x"), call("unlink", "/ro/r"), call("mkdir", "/ro/d"), call("rename", "/tmp/r", "/ro/s"), call("chmod", "/ro/r", 0o600), call("truncate", "/ro/r", 0),
  call("utimes", "/ro/r", 0, 0), call("chown", "/ro/r", -1, -1), call("symlink", "r", "/ro/l"), call("link", "/tmp/r", "/ro/l"));
const ro = call("open", "/ro/r", "r");
line("by its descriptor", call("fchmod", ro, 0o600), call("fchown", ro, -1, -1), call("ftruncate", ro, 0), call("close", ro), text("/tmp/r"));

line("== outside the directories");
line("links out", call("symlink", "/etc/passwd", "/tmp/out"), call("symlink", "../../../../../../../../../../etc/passwd", "/tmp/up"));
line("nothing is there", call("stat", "/etc/passwd"), call("stat", "/tmp/../etc/passwd"), call("stat", "/tmp/out"), call("stat", "/tmp/up"), call("open", "/tmp/out", "r"));

line("== standard streams");
let st;
fs.fstat(1, (e, s) => { st = s; });
line("fstat", st.isDirectory(), st.isFile(), st.isSymbolicLink());
line("no files", call("fsync", 1), call("ftruncate", 1, 0), call("fchmod", 1, 0), call("fchown", 1, -1, -1));

line("== process, path, os");
line("ids", process.getuid(), process.getgid(), process.geteuid(), process.getegid(), process.pid, process.ppid);
line("getgroups and umask, not here", sync(() => process.getgroups()), sync(() => process.umask()));
line("an event that never comes, not here", sync(() => process.on("SIGINT", () => {})));
line("no listener", sync(() => process.on("exit")));
line("chdir to a number", sync(() => process.chdir(5)), process.cwd());
line("resolve", path.resolve("a", "../b"), path.resolve("/x", "y", "/z", ".", "w"), sync(() => path.resolve(1)));
line("tmpdir", os.tmpdir());
line("no module", sync(() => require("net")));
line("exit with a string", sync(() => process.exit("1x")));
process.on("exit", (code) => line("the exit listener", code));
process.exitCode = 5;
