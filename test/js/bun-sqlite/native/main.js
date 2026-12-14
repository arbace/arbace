// bun:sqlite's statement as Bun's native object shows it, and columnTypes refused on a statement that writes (doc/js/SPEC.md
// §17.2's JS10.8, the fixes the measurement of Bun's sqlite tests found): stmt.native's columns, columnsCount, paramsCount and
// readonly, an ordinary object that takes properties; columnTypes on INSERT, UPDATE and DELETE an Error, declaredTypes
// still given. Printed with JSON.stringify.
import { Database } from "bun:sqlite";

const out = (label, v) => console.log(label + " " + JSON.stringify(v));
const db = new Database(":memory:");
db.run("CREATE TABLE t (id INTEGER PRIMARY KEY, name TEXT, w REAL)");
db.run("INSERT INTO t (name, w) VALUES ('a', 1.5)");
const sel = db.prepare("SELECT id, name, w * 2 AS twice FROM t WHERE id > ?");
out("native columns", sel.native.columns);
out("native columnsCount", sel.native.columnsCount);
out("native paramsCount", sel.native.paramsCount);
out("native readonly", sel.native.readonly);
out("native is one object", sel.native === sel.native);
out("native not the statement", sel.native !== sel);
sel.native.mine = 1;
out("native takes a property of its own", sel.native.mine);
out("columnTypes on a read", db.prepare("SELECT id, name, w FROM t").columnTypes);
for (const sql of ["INSERT INTO t (name) VALUES ('b')", "UPDATE t SET name = 'c'", "DELETE FROM t WHERE id = 9"]) {
  const st = db.prepare(sql);
  out("readonly " + sql.split(" ")[0], st.readonly);
  try { st.columnTypes; out("columnTypes " + sql.split(" ")[0], "no error"); }
  catch (e) { out("columnTypes " + sql.split(" ")[0], [e.constructor.name, e.message]); }
  out("declaredTypes " + sql.split(" ")[0], st.declaredTypes);
  out("native columnsCount " + sql.split(" ")[0], st.native.columnsCount);
}
out("rows unchanged", db.query("SELECT name FROM t").all());
