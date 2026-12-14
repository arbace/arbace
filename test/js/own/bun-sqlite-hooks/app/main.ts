// bun:sqlite's update hooks of doc/js/SPEC.md §17.2's JS11.4g, each against what Bun's tests state: onInsert, onUpdate and
// onDelete called for their kind of change with the Database (as this and the first argument), the table, the rowid and
// the schema; read back, removed by null and undefined, refused when not callable; the rowid a BigInt in safeIntegers
// mode; the busy rule while a hook runs; what a hook throws given to "uncaughtException" with the statement going on; and
// a file in a directory that does not exist refused as SQLite refuses it.
import { Database } from "bun:sqlite";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return `${e.name}${e.code ? " " + e.code : ""}: ${e.message}`;
  }
};
const names = ["onInsert", "onUpdate", "onDelete"] as const;
const table = (db: Database) => (db.run("CREATE TABLE t (id INTEGER PRIMARY KEY, a)"), db);

const db = table(new Database(":memory:"));
console.log("unset:", JSON.stringify(names.map(n => (db as any)[n])), "own keys:", JSON.stringify(Object.keys(db)));
const calls: unknown[] = [];
for (const n of names) (db as any)[n] = function (this: unknown, d: unknown, ...rest: unknown[]) { calls.push([n, this === db && d === db, ...rest]); };
db.run("INSERT INTO t VALUES (7, 'a'), (8, 'b')");
db.run("UPDATE t SET a = 'c' WHERE id = 8");
db.run("DELETE FROM t WHERE id = 7");
db.query("INSERT INTO t VALUES (3, 'r') RETURNING id").all();
console.log("calls:", JSON.stringify(calls));

calls.length = 0;
db.onInsert = null;
db.onDelete = undefined;
console.log("removed:", JSON.stringify(names.map(n => typeof (db as any)[n])));
db.run("INSERT INTO t VALUES (1, 'x'); UPDATE t SET a = 'y' WHERE id = 1; DELETE FROM t WHERE id = 1");
console.log("only onUpdate:", JSON.stringify(calls));
db.onUpdate = null;
for (const v of [1, "f", {}, true]) console.log("not a hook:", JSON.stringify(v), err(() => ((db as any).onInsert = v)));

const big = table(new Database(":memory:", { safeIntegers: true }));
big.onInsert = (_: unknown, __: unknown, rowid: unknown) => console.log("safeIntegers rowid:", typeof rowid, String(rowid));
big.run("INSERT INTO t VALUES (9007199254740993, 'b')");

db.onInsert = () => console.log("busy in a hook:", err(() => db.run("SELECT 1")), "/", err(() => db.onInsert));
db.run("INSERT INTO t VALUES (20, 'z')");

process.on("uncaughtException", (e: any, origin: string) => console.log("uncaught:", e.message, origin));
db.onInsert = (_: unknown, __: unknown, rowid: number) => {
  if (rowid !== 31) throw new RangeError("thrown for " + rowid);
};
console.log("the statement goes on:", JSON.stringify(db.run("INSERT INTO t VALUES (30, 'a'), (31, 'b'), (32, 'c')")));
console.log("rows:", JSON.stringify(db.query("SELECT count(*) AS n FROM t").get()));

console.log("a missing directory:", err(() => new Database("/app/no-such-directory/x.sqlite")));
