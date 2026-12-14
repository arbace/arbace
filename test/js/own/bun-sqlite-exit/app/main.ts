// bun:sqlite at the end of the process and at the door of a file, of doc/js/SPEC.md §17.2's JS11.4 (the remaining rows of
// sqlite.test.js), each against what Bun's tests state: a database that cannot be opened (a directory outside the mounts,
// where the sandbox says ENOENT, JSS82 (a), a directory that is not there, a file that is not there to read or write) gives
// SQLite's own "unable to open database file" and nothing of the host's or the sandbox's words; a Statement made over a raw
// native object, with no Database behind it; the connections still open when the process ends closed by the VM's teardown,
// after the "exit" listeners (a WAL checkpointed and removed, a write stepped once finished and committed, a connection
// closed with close(false) while a prepare() statement is live included); and what an update hook throws, which ends a
// process that no "uncaughtException" listener holds with status 1 once the task is over, and goes on when one does; the
// Databases a ModuleGraph's code opened, closed when the graph is disposed; node:sqlite's DatabaseSync over the same connection;
// and what the collector finishes: a Statement abandoned after a write was stepped once is finalized at the next call on
// its connection (its hook called then, not in the collection), a closed Database's file released when the last of its
// statements is collected, and a Database collected with its statement closed (the write committed, no hook called).
import { constants, Database, Statement } from "bun:sqlite";
import { existsSync, statSync } from "node:fs";
import { DatabaseSync } from "node:sqlite";

const show = (label: string, v: unknown) => console.log(label + ":", JSON.stringify(v, (_, x) => (typeof x === "bigint" ? x + "n" : x)));
const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return `${e.name} ${e.code} ${e.errno}: ${e.message}`;
  }
};

// the door of a file
show("outside the mounts", err(() => new Database("/this/database/does/not/exist.sqlite")));
show("outside, readwrite", err(() => Database.open("/etc/app.sqlite", constants.SQLITE_OPEN_READWRITE)));
show("no directory", err(() => new Database("/data/nowhere/x.sqlite")));
show("no file, readonly", err(() => new Database("/data/missing.sqlite", { readonly: true })));
show("no file, readwrite", err(() => new Database("/data/missing.sqlite", { readwrite: true })));
show("create", err(() => new Database("/data/made.sqlite", { create: true }).close()));

// a Statement over a raw native object
{
  const ran: unknown[][] = [];
  const raw = (n: number) => ({ paramsCount: n, run: (...args: unknown[]) => void ran.push(args) });
  const a = new Statement(raw(0) as any);
  const b = new Statement(raw(1) as any);
  const c = new Statement(raw(1) as any);
  show("raw run", [Object.keys(a.run()), Object.keys(b.run(1)), Object.keys(c.run({ x: 1 })), ran]);
  show("raw refused", err(() => new (Statement as any)()));
}

