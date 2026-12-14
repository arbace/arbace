// node:fs and node:fs/promises (doc/js/SPEC.md §17.2's JS10.4): the sync, callback and promise forms over the mounts;
// /app is mounted read-only (a write there EROFS), /tmp read-write, the rest of the host out of reach (EACCES).
import fs from "node:fs";
import fsp from "node:fs/promises";
const err = (f) => { try { f(); console.log("no error") } catch (e) { console.log(e.name, e.code, e.errno, e.syscall, e.message) } };
console.log(fs.readFileSync("/app/data/a.txt", "utf8").trim(), fs.readFileSync("data/a.txt").length, fs.existsSync("/app/nope"));
const st = fs.statSync("/app/data/a.txt");
console.log(st.size, st.isFile(), st.isDirectory(), fs.statSync("/app/data").isDirectory(), st.mtime instanceof Date, fs.statSync("/app/nope", { throwIfNoEntry: false }));
err(() => fs.writeFileSync("/app/data/b.txt", "x"));
err(() => fs.mkdirSync("/app/newdir"));
err(() => fs.unlinkSync("/app/data/a.txt"));
err(() => fs.readFileSync("/etc/hostname"));
err(() => fs.readFileSync("/app/nope"));
err(() => fs.readdirSync("/app/data/a.txt"));
err(() => fs.accessSync("/app/data/a.txt", fs.constants.W_OK));
fs.mkdirSync("/tmp/d/e", { recursive: true });
fs.writeFileSync("/tmp/d/x.txt", "abc");
fs.appendFileSync("/tmp/d/x.txt", Buffer.from("def"));
console.log(fs.readFileSync("/tmp/d/x.txt", "utf8"), fs.readdirSync("/tmp/d").join(","), fs.readdirSync("/tmp/d", { withFileTypes: true }).map((d) => d.name + (d.isDirectory() ? "/" : "")).join(","));
err(() => fs.mkdirSync("/tmp/d"));
err(() => fs.rmdirSync("/tmp/d"));
fs.renameSync("/tmp/d/x.txt", "/tmp/d/y.txt");
fs.copyFileSync("/tmp/d/y.txt", "/tmp/d/z.txt");
err(() => fs.copyFileSync("/tmp/d/y.txt", "/tmp/d/z.txt", fs.constants.COPYFILE_EXCL));
const fd = fs.openSync("/tmp/d/z.txt", "r+");
const b = Buffer.alloc(3);
console.log(fs.readSync(fd, b, 0, 3, 1), b.toString(), fs.writeSync(fd, "Q", 0), fs.fstatSync(fd).size);
fs.closeSync(fd);
console.log(fs.readFileSync("/tmp/d/z.txt", "latin1"), fs.readdirSync("/tmp", { recursive: true }).sort().join(","));
fs.truncateSync("/tmp/d/z.txt", 2); console.log(fs.readFileSync("/tmp/d/z.txt", "utf8"));
fs.symlinkSync("y.txt", "/tmp/d/link"); console.log(fs.readlinkSync("/tmp/d/link"), fs.lstatSync("/tmp/d/link").isSymbolicLink(), fs.realpathSync("/tmp/d/link"));
fs.readFile("/tmp/d/y.txt", "utf8", (e, d) => console.log("callback:", e, d));
await new Promise((r) => setTimeout(r, 1));
console.log(await fsp.readFile("/tmp/d/y.txt", "hex"));
await fsp.writeFile("/tmp/p.txt", "promised");
const h = await fsp.open("/tmp/p.txt");
console.log((await h.stat()).size, (await h.readFile("utf8")));
await h.close();
const lines = []; const lh = await fsp.open("/app/data/lines.txt"); for await (const l of lh.readLines()) lines.push(l); await lh.close();
console.log(lines.join("|"));
await fsp.writeFile("/app/data/c.txt", "x").catch((e) => console.log("promise:", e.code, e.message));
fs.rmSync("/tmp/d", { recursive: true }); console.log(fs.existsSync("/tmp/d"));
err(() => fs.rmSync("/tmp/d"));
fs.rmSync("/tmp/d", { force: true });
const ws = fs.createWriteStream("/tmp/w.txt");
ws.write("one ");
ws.end("two", () => {
  const out = [];
  fs.createReadStream("/tmp/w.txt", { encoding: "utf8", highWaterMark: 3 }).on("data", (c) => out.push(c)).on("end", () => console.log("streams:", out.join("+")));
});
// JS10.13: globSync over /tmp (a pattern, an array of patterns, "**" with exclude pruning a directory, withFileTypes) and a
// String object as a path, as Bun takes it.
fs.mkdirSync("/tmp/g/a/deep", { recursive: true });
for (const f of ["/tmp/g/x.txt", "/tmp/g/a/y.txt", "/tmp/g/a/z.js", "/tmp/g/a/deep/w.txt"]) fs.writeFileSync(f, "g");
console.log("glob:", fs.globSync("*.txt", { cwd: "/tmp/g" }).join(), "|", fs.globSync(["a/z.js", "x.txt"], { cwd: "/tmp/g" }).join(),
  "|", fs.globSync("a/**", { cwd: "/tmp/g", exclude: (p) => p === "a/deep" }).sort().join(),
  "|", fs.globSync("a/*", { cwd: "/tmp/g", withFileTypes: true }).map((d) => d.name + (d.isDirectory() ? "/" : "")).sort().join());
console.log("String path:", fs.readFileSync(new String("/tmp/g/x.txt"), "utf8"), fs.globSync.length, fs.promises.glob.name);
