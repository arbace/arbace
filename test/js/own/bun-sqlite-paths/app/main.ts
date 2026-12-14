// JS11.4: the files SQL names are the guest's. ATTACH and VACUUM INTO take a path from the statement: relative to the working
// directory of the program, nothing outside the mounts, a read-only mount never written; the paths SQLite tells back are the
// guest's; a database opened through a link keeps its WAL beside the file itself.
import { Database } from "bun:sqlite";
import { existsSync, mkdirSync, readdirSync, symlinkSync } from "node:fs";

mkdirSync("/tmp/a");
mkdirSync("/tmp/b");
process.chdir("/tmp/a");
const db = new Database(":memory:");
const sql = (q: string) => {
  try {
    db.run(q);
    return "ok";
  } catch (e: any) {
    return e.code + " " + e.message;
  }
};
console.log("relative:", sql("ATTACH 'rel.db' AS rel"), sql("CREATE TABLE rel.t (x)"), existsSync("/tmp/a/rel.db"));
process.chdir("/tmp/b");
console.log("after chdir:", sql("ATTACH 'rel.db' AS rel2"), sql("CREATE TABLE rel2.t (x)"), existsSync("/tmp/b/rel.db"));
console.log("listed:", db.query("PRAGMA database_list").all().map((r: any) => r.name + "=" + r.file).join(" "));
for (const p of ["/etc/hostname", "/nowhere/x.db", "/tmp/../../etc/hostname", "../../../etc/hostname"]) console.log(p + ":", sql(`ATTACH '${p}' AS x`));
console.log("read-only mount, made:", sql("ATTACH '/app/new.db' AS ro"), existsSync("/app/new.db"));
console.log("read-only mount, no database:", sql("ATTACH '/app/main.ts' AS ro"));

const file = new Database("/tmp/a/main.db");
file.run("CREATE TABLE t (x)");
file.run("INSERT INTO t VALUES (7)");
file.run("VACUUM INTO 'copy.db'");
console.log("VACUUM INTO:", new Database("/tmp/b/copy.db").query("SELECT x FROM t").get());
try {
  file.run("VACUUM INTO '/etc/copy.db'");
} catch (e: any) {
  console.log("VACUUM INTO, outside:", e.code, e.message);
}
file.close();

symlinkSync("/tmp/a/main.db", "/tmp/b/link.db");
symlinkSync("../a/main.db", "/tmp/b/rellink.db");
symlinkSync("/etc/hostname", "/tmp/b/out.db");
for (const name of ["link.db", "rellink.db"]) {
  const link = new Database(name);
  link.run("PRAGMA journal_mode = WAL");
  link.run("INSERT INTO t VALUES (8)");
  console.log(name + ":", (link.query("PRAGMA database_list").get() as any).file, readdirSync("/tmp/a").join(" "), "|", readdirSync("/tmp/b").join(" "));
  link.close();
}
try {
  new Database("out.db");
} catch (e: any) {
  console.log("a link out:", e.code, e.message);
}
console.log("rows:", new Database("/tmp/a/main.db").query("SELECT count(*) AS n FROM t").get());
