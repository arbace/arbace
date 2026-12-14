// bun:sqlite's transactions (doc/js/SPEC.md §17.2's JS10.8; docs/runtime/sqlite.mdx, "Transactions"): db.transaction(fn)
// begins, commits, and rolls back on a throw; its deferred, immediate and exclusive versions; a transaction inside another
// is a savepoint, rolled back alone; inTransaction; the wrapped function's this and arguments.
import { Database } from "bun:sqlite";

const db = Database.open(":memory:");
db.run("CREATE TABLE expenses (id INTEGER PRIMARY KEY AUTOINCREMENT, note TEXT, dollars INTEGER)");
db.run("CREATE TABLE cats (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT UNIQUE, age INTEGER)");
const insertExpense = db.prepare("INSERT INTO expenses (note, dollars) VALUES (?, ?)");
const insert = db.prepare("INSERT INTO cats (name, age) VALUES ($name, $age)");
const names = () => db.query("SELECT name FROM cats ORDER BY id").values().flat().join(",");

const insertCats = db.transaction(function (cats) {
  console.log("inside", db.inTransaction, this === undefined ? "no this" : this.label);
  for (const cat of cats) insert.run(cat);
  return cats.length;
});
console.log("before", db.inTransaction);
console.log("count", insertCats([{ $name: "Keanu", $age: 2 }, { $name: "Salem", $age: 4 }]));
console.log("after", db.inTransaction, names());
try {
  insertCats([{ $name: "Crookshanks", $age: 1 }, { $name: "Keanu", $age: 9 }]);
} catch (e) {
  console.log("rolled back:", e.message, db.inTransaction, names());
}
console.log("with this", insertCats.call({ label: "a this" }, [{ $name: "Tom", $age: 3 }]));
for (const kind of ["deferred", "immediate", "exclusive"]) {
  console.log(kind, insertCats[kind]([{ $name: kind, $age: 1 }]), typeof insertCats[kind].immediate);
}
console.log("database", insertCats.database === db);

const adopt = db.transaction(cats => {
  insertExpense.run("adoption fees", 20);
  try {
    insertCats(cats);
  } catch (e) {
    console.log("inner rolled back:", e.message, db.inTransaction);
  }
  insertExpense.run("food", 5);
});
adopt([{ $name: "Joey", $age: 2 }, { $name: "Joey", $age: 4 }]);
console.log("nested", names(), JSON.stringify(db.query("SELECT note, dollars FROM expenses ORDER BY id").values()));

const fail = db.transaction(() => {
  insertExpense.run("never", 1);
  insertCats([{ $name: "Ghost", $age: 1 }]);
  throw new Error("outer fails");
});
try {
  fail();
} catch (e) {
  console.log("outer rolled back:", e.message, db.inTransaction, names(), db.query("SELECT count(*) AS n FROM expenses").get().n);
}
