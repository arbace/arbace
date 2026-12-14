// JS11.4 STALL (js/bun/sqlite/sqlite.test.js, "new Database() does not leak the sqlite3 handle when open fails": 40,000 failed
// opens in a child under bun:test's 5 s): a guest path is mapped to its host path by the longest prefix of it that exists, its
// links followed, in one walk (each missing path walked its directories once per parent before: a failed open of a file in a
// missing directory took about a third of its time in lstat). What a lookup answers is unchanged:
// - a missing file, a file in a missing directory, through a link that stays in the mount: ENOENT, and created where it resolves;
// - a link out of the mounts: what lies past it is absent (JSS82 (a)), even when the rest of the path is missing.
import * as fs from "node:fs";
import { Database } from "bun:sqlite";

const code = (f: () => unknown) => { try { f(); return "ok"; } catch (e: any) { return e.code ?? String(e); } };
fs.mkdirSync("/work/d");
fs.symlinkSync("d", "/work/in");
fs.symlinkSync("../..", "/work/d/up");
console.log("missing file:", fs.existsSync("/work/in/missing"), code(() => fs.readFileSync("/work/in/missing")));
console.log("file in a missing directory:", fs.existsSync("/work/in/no/such/x"), code(() => fs.writeFileSync("/work/in/no/such/x", "1")));
console.log("made through the link:", code(() => fs.mkdirSync("/work/in/a/b", { recursive: true })), code(() => fs.writeFileSync("/work/in/a/b/f", "hi")));
console.log("read where it resolves:", fs.readFileSync("/work/d/a/b/f", "utf8"));
console.log("past a link out of the mounts:", fs.existsSync("/work/d/up"), fs.existsSync("/work/d/up/no/such/x"), code(() => fs.writeFileSync("/work/d/up/no/x", "1")));
let failed = "";
try { new Database("/work/in/no/such/x.sqlite"); } catch (e: any) { failed = e.code; }
console.log("sqlite in a missing directory:", failed);
new Database("/work/in/a/ok.sqlite").close();
console.log("sqlite made through the link:", fs.existsSync("/work/d/a/ok.sqlite"));
