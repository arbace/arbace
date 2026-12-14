// JS11.4 (sqlite.test.js, "db.prepare() whose binding throws leaves no statement that keeps the file open after close()"): the
// descriptors SQLite holds on a database the program opened are in the program's /proc/self/fd while they are open, each a link to
// the guest's path, its WAL and shared memory beside; a closed Database leaves none, also one whose prepare() threw while
// binding; a database in memory has none, and no other file of the process is listed.
import { Database } from "bun:sqlite";
import { lstatSync, mkdirSync, readdirSync, readlinkSync, realpathSync, statSync, writeFileSync } from "node:fs";

mkdirSync("/tmp/dbs");
const links = () => readdirSync("/proc/self/fd").map(fd => { try { return [fd, readlinkSync("/proc/self/fd/" + fd)]; } catch { return [fd, ""]; } });
const open = () => links().map(([, to]) => to).filter(Boolean).sort();
console.log("at the start:", open());

const db = new Database("/tmp/dbs/a.db");
db.run("CREATE TABLE t (x)");
console.log("open:", open());
const [fd] = links().find(([, to]) => to === "/tmp/dbs/a.db")!;
const at = "/proc/self/fd/" + fd;
console.log("the link:", lstatSync(at).isSymbolicLink(), realpathSync(at), statSync(at).isFile(), statSync(at).size === statSync("/tmp/dbs/a.db").size);
db.run("PRAGMA journal_mode = WAL");
db.run("INSERT INTO t VALUES (1)");
console.log("WAL:", open());
db.close();
console.log("closed:", open());

const kept = new Database("/tmp/dbs/kept.db");
try {
  kept.prepare("SELECT ? AS a", [Symbol()] as any);
} catch (e: any) {
  console.log("prepare:", e.message.slice(0, 16), open());
}
kept.close();
console.log("closed:", open());

process.chdir("/tmp/dbs");
const rel = new Database("rel.db"), mem = new Database(":memory:");
console.log("relative, and in memory:", open());
rel.close();
mem.close();
writeFileSync("/tmp/dbs/other", "x");
console.log("at the end:", open());
