// JS11.4 P, the user's JSS94 (a): the sandbox applies the owner's mode bits itself, whatever the host's user. Every file of the
// mounts is the guest's (uid and gid 1000, as process.getuid answers and stat reports); a chmod 000 refuses read, write, listing
// and the walk through a directory with EACCES (Node's shape: code, errno, syscall, the guest's path), a chmod 755 restores, and
// a read-only mount still answers EROFS for a write. The same lines on a host that runs as root and on one that does not.
import * as fs from "node:fs";
import * as net from "node:net";
import * as path from "node:path";
import { Database } from "bun:sqlite";

const err = (f: () => unknown) => {
  try {
    f();
    return "ok";
  } catch (e: any) {
    return `${e.code} ${e.errno} ${e.syscall} ${e.path ?? ""}${e.dest ? " -> " + e.dest : ""}`;
  }
};
const aerr = async (f: () => Promise<unknown>) => {
  try {
    await f();
    return "ok";
  } catch (e: any) {
    return `${e.code} ${e.errno} ${e.syscall} ${e.path ?? ""} ${String(e.message).includes("permission denied")}`;
  }
};

const root = "/tmp/m";
const d = path.join(root, "d");
const f = path.join(d, "f");
fs.mkdirSync(d, { recursive: true });
fs.writeFileSync(f, "hey");
console.log("ids:", process.getuid(), process.getgid(), fs.statSync(f).uid, fs.statSync(f).gid, fs.statSync(d).uid);

// the file's own bits
fs.chmodSync(f, 0o000);
console.log("000 stat mode:", (fs.statSync(f).mode & 0o777).toString(8));
console.log("000 read:", err(() => fs.readFileSync(f)));
console.log("000 write:", err(() => fs.writeFileSync(f, "x")));
console.log("000 append:", err(() => fs.appendFileSync(f, "x")));
console.log("000 truncate:", err(() => fs.truncateSync(f, 0)));
console.log("000 open r:", err(() => fs.openSync(f, "r")));
console.log("000 open r+:", err(() => fs.openSync(f, "r+")));
console.log("000 access F_OK:", err(() => fs.accessSync(f, fs.constants.F_OK)));
console.log("000 access R_OK:", err(() => fs.accessSync(f, fs.constants.R_OK)));
console.log("000 access W_OK:", err(() => fs.accessSync(f, fs.constants.W_OK)));
console.log("000 access X_OK:", err(() => fs.accessSync(f, fs.constants.X_OK)));
console.log("000 copy from:", err(() => fs.copyFileSync(f, path.join(root, "copy"))));
console.log("000 Bun.file text:", await aerr(() => Bun.file(f).text()));
console.log("000 Bun.file bytes:", await aerr(() => Bun.file(f).bytes()));
console.log("000 promises readFile:", await aerr(() => fs.promises.readFile(f)));
fs.chmodSync(f, 0o400);
console.log("400 read:", err(() => fs.readFileSync(f, "utf8")), fs.readFileSync(f, "utf8"));
console.log("400 write:", err(() => fs.writeFileSync(f, "x")));
fs.chmodSync(f, 0o200);
console.log("200 write:", err(() => fs.writeFileSync(f, "hi")), "read:", err(() => fs.readFileSync(f)));
fs.chmodSync(f, 0o644);
console.log("644 read:", fs.readFileSync(f, "utf8"));
fs.chmodSync(f, 0o744);
console.log("744 access X_OK:", err(() => fs.accessSync(f, fs.constants.X_OK)));

