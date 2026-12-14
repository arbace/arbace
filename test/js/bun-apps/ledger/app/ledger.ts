// The ledger's store (doc/js/SPEC.md §17.2's JS10.10): a double-entry ledger in a SQLite file, through bun:sqlite as Bun's
// docs/runtime/sqlite.mdx documents it (Database with create and strict, run, query and its cache, prepare, get, all, values,
// iterate, as(Class), named bindings, transaction with its deferred and immediate forms and nested savepoints, safeIntegers,
// SQLiteError's code). Arbace's own code.
import { Database, SQLiteError } from "bun:sqlite";

// The migrations, each run once in a transaction of its own; PRAGMA user_version counts those applied.
const migrations: string[][] = [
  [
    "CREATE TABLE accounts (id INTEGER PRIMARY KEY, name TEXT NOT NULL UNIQUE, kind TEXT NOT NULL CHECK (kind IN ('asset', 'income', 'expense')))",
    "CREATE TABLE transfers (id INTEGER PRIMARY KEY, day TEXT NOT NULL, memo TEXT NOT NULL)",
    "CREATE TABLE postings (transfer INTEGER NOT NULL REFERENCES transfers(id), account INTEGER NOT NULL REFERENCES accounts(id), cents INTEGER NOT NULL)",
  ],
  [
    "CREATE INDEX postings_account ON postings(account)",
    "ALTER TABLE accounts ADD COLUMN closed INTEGER NOT NULL DEFAULT 0",
  ],
];

export class Account {
  id!: number;
  name!: string;
  kind!: string;
  closed!: number;
  get label(): string {
    return this.name + " (" + this.kind + (this.closed ? ", closed" : "") + ")";
  }
}

export class LedgerError extends Error {}

export class Ledger {
  readonly db: Database;
  readonly applied: number;

  constructor(file: string) {
    this.db = new Database(file, { create: true, strict: true });
    this.db.run("PRAGMA foreign_keys = ON");
    const version = () => (this.db.query("PRAGMA user_version").get() as { user_version: number }).user_version;
    let v = version();
    const start = v;
    for (; v < migrations.length; v++) {
      this.db.transaction(() => {
        for (const sql of migrations[v]) this.db.run(sql);
        this.db.run("PRAGMA user_version = " + (v + 1));
      })();
    }
    this.applied = v - start;
  }

  open(name: string, kind: string): Account {
    return this.db
      .query("INSERT INTO accounts (name, kind) VALUES ($name, $kind) RETURNING id, name, kind, closed")
      .as(Account)
      .get({ name, kind })!;
  }

  account(name: string): Account {
    const a = this.db.query("SELECT id, name, kind, closed FROM accounts WHERE name = $name").as(Account).get({ name });
    if (!a) throw new LedgerError("no account " + name);
    return a;
  }

  balance(name: string): number {
    const row = this.db
      .query("SELECT coalesce(sum(p.cents), 0) AS cents FROM postings p JOIN accounts a ON a.id = p.account WHERE a.name = $name")
      .get({ name }) as { cents: number };
    return row.cents;
  }

  // transfer moves cents from one account to another as one transfer of two postings; an asset account never goes below zero
  // and a closed account takes nothing: a refused transfer leaves nothing behind (the transaction rolls back).
  transfer(day: string, memo: string, from: string, to: string, cents: number): number {
    return this.db.transaction((): number => {
      if (!Number.isInteger(cents) || cents <= 0) throw new LedgerError("an amount of whole cents above zero");
      const a = this.account(from), b = this.account(to);
      if (a.closed || b.closed) throw new LedgerError("a closed account: " + (a.closed ? a.name : b.name));
      const t = this.db.query("INSERT INTO transfers (day, memo) VALUES ($day, $memo) RETURNING id").get({ day, memo }) as { id: number };
      const post = this.db.prepare("INSERT INTO postings (transfer, account, cents) VALUES ($t, $a, $c)");
      post.run({ t: t.id, a: a.id, c: -cents });
      post.run({ t: t.id, a: b.id, c: cents });
      if (a.kind === "asset" && this.balance(from) < 0) throw new LedgerError(from + " would be overdrawn");
      return t.id;
    })();
  }

  // importBatch runs every line in a savepoint of the batch's transaction: a refused line is rolled back alone and named
  importBatch(lines: [string, string, string, string, number][]): { done: number; refused: string[] } {
    const refused: string[] = [];
    let done = 0;
    this.db.transaction(() => {
      for (const l of lines) {
        try {
          this.transfer(...l);
          done++;
        } catch (e) {
          if (!(e instanceof LedgerError)) throw e;
          refused.push(l[1] + ": " + e.message);
        }
      }
    }).immediate();
    return { done, refused };
  }

  closeAccount(name: string): void {
    this.db.query("UPDATE accounts SET closed = 1 WHERE name = $name").run({ name });
  }
}

export { SQLiteError };
