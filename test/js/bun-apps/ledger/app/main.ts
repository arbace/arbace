// The ledger's run (doc/js/SPEC.md §17.2's JS10.10): a user's bookkeeping session over a SQLite file on the writable mount
// /data: the migrations applied, accounts opened, transfers made and refused (each refused one leaving nothing behind), a
// batch imported line by line in savepoints, the books reported, the file closed and opened again (nothing migrated twice,
// everything kept), and the database's own refusals by their codes.
import { Database } from "bun:sqlite";
import { Account, Ledger, LedgerError, SQLiteError } from "./ledger.ts";

const file = process.env.LEDGER_DB ?? "/data/books.sqlite";
const cents = (c: number | bigint) => {
  const n = Number(c);
  return (n < 0 ? "-" : "") + Math.floor(Math.abs(n) / 100) + "." + String(Math.abs(n) % 100).padStart(2, "0");
};

function attempt(what: string, f: () => unknown) {
  try {
    console.log(what + ":", f());
  } catch (e) {
    if (e instanceof SQLiteError) console.log(what + ": refused by SQLite", e.code, e.message);
    else if (e instanceof LedgerError) console.log(what + ": refused,", e.message);
    else if (e instanceof Error) console.log(what + ": " + e.name + ": " + e.message);
    else throw e;
  }
}

function report(l: Ledger) {
  console.log("books:");
  for (const a of l.db.query("SELECT id, name, kind, closed FROM accounts ORDER BY id").as(Account).iterate())
    console.log("  " + a.label.padEnd(26) + cents(l.balance(a.name)).padStart(10));
  const [[n, total]] = l.db.query("SELECT count(*), coalesce(sum(cents), 0) FROM postings").values() as [number, number][];
  console.log("  postings", n, "summing to", total);
}

let l = new Ledger(file);
console.log("opened", file, "migrations applied", l.applied);
for (const [name, kind] of [["checking", "asset"], ["savings", "asset"], ["salary", "income"], ["rent", "expense"], ["food", "expense"]])
  console.log("account", l.open(name, kind).label);
attempt("open checking again", () => l.open("checking", "asset"));
attempt("open of a kind not allowed", () => l.open("cash", "liability"));

attempt("pay salary", () => l.transfer("2026-12-01", "December salary", "salary", "checking", 320000));
attempt("pay rent", () => l.transfer("2026-12-02", "rent", "checking", "rent", 125000));
attempt("save", () => l.transfer("2026-12-03", "to savings", "checking", "savings", 100000));
attempt("overdraw", () => l.transfer("2026-12-04", "a new laptop", "checking", "food", 250000));
attempt("no such account", () => l.transfer("2026-12-04", "lunch", "wallet", "food", 1200));
attempt("half a cent", () => l.transfer("2026-12-04", "rounding", "checking", "food", 0.5));

const batch = l.importBatch([
  ["2026-12-05", "groceries", "checking", "food", 8450],
  ["2026-12-06", "too much", "savings", "food", 500000],
  ["2026-12-07", "market", "checking", "food", 3120],
  ["2026-12-08", "from nowhere", "lottery", "checking", 100],
]);
console.log("batch:", batch.done, "done,", batch.refused.length, "refused:", batch.refused.join("; "));
l.closeAccount("savings");
attempt("into a closed account", () => l.transfer("2026-12-09", "more savings", "checking", "savings", 100));
report(l);

const month = l.db.query(
  "SELECT a.name AS name, sum(-p.cents) AS spent FROM postings p JOIN accounts a ON a.id = p.account JOIN transfers t ON t.id = p.transfer " +
    "WHERE a.kind = 'expense' AND t.day LIKE $month GROUP BY a.name ORDER BY spent",
);
console.log("spent in December:", month.all({ month: "2026-12-%" }).map((r: any) => r.name + " " + cents(-r.spent)).join(", "));
console.log("columns:", month.columnNames.join(","), "params:", month.paramsCount);
const big = l.db.query("SELECT sum(cents) * 30000000000 AS huge FROM postings WHERE cents > 0").safeIntegers(true).get() as { huge: bigint };
console.log("a sum past 2^53 as a BigInt:", typeof big.huge, big.huge);

l.db.close();
attempt("after close", () => l.balance("checking"));

l = new Ledger(file);
console.log("opened again, migrations applied", l.applied, "user_version",
  (l.db.query("PRAGMA user_version").get() as { user_version: number }).user_version);
report(l);
const memos = l.db.query("SELECT day, memo FROM transfers ORDER BY id").values().map(([d, m]) => d + " " + m);
console.log("transfers:", memos.join(" | "));
const first = l.db.query("SELECT day, memo FROM transfers ORDER BY day, id").get() as { day: string; memo: string };
console.log("the books start on", first.day, "with", first.memo);
attempt("a posting for no transfer", () => l.db.run("INSERT INTO postings (transfer, account, cents) VALUES (99, 1, 1)"));
l.db.close();

const ro = new Database(file, { readonly: true });
attempt("a write through a read-only handle", () => ro.run("DELETE FROM postings"));
console.log("read-only count:", (ro.query("SELECT count(*) AS n FROM transfers").get() as { n: number }).n);
ro.close();
