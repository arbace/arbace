// JS11.4 (other): what Bun's own tests for node:events, node:path, Bun.Glob, atob/btoa and AbortSignal.any check, in one sample:
// - events: AbortController's abort reason is the signal's reason and an AbortError's cause is not an own property;
//   getEventListeners/listenerCount answer for an EventTarget; addAbortListener's listener resists stopImmediatePropagation;
//   Object.getPrototypeOf(process) is a prototype of its own that inherits EventEmitter's.
//   process inherits from EventEmitter.
// - path: posix.parse of "/../" keeps the extension "." quirk of Node (name "."), win32.relative between UNC shares and with
//   a slash-rooted pair takes Node's last-common-separator rule.
// - Glob: Bun's matcher (a trailing "**" of a brace alternative followed by text is a star, "a/**/*" needs a name but a brace
//   alternative does not; "\\n" is a newline; a run of three stars is a star) and scan (cwd as a String object, null options, a cwd or leading dots too long).
// - atob/btoa: Bun's messages; AbortSignal.any: ERR_INVALID_ARG_TYPE for an element that is not a signal.
const events = require("node:events");
const path = require("node:path");
const fs = require("node:fs");
const lines = [];
const say = (...a) => lines.push(a.join(" "));

// events
const ac = new AbortController();
const err = new Error("x");
ac.abort(err);
say("reason", ac.signal.reason === err);
const ee = new events.EventEmitter();
const et = new EventTarget();
et.addEventListener("a", () => {});
et.addEventListener("a", () => {});
say("listeners", events.getEventListeners(et, "a").length, events.listenerCount(et, "a"), ee.listenerCount("x"));
{
  const ctl = new AbortController();
  let ran = false;
  ctl.signal.addEventListener("abort", e => e.stopImmediatePropagation());
  events.addAbortListener(ctl.signal, () => (ran = true));
  ctl.abort();
  say("resists", ran);
}

say("process proto", typeof Object.getPrototypeOf(process).on, process instanceof events.EventEmitter);

// path
const p = path.posix.parse("/../");
say("parse", p.base, JSON.stringify(p.name), JSON.stringify(p.ext));
say("win32.relative", JSON.stringify([
  path.win32.relative("\\\\foo\\baz-quux", "\\\\foo\\baz"),
  path.win32.relative("\\\\foo\\baz", "\\\\foo\\baz-quux"),
  path.win32.relative("C:\\foo\\bar\\baz", "C:\\"),
  path.win32.relative("c:/aaaa/bbbb", "d:\\"),
]));

// Glob
const m = (pat, s) => new Bun.Glob(pat).match(s);
say("glob brace globstar", [m("{a/**,b}c", "a/xc"), m("{a/**,b}c", "a/x/c"), m("{a/**/*,b}", "a/"), m("a/**/*", "a/")].join());
say("glob escapes", [m("{a,bc}\\n", "bc\n"), m("{a,bc}\\n", "an"), m("a***b", "a/b"), m("a***b", "axb"), m("a/***/b", "a/x/y/b"), m("a/***/b", "a/x/b")].join());
{
  const root = fs.mkdtempSync("/tmp/glob-own-");
  fs.mkdirSync(root + "/sub");
  fs.writeFileSync(root + "/sub/f.txt", "");
  fs.writeFileSync(root + "/g.txt", "");
  say("scan string object", [...new Bun.Glob("**/*.txt").scanSync({ cwd: new String(root) })].sort().join());
  say("scan nullish onlyFiles", [...new Bun.Glob("*").scanSync({ cwd: root, onlyFiles: null })].sort().join());
  let thrown = "";
  try {
    [...new Bun.Glob("*").scanSync({ cwd: "a".repeat(5000) })];
  } catch (e) {
    thrown = e.message;
  }
  say("long cwd", thrown);
  try {
    [...new Bun.Glob("../".repeat(2200) + "*").scanSync({ cwd: root, onlyFiles: false })];
    say("dots", "no error");
  } catch (e) {
    say("dots", e.code);
  }
  try {
    new Bun.Glob("*").match(1);
  } catch (e) {
    say("match arg", e.message);
  }
  fs.rmSync(root, { recursive: true });
}

// atob, btoa, AbortSignal.any
for (const f of [() => atob("z"), () => btoa(), () => AbortSignal.any([new AbortController().signal, 1])]) {
  try {
    f();
    say("no error");
  } catch (e) {
    say(e.name, e.code ?? "-", e.message);
  }
}
console.log(lines.join("\n"));
