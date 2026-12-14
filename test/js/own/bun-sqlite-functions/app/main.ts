// bun:sqlite's user-defined functions of doc/js/SPEC.md §17.2's JS11.4b, each against what Bun's documentation and tests
// state: function() with its options (varargs, deterministic, directOnly, safeIntegers) and the conversions of its
// arguments and result; aggregate() with start, step, result and inverse (a window function); what a callback throws
// coming out of the call unchanged; the busy rule (a connection whose function runs refuses every call); the arguments'
// checks and SQLite's refusals.
import { Database } from "bun:sqlite";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e === null || typeof e !== "object" ? "thrown " + String(e) : `${e.name}${e.code ? " " + e.code : ""}: ${e.message}`;
  }
};

const db = new Database(":memory:");
console.log("returns the database:", db.function("one", () => 1) === db, db.function("two", {}, () => 2) === db);
console.log("called:", JSON.stringify(db.query("SELECT one() + two() AS n").get()));

db.function("echo", (a: unknown) => a);
const row = db.query("SELECT typeof(echo(1)) AS i, typeof(echo(1.5)) AS r, echo('é😀') AS t, echo(x'0102') AS b, echo(NULL) AS n").get() as any;
console.log("arguments and results:", row.i, row.r, row.t, Array.from(row.b), row.n);
db.function("conv", { varargs: true }, (...xs: unknown[]) => xs.length);
console.log("varargs:", JSON.stringify(db.query("SELECT conv() AS a, conv(1, 2, 3) AS b").get()));
db.function("big", { safeIntegers: true }, (a: unknown) => typeof a);
console.log("safeIntegers:", JSON.stringify(db.query("SELECT big(1) AS a").get()));
db.function("bad", () => ({}));
console.log("an object is not a result:", err(() => db.query("SELECT bad()").get()));
db.function("range", { safeIntegers: true }, () => 2n ** 63n);
console.log("a BigInt out of range:", err(() => db.query("SELECT range()").get()));

class MyError extends Error {}
const mine = new MyError("mine");
db.function("thrower", () => {
  throw mine;
});
let caught: unknown;
try {
  db.query("SELECT thrower()").all();
} catch (e) {
  caught = e;
}
console.log("what a function throws comes out unchanged:", caught === mine);
console.log("thrown string:", err(() => db.run("SELECT thrower()")));

db.run("CREATE TABLE t (k, a)");
db.run("INSERT INTO t VALUES ('x', 1), ('x', 2), ('y', 3), ('y', 4), ('y', 5)");
db.aggregate("total", { start: 100, step: (s: number, a: number) => s + a });
console.log("aggregate:", JSON.stringify(db.query("SELECT total(a) AS g FROM t").get()), JSON.stringify(db.query("SELECT total(a) AS g FROM t WHERE 0").get()));
db.aggregate("list", { start: () => [], step: (l: number[], a: number) => void l.push(a), result: (l: number[]) => l.join() });
console.log("groups:", JSON.stringify(db.query("SELECT k, list(a) AS g FROM t GROUP BY k ORDER BY k").values()));
db.aggregate("win", { start: 0, step: (s: number, a: number) => s + a, inverse: (s: number, a: number) => s - a, result: (s: number) => s * 10 });
console.log("window:", JSON.stringify(db.query("SELECT win(a) OVER (ORDER BY a ROWS BETWEEN 1 PRECEDING AND 1 FOLLOWING) AS g FROM t").values()));
console.log("not a window function:", err(() => db.query("SELECT total(a) OVER (ORDER BY a) FROM t")));

const errors: string[] = [];
db.function("busy", (a: number) => (errors.push(err(() => db.run("SELECT 1"))), a));
db.query("SELECT busy(a) FROM t WHERE a < 3").all();
console.log("busy:", errors.join(" | "));
console.log("free again:", JSON.stringify(db.query("SELECT 1 AS a").get()));

console.log("no name:", err(() => db.function("", () => 1)));
console.log("options:", err(() => db.function("f", 1 as any, () => 1)));
console.log("boolean option:", err(() => db.function("f", { varargs: 1 } as any, () => 1)));
console.log("step:", err(() => db.aggregate("g", {} as any)));
console.log("NUL:", err(() => db.function("a\0b", () => 1)).split(":")[0]);
console.log("misuse:", err(() => db.function("é".repeat(128), () => 1)));
db.close();
console.log("closed:", err(() => db.function("f", () => 1)));
