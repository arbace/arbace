// The guestbook's store (doc/js/SPEC.md §17.2's JS11.3): one table in a SQLite file, through bun:sqlite (Bun's
// docs/runtime/sqlite.mdx: Database, query, run, strict bindings, RETURNING).
import { Database } from "bun:sqlite";

export interface Entry {
  id: number;
  name: string;
  message: string;
  at: string;
}

export const limits = { name: 40, message: 280 } as const;

export class Book {
  private readonly db: Database;

  constructor(file: string) {
    this.db = new Database(file, { create: true, strict: true });
    this.db.run(
      "CREATE TABLE IF NOT EXISTS entries (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT NOT NULL, message TEXT NOT NULL, at TEXT NOT NULL)",
    );
  }

  list(): Entry[] {
    return this.db.query("SELECT id, name, message, at FROM entries ORDER BY id").all() as Entry[];
  }

  add(name: string, message: string, at: string): Entry {
    return this.db
      .query("INSERT INTO entries (name, message, at) VALUES ($name, $message, $at) RETURNING id, name, message, at")
      .get({ name, message, at }) as Entry;
  }

  close(): void {
    this.db.close();
  }
}

// valid is an entry's fields checked and trimmed, or null.
export function valid(body: unknown): { name: string; message: string } | null {
  if (typeof body !== "object" || body === null) return null;
  const { name, message } = body as Record<string, unknown>;
  if (typeof name !== "string" || typeof message !== "string") return null;
  const n = name.trim(), m = message.trim();
  if (n.length < 1 || n.length > limits.name || m.length < 1 || m.length > limits.message) return null;
  return { name: n, message: m };
}