const bun = process.execPath;
async function run(src: string) {
  await using p = Bun.spawn({ cmd: [bun, "-e", src], cwd: "/data", stdout: "pipe", stderr: "pipe" });
  const [stdout, stderr, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  return { stdout: stdout.trim(), stderr: stderr.split("\n").filter(l => /^(RangeError|error)/.test(l)), code };
}
const wal = (file: string) => (existsSync(file + "-wal") ? statSync(file + "-wal").size : 0);
const count = (file: string, table = "t") => {
  using db = new Database(file, { readonly: true });
  return (db.query(`SELECT count(*) AS n FROM ${table}`).get() as any).n;
};

// the WAL at the end of the process
for (const [label, body] of [
  ["open", ``],
  ["a statement kept", `globalThis.kept = db.prepare("SELECT * FROM t");`],
  ["close(false), a statement live", `const sel = db.prepare("SELECT * FROM t"); sel.get(); db.close();`],
  ["dropped, a statement live", `globalThis.ins = (() => { const d = new Database("/data/w.sqlite"); return d.prepare("INSERT INTO t VALUES (?)"); })(); ins.run(7);`],
] as const) {
  const file = "/data/w.sqlite";
  const src = `
    const { Database } = require("bun:sqlite");
    const db = new Database(${JSON.stringify(file)});
    db.exec("PRAGMA journal_mode=WAL; CREATE TABLE IF NOT EXISTS t (a); INSERT INTO t VALUES (1)");
    ${body}
    console.log("done");`;
  const r = await run(src);
  show("wal " + label, [r, wal(file), count(file)]);
}

// a write stepped once, finished when the process ends
{
  const src = `
    const { Database } = require("bun:sqlite");
    const db = new Database("/data/ins.sqlite");
    db.run("CREATE VIRTUAL TABLE ft USING fts5(x)");
    db.onInsert = () => {};
    db.prepare("INSERT INTO ft VALUES ('a'), ('b') RETURNING 1").iterate().next();
    console.log(db.run("INSERT INTO ft VALUES ('c')").changes);`;
  const r = await run(src);
  show("stepped insert", [r, count("/data/ins.sqlite", "ft")]);
}

// the "exit" listeners run before the connections are closed
{
  const src = `
    const { Database } = require("bun:sqlite");
    const db = new Database("/data/ex.sqlite");
    db.exec("PRAGMA journal_mode=WAL; CREATE TABLE t (a); INSERT INTO t VALUES (1), (2)");
    process.on("exit", code => console.log("exit", code, db.query("SELECT count(*) AS n FROM t").get().n));
    process.exitCode = 3;`;
  const r = await run(src);
  show("exit listener", [r, wal("/data/ex.sqlite"), count("/data/ex.sqlite")]);
}

// what a hook throws
{
  const prelude = `
    const { Database } = require("bun:sqlite");
    const db = new Database(":memory:");
    db.run("CREATE TABLE t (id INTEGER PRIMARY KEY)");
    db.onInsert = (_, table, rowid) => { throw new RangeError("thrown for " + rowid); };
    process.on("exit", code => console.log("exit", code));`;
  const alone = await run(`${prelude}
    console.log(JSON.stringify(db.run("INSERT INTO t VALUES (1)")));
    setImmediate(() => console.log("not reached"));`);
  show("hook throws, nothing listens", alone);
  const heard = await run(`${prelude}
    process.on("uncaughtException", e => console.log("caught", e.message));
    console.log(JSON.stringify(db.run("INSERT INTO t VALUES (1), (2)")));
    setTimeout(() => console.log("reached"), 0);`);
  show("hook throws, a listener", heard);
}

// the Databases of a module graph
{
  const calls: string[] = [];
  const graph = new Bun.ModuleGraph();
  const db = graph.run(() => {
    const d = new Database(":memory:");
    d.run("CREATE VIRTUAL TABLE ft USING fts5(x)");
    d.onInsert = (_, name) => void calls.push(name);
    return d;
  });
  db.prepare("INSERT INTO ft VALUES ('a') RETURNING 1").iterate().next();
  calls.length = 0;
  graph.dispose();
  show("graph disposed", [calls, err(() => db.run("SELECT 1")), new Database(":memory:").query("SELECT 1 AS one").get()]);
}

// node:sqlite
{
  const db = new DatabaseSync(":memory:");
  db.exec("CREATE TABLE t (id INTEGER PRIMARY KEY, s TEXT, n)");
  const ins = db.prepare("INSERT INTO t (s, n) VALUES (?, ?)");
  const r = ins.run("a", 1);
  ins.run("b", 2n ** 40n);
  const sel = db.prepare("SELECT * FROM t ORDER BY id");
  const row = sel.get() as any;
  show("node:sqlite", [r, Object.getPrototypeOf(row), row, sel.all().length, db.prepare("SELECT * FROM t WHERE id = 9").get(), db.isOpen, db.isTransaction]);
  show("node:sqlite named", db.prepare("SELECT $a AS a, :b AS b").get({ a: 1, b: "x" }));
  sel.setReadBigInts(true);
  sel.setReturnArrays(true);
  show("node:sqlite arrays", [sel.all(), [...sel.iterate()].length, sel.columns().map((c: any) => c.name)]);
  const bad = (() => {
    try {
      db.exec("SELEKT 1");
    } catch (e: any) {
      return [e.name, e.code, e.errcode, e.errstr, e.message];
    }
  })();
  show("node:sqlite error", bad);
  show("node:sqlite open", err(() => new DatabaseSync("/data/nowhere/x.sqlite")));
  db.close();
  show("node:sqlite closed", [db.isOpen, err(() => db.exec("SELECT 1"))]);
}

// the collector's finalizers
{
  const calls: string[] = [];
  const open = (file = ":memory:") => {
    const db = new Database(file);
    db.run("CREATE VIRTUAL TABLE ft USING fts5(x)");
    db.onInsert = (_, name) => void calls.push(name);
    return db;
  };
  const abandon = (db: Database) => {
    db.prepare("INSERT INTO ft VALUES ('a') RETURNING 1").iterate().next();
    calls.length = 0;
  };
  {
    using db = open();
    abandon(db);
    Bun.gc(true);
    const inGc = [...calls];
    const inTransaction = db.inTransaction;
    show("statement collected", [inGc, inTransaction, calls.includes("ft_data")]);
  }
  {
    calls.length = 0;
    using db = open("/data/gc1.sqlite");
    abandon(db);
    db.close();
    Bun.gc(true);
    const inGc = [...calls];
    using other = new Database("/data/gc1.sqlite");
    show("file released", [inGc, err(() => other.run("CREATE TABLE t (a)"))]);
  }
  {
    calls.length = 0;
    (() => {
      const db = open("/data/gc2.sqlite");
      db.function("lower2", (t: string) => t.toLowerCase());
      db.onInsert = () => void calls.push("hook");
      db.prepare("INSERT INTO ft VALUES ('b') RETURNING 1").iterate().next();
    })();
    calls.length = 0;
    Bun.gc(true);
    using db = new Database("/data/gc2.sqlite");
    show("database collected", [db.query("SELECT x FROM ft WHERE ft MATCH 'b'").all(), calls]);
  }
}