// a directory's bits
fs.chmodSync(d, 0o000);
console.log("dir 000 readdir:", err(() => fs.readdirSync(d)));
console.log("dir 000 stat entry:", err(() => fs.statSync(f)));
console.log("dir 000 exists entry:", fs.existsSync(f));
console.log("dir 000 read entry:", err(() => fs.readFileSync(f)));
console.log("dir 000 create:", err(() => fs.writeFileSync(path.join(d, "g"), "x")));
console.log("dir 000 unlink:", err(() => fs.unlinkSync(f)));
console.log("dir 000 realpath:", err(() => fs.realpathSync(f)));
console.log("dir 000 chdir:", err(() => process.chdir(d)));
console.log("dir 000 stat itself:", (fs.statSync(d).mode & 0o777).toString(8));
fs.chmodSync(d, 0o555);
console.log("dir 555 readdir:", err(() => fs.readdirSync(d)), fs.readdirSync(d).join(","));
console.log("dir 555 create:", err(() => fs.writeFileSync(path.join(d, "g"), "x")));
console.log("dir 555 mkdir:", err(() => fs.mkdirSync(path.join(d, "sub"))));
console.log("dir 555 mkdir -p:", err(() => fs.mkdirSync(path.join(d, "a", "b"), { recursive: true })));
console.log("dir 555 unlink:", err(() => fs.unlinkSync(f)));
console.log("dir 555 rename:", err(() => fs.renameSync(f, path.join(root, "moved"))));
console.log("dir 555 rm -r:", err(() => fs.rmSync(d, { recursive: true })));
console.log("dir 555 write existing:", err(() => fs.writeFileSync(f, "still")));
fs.chmodSync(d, 0o311);
console.log("dir 311 readdir:", err(() => fs.readdirSync(d)));
console.log("dir 311 read entry:", fs.readFileSync(f, "utf8"));
const srv = net.createServer();
console.log("dir 555 bind:", await new Promise(r => {
  fs.chmodSync(d, 0o555);
  srv.once("error", (e: any) => r(`${e.code} ${e.syscall}`));
  srv.listen(path.join(d, "s.sock"), () => r("listening"));
}));
srv.close();
const child = (() => {
  try {
    Bun.spawnSync({ cmd: [process.execPath, "-e", "1"], cwd: root + "/x" });
    return "ok";
  } catch (e: any) {
    return `${e.code} ${e.path}`;
  }
});
fs.mkdirSync(root + "/x");
fs.chmodSync(root + "/x", 0o600);
console.log("spawn cwd 600:", child());
fs.chmodSync(root + "/x", 0o700);
fs.chmodSync(d, 0o755);
console.log("dir 755 readdir:", fs.readdirSync(d).sort().join(","));
fs.writeFileSync(path.join(d, "g"), "x");
fs.mkdirSync(path.join(d, "a", "b"), { recursive: true });
fs.renameSync(path.join(d, "g"), path.join(root, "moved"));
console.log("dir 755 create, mkdir -p, rename:", fs.readdirSync(d).sort().join(","), fs.existsSync(path.join(root, "moved")));

// rm -r stops at a directory whose bits refuse it, as an unprivileged rm -r
fs.writeFileSync(path.join(d, "a", "b", "leaf"), "x");
fs.chmodSync(path.join(d, "a", "b"), 0o555);
console.log("rm -r with a 555 subdirectory:", err(() => fs.rmSync(d, { recursive: true })));
fs.chmodSync(path.join(d, "a", "b"), 0o755);
fs.rmSync(d, { recursive: true });
console.log("rm -r after 755:", fs.existsSync(d));

// bun:sqlite's database file: unreadable, SQLITE_CANTOPEN; unwritable, opened read-only (SQLite's own fallback)
const dbp = path.join(root, "t.db");
const db0 = new Database(dbp);
db0.run("create table t (x)");
db0.close();
fs.chmodSync(dbp, 0o444);
const dbr = new Database(dbp);
console.log("sqlite 444 read:", JSON.stringify(dbr.query("select count(*) as n from t").get()));
console.log("sqlite 444 write:", err(() => dbr.run("insert into t values (1)")).split(" ")[0]);
dbr.close();
fs.chmodSync(dbp, 0o000);
console.log("sqlite 000 open:", err(() => new Database(dbp)).split(" ")[0]);
fs.chmodSync(root, 0o555);
console.log("sqlite create in 555:", err(() => new Database(path.join(root, "new.db"))).split(" ")[0]);
fs.chmodSync(root, 0o755);

// a read-only mount: EROFS for a write, its files still the guest's and readable
console.log("ro write:", err(() => fs.writeFileSync("/app/main.ts", "x")));
console.log("ro create:", err(() => fs.writeFileSync("/app/new.txt", "x")));
console.log("ro chmod:", err(() => fs.chmodSync("/app/main.ts", 0o000)));
console.log("ro access W_OK:", err(() => fs.accessSync("/app/main.ts", fs.constants.W_OK)));
console.log("ro read:", fs.readFileSync("/app/main.ts", "utf8").length > 0, fs.statSync("/app/main.ts").uid);
