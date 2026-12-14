// bun:sqlite's rows, bindings and counts of doc/js/SPEC.md §17.2's JS11.4l, each against what Bun's tests state: the column
// name transform of bun:internal-for-testing (called once a name until the names change, its result a string, what it
// throws ending the run, the busy rule); the keys read after a schema change; the values a statement binds (objects that
// bind by name and those that are values, an empty array, db.prepare's single value, strict mode's missing names, own
// properties only); changes as the statement's own (FTS5's COMMIT, a multi-statement run's sum); the reset's error of a
// get(); a statement finalized while it is bound; serialize's Buffer; null bytes; raw()'s bytes; a transaction whose
// callback returns a rejected promise.
import { Database } from "bun:sqlite";
import { setSQLiteColumnNameTransform as setTransform } from "bun:internal-for-testing";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return `${e.name}${e.code ? " " + e.code : ""}: ${e.message}`;
  }
};
const show = (label: string, v: unknown) => console.log(label + ":", JSON.stringify(v));

// the column name transform
{
  const db = new Database(":memory:");
  db.run("CREATE TABLE t (a, b); INSERT INTO t VALUES (1, 2), (3, 4)");
  const q = db.query("SELECT * FROM t");
  const calls: string[] = [];
  setTransform(q, (n: string) => (calls.push(n), n + "!"));
  show("transformed", [q.all(), q.get(), [...q.iterate()], q.values(), q.columnNames]);
  db.run("ALTER TABLE t RENAME COLUMN b TO c");
  show("after a rename", q.get());
  show("calls", calls);
  setTransform(q, () => 7);
  show("a number", q.get());
  setTransform(q, () => Symbol("s"));
  show("a symbol", err(() => q.get()));
  const boom = new RangeError("boom");
  setTransform(q, () => { throw boom; }); // prettier-ignore
  let caught: unknown;
  try { q.all(); } catch (e) { caught = e; } // prettier-ignore
  show("thrown unchanged", caught === boom);
  show("no cursor left", err(() => db.run("CREATE TABLE u (a); DROP TABLE u")));
  setTransform(q, (n: string) => (q.get(), n));
  show("busy", err(() => q.get()));
  setTransform(q, null);
  show("removed", q.get());
  show("not a function", err(() => setTransform(q, 1)));
  q.finalize();
  show("finalized", err(() => setTransform(q, () => "x")));
}

// the keys after a schema change, for a statement that ran before it
{
  const db = new Database(":memory:");
  db.run("CREATE TABLE t (id INTEGER PRIMARY KEY, a, b); INSERT INTO t VALUES (1, 'A', 'B')");
  const kept = db.prepare("SELECT * FROM t");
  kept.get();
  db.run("ALTER TABLE t ADD COLUMN c DEFAULT 'C'");
  show("schema change", [kept.get(), kept.values(), kept.columnNames]);
}

// binding
{
  const db = new Database(":memory:");
  db.run("CREATE TABLE t (a)");
  const ins = db.prepare("INSERT INTO t VALUES (?)");
  for (const v of [new Date(0), new Map(), /x/, new String("x"), new Error("e")]) show("bind " + Object.prototype.toString.call(v), err(() => ins.run(v)));
  const q = db.query("SELECT ? AS a");
  show("kept and cleared", [q.get("x"), q.get(), q.get([]), q.get()]);
  show("rest ignored", db.query("SELECT $a AS a").get({ $a: 4 }, "ignored"));
  show("null prototype", db.query("SELECT $a AS a").get(Object.assign(Object.create(null), { $a: 2 })));
  show("prepare's value", [db.prepare("SELECT ? AS a", "x").get(), db.prepare("SELECT ? AS a, ? AS b", 5).get(), db.prepare("SELECT 1 AS a", "x").get()]);
  const strict = new Database(":memory:", { strict: true });
  show("strict missing", ["select :p a", "select $1 a", "select ? a, $n b"].map(s => err(() => strict.query(s).get({}))));
  const reads: unknown[] = [];
  const params = new Proxy({ $a: 1, b: 2 }, { getOwnPropertyDescriptor(t, k) { reads.push(k); return Reflect.getOwnPropertyDescriptor(t, k); } }); // prettier-ignore
  show("own reads", [db.query("SELECT $a AS a, $b AS b").get(params), reads]);
  const fin = db.query("SELECT $x AS x");
  show("finalized while bound", err(() => fin.get({ get $x() { fin.finalize(); return 1; } }))); // prettier-ignore
  const u8 = new Uint8Array([1, 2]);
  u8.buffer.transfer();
  show("detached", db.query("SELECT typeof(?) AS t").get(u8));
}

// changes
{
  const db = new Database(":memory:");
  db.run("CREATE TABLE t (a); CREATE VIRTUAL TABLE ft USING fts5(x)");
  show("sum", db.run("INSERT INTO t VALUES (1); INSERT INTO t VALUES (2), (3); SELECT a FROM t; CREATE TABLE o (a);").changes);
  db.run("BEGIN");
  db.run("INSERT INTO ft VALUES ('a')");
  show("commit", db.run("COMMIT").changes);
  show("vertical tab", err(() => db.run("SELECT 1; \vSELECT nmae FROM t")) + " at " + (() => { try { db.run("\vSELECT nmae FROM t"); } catch (e: any) { return e.byteOffset; } })()); // prettier-ignore
}

// the reset's error of a get() that left a row
{
  const db = new Database(":memory:");
  db.exec("PRAGMA foreign_keys = ON; CREATE TABLE p (id INTEGER PRIMARY KEY); CREATE TABLE c (id INTEGER PRIMARY KEY, pid REFERENCES p(id) DEFERRABLE INITIALLY DEFERRED)"); // prettier-ignore
  const s = db.prepare("INSERT INTO c VALUES (1, 9) RETURNING id");
  show("deferred", [err(() => s.get()), db.query("SELECT count(*) AS n FROM c").get()]);
}

// serialize, null bytes, fileControl, raw
{
  const db = new Database(":memory:");
  db.run("CREATE TABLE t (a)");
  show("serialize", Buffer.isBuffer(db.serialize()));
  show("null bytes", [err(() => db.serialize("main\0x")), err(() => db.fileControl("main\0x", 10, 0)), err(() => Database.setCustomSQLite("x\0y"))]);
  show("fileControl", err(() => db.fileControl(10, new ArrayBuffer(8))));
  show("raw", db.query("SELECT 1 AS i, 'ab' AS s, NULL AS n").raw().map(r => r.map((v: any) => (v ? [...v] : v))));
  const other = new Database(":memory:");
  other.run("CREATE TABLE t (a)");
  show("closed while named", err(() => other.serialize({ toString() { other.close(); return "main"; } } as any))); // prettier-ignore
}

// a transaction whose callback returns a rejected promise
{
  const db = new Database(":memory:");
  db.run("CREATE TABLE t (a)");
  const p = db.transaction(() => (db.run("INSERT INTO t VALUES (1)"), Promise.reject(new Error("no"))))();
  p.catch(() => {});
  show("rejected", [db.query("SELECT count(*) AS n FROM t").get(), db.inTransaction]);
}
