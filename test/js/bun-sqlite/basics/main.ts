// bun:sqlite's statements (doc/js/SPEC.md §17.2's JS10.8): Database in memory, query's cache and prepare, a Statement's
// run, all, get, values, iterate, columnNames, paramsCount, as(Class), toString; named and positional bindings, strict
// mode; using. Every line printed with JSON.stringify, so that console's formatting is not judged here.
import { Database, Statement } from "bun:sqlite";
import Default from "bun:sqlite";

const out = (label: string, v: unknown) => console.log(label + " " + JSON.stringify(v));

out("default is Database", Default === Database);
const db = new Database(":memory:");
out("hello", db.query("select 'Hello world' as message;").get());
db.run("CREATE TABLE cats (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT UNIQUE, age INTEGER, weight REAL)");
const insert = db.prepare("INSERT INTO cats (name, age, weight) VALUES ($name, $age, $weight)");
out("instanceof Statement", insert instanceof Statement);
out("run prefixed", insert.run({ $name: "Joey", $age: 2, $weight: 4.5 }));
out("run bare", insert.run({ name: "Sally", age: 4, weight: 3.25 }));
out("run positional", db.prepare("INSERT INTO cats (name, age) VALUES (?, ?)").run("Junior", 1));
out("run array", db.prepare("INSERT INTO cats (name, age) VALUES (?1, ?2)").run(["Keanu", 7]));
out("paramsCount", insert.paramsCount);
out("all", db.query("SELECT name, age FROM cats ORDER BY id").all());
out("get first row", db.query("SELECT name FROM cats ORDER BY id").get());
out("get by id", db.query("SELECT name FROM cats WHERE id = ?").get(2));
out("get none", db.query("SELECT name FROM cats WHERE id = ?").get(99));
out("values", db.query("SELECT id, name FROM cats WHERE age > ? ORDER BY id").values(1));
out("columnNames", db.query("SELECT id, name AS who, age * 2 AS twice FROM cats").columnNames);
const names: string[] = [];
for (const row of db.query("SELECT name FROM cats ORDER BY id DESC").iterate()) names.push((row as any).name);
out("iterate", names);
const ages: number[] = [];
for (const row of db.query("SELECT age FROM cats ORDER BY age")) ages.push((row as any).age);
out("for of", ages);

class Cat {
  name!: string;
  age!: number;
  get senior() {
    return this.age >= 4;
  }
}
const cats = db.query("SELECT name, age FROM cats ORDER BY id").as(Cat).all() as Cat[];
out("as(Cat)", cats.map(c => [c.name, c instanceof Cat, c.senior]));

out("cache same", db.query("SELECT 1") === db.query("SELECT 1"));
out("prepare fresh", db.prepare("SELECT 1") === db.prepare("SELECT 1"));
const p = db.query("SELECT $param AS v;");
out("toString before", p.toString());
p.run({ $param: 42 });
out("toString after", p.toString());
out("types", db.query("SELECT 1 AS i, 1.5 AS r, 'x' AS t, NULL AS n").get());
const blob = db.query("SELECT x'00ff10' AS b").get() as { b: Uint8Array };
out("blob", [blob.b instanceof Uint8Array, Array.from(blob.b)]);
out("blob bound", db.query("SELECT hex(?) AS h").get(new Uint8Array([1, 2, 254])));
out("boolean bound", db.query("SELECT ? AS t, ? AS f").get(true, false));

const strict = new Database(":memory:", { strict: true });
try {
  strict.query("SELECT $message;").all({ messag: "Hello world" });
} catch (e: any) {
  out("strict missing", e.message);
}
out("strict bare", strict.query("SELECT $message AS m;").all({ message: "Hello world" }));
out("not strict missing", db.query("SELECT $message AS m;").all({ messag: "Hello world" }));
{
  using scoped = new Database(":memory:");
  using q = scoped.query("select 'Hello world' as message;");
  out("using", q.get());
}
db.close();
