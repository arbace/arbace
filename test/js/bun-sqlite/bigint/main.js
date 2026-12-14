// bun:sqlite's integers (doc/js/SPEC.md §17.2's JS10.8; docs/runtime/sqlite.mdx, "Integers"): numbers by default, rounded
// past 53 bits; BigInts with safeIntegers, by the Database's option and by the Statement's safeIntegers(); a BigInt
// beyond 64 bits a RangeError in safeIntegers mode, its low 64 bits otherwise; lastInsertRowid a BigInt in that mode.
import { Database } from "bun:sqlite";

const show = v => (typeof v === "bigint" ? v.toString() + "n" : JSON.stringify(v));
const big = BigInt(Number.MAX_SAFE_INTEGER) + 102n;

const safe = new Database(":memory:", { safeIntegers: true });
const r = safe.query("SELECT " + big + " AS max_int").get();
console.log("safe max_int", show(r.max_int), typeof r.max_int);
console.log("safe small", show(safe.query("SELECT 7 AS n").get().n));
console.log("safe real stays number", show(safe.query("SELECT 1.5 AS n").get().n));
safe.run("CREATE TABLE test (id INTEGER PRIMARY KEY, value INTEGER)");
const ins = safe.query("INSERT INTO test (value) VALUES ($value)");
try {
  ins.run({ $value: BigInt(Number.MAX_SAFE_INTEGER) ** 2n });
} catch (e) {
  console.log("safe out of range", e.constructor.name, e.message);
}
const res = ins.run({ $value: -(2n ** 63n) });
console.log("safe lastInsertRowid", show(res.lastInsertRowid), res.changes);
console.log("safe min int64", show(safe.query("SELECT value FROM test").get().value));

const plain = new Database(":memory:", { safeIntegers: false });
console.log("plain max_int", show(plain.query("SELECT " + big + " AS max_int").get().max_int));
console.log("plain low 64 bits", show(plain.query("SELECT ? AS v").get(2n ** 64n - 1n).v));
console.log("plain bigint in range", show(plain.query("SELECT ? AS v").get(12345678901234567n).v));
const q = plain.prepare("SELECT 9007199254741093 AS max_int");
console.log("statement default", q.safeIntegers());
console.log("statement on", show(q.safeIntegers(true).get().max_int), q.safeIntegers());
console.log("statement off", show(q.safeIntegers(false).get().max_int));
console.log("number unsafe binds as REAL", show(plain.query("SELECT typeof(?) AS t").get(2 ** 60).t));
console.log("number safe binds as INTEGER", show(plain.query("SELECT typeof(?) AS t").get(2 ** 52).t));
console.log("negative zero binds as REAL", show(plain.query("SELECT typeof(?) AS t").get(-0).t));
