// bun:sqlite's errors (doc/js/SPEC.md §17.2's JS10.8): SQLiteError with code (the extended result code's name), errno (its
// number) and byteOffset; the binding errors; the statements' lifetime; loadExtension refused (SQLite is built without
// loadable extensions).
import { Database, SQLiteError } from "bun:sqlite";

const fail = (label, f) => {
  try {
    f();
    console.log(label, "did not throw");
  } catch (e) {
    console.log(label, e.name, e.code, e.errno, e.byteOffset, JSON.stringify(e.message), e instanceof SQLiteError);
  }
};

const db = new Database(":memory:");
db.run("CREATE TABLE t (id INTEGER PRIMARY KEY, x INTEGER UNIQUE NOT NULL, y REFERENCES t(id))");
db.run("PRAGMA foreign_keys = ON");
db.run("INSERT INTO t (x) VALUES (1)");
fail("unique", () => db.run("INSERT INTO t (x) VALUES (1)"));
fail("not null", () => db.query("INSERT INTO t (x) VALUES (NULL)").run());
fail("foreign key", () => db.run("INSERT INTO t (x, y) VALUES (2, 99)"));
fail("syntax", () => db.query("SELECT * FROM t WHERE valuez"));
fail("syntax at byte", () => db.prepare("SELECT 1 FROM t WHERZ x = 1"));
fail("no such table", () => db.query("SELECT * FROM missing_table"));
fail("script byte offset", () => db.run("INSERT INTO t (x) VALUES (5); SELEC 2"));
fail("empty", () => db.query(""));
fail("no statement", () => db.prepare(" ; "));
fail("run no statement", () => db.run("-- nothing"));
fail("count", () => db.query("SELECT ?, ?").all(1));
fail("binding", () => db.query("SELECT ?").all(Symbol("s")));
fail("binding object", () => db.query("SELECT ?").all([{}]));
fail("as null", () => db.query("SELECT 1").as(null));
fail("as arrow", () => db.query("SELECT 1").as(() => {}));
fail("constructed", () => new SQLiteError());
fail("load extension", () => db.loadExtension("myext"));
console.log("setCustomSQLite", Database.setCustomSQLite("/lib/libsqlite3.so"));
const s = db.prepare("SELECT x FROM t");
s.finalize();
fail("finalized", () => s.all());
fail("finalized reader", () => s.reader);
console.log("finalized toString", JSON.stringify(s.toString()));
const it = db.prepare("SELECT x FROM t").iterate();
const st = db.prepare("SELECT x FROM t");
const iter = st.iterate();
console.log("first", JSON.stringify(iter.next().value));
st.all();
fail("invalidated", () => iter.next());
console.log("iterator done", JSON.stringify([...it]));
console.log("still usable", db.query("SELECT count(*) AS n FROM t").get().n);
