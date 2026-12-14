// node:sqlite (doc/js/SPEC.md §17.2's JS11.4, bun:sqlite's remaining rows): Node's synchronous SQLite API, DatabaseSync and
// StatementSync, over bun:sqlite's connection (the same SQLite 3.50.4 and the same glue), written from Node's documentation
// (doc/api/sqlite.md): rows with a null prototype, get() giving undefined for no row, the options readOnly, open, timeout,
// enableForeignKeyConstraints, readBigInts, returnArrays and allowBareNamedParameters, errors as Error objects with the
// code ERR_SQLITE_ERROR, errcode and errstr. Not provided: sessions, changesets, backup and extensions (their methods throw
// ERR_METHOD_NOT_IMPLEMENTED), and expandedSQL. Arbace's own.
import { Database, SQLiteError } from "bun:sqlite";
import { argType, nodeError } from "arbace:layer/internal/errors";

// SQLite's sqlite3_errstr for the primary result codes
const errstrs: Record<number, string> = {
  0: "not an error", 1: "SQL logic error", 2: "unknown error", 3: "access permission denied", 4: "query aborted",
  5: "database is locked", 6: "database table is locked", 7: "out of memory", 8: "attempt to write a readonly database",
  9: "interrupted", 10: "disk I/O error", 11: "database disk image is malformed", 12: "unknown operation",
  13: "database or disk is full", 14: "unable to open database file", 15: "locking protocol", 16: "unknown error",
  17: "database schema has changed", 18: "string or blob too big", 19: "constraint failed", 20: "datatype mismatch",
  21: "bad parameter or other API misuse", 22: "large file support is disabled", 23: "authorization denied",
  24: "not used", 25: "column index out of range", 26: "file is not a database", 27: "notification message",
  28: "warning message", 100: "no more rows available", 101: "no more rows available",
};

// sqliteError is what node:sqlite throws for SQLite's error: an Error, its message SQLite's, code ERR_SQLITE_ERROR.
function sqliteError(e: any): any {
  if (!(e instanceof SQLiteError)) return e;
  const out = new Error(e.message);
  Object.defineProperty(out, "code", { value: "ERR_SQLITE_ERROR", writable: true, enumerable: true, configurable: true });
  Object.defineProperty(out, "errcode", { value: e.errno, writable: true, enumerable: true, configurable: true });
  Object.defineProperty(out, "errstr", { value: errstrs[e.errno & 0xff] ?? "unknown error", writable: true, enumerable: true, configurable: true });
  return out;
}
function guard<T>(f: () => T): T {
  try {
    return f();
  } catch (e) {
    throw sqliteError(e);
  }
}
function notImplemented(what: string): never {
  throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The " + what + " method is not implemented");
}
function boolOption(options: any, name: string, dflt: boolean, where = "options"): boolean {
  const v = options[name];
  if (v === undefined) return dflt;
  if (typeof v !== "boolean") throw argType(where + "." + name, "of type boolean", v);
  return v;
}

const kToken = Symbol("node:sqlite");

export class StatementSync {
  #st: any;
  #db: DatabaseSync;
  #sql: string;
  #bigInts: boolean;
  #arrays: boolean;
  constructor(token: symbol, st: any, db: DatabaseSync, sql: string, bigInts: boolean, arrays: boolean) {
    if (token !== kToken) throw nodeError(TypeError, "ERR_ILLEGAL_CONSTRUCTOR", "Illegal constructor");
    this.#st = st;
    this.#db = db;
    this.#sql = sql;
    this.#bigInts = bigInts;
    this.#arrays = arrays;
    st.safeIntegers(bigInts);
  }
  #object(row: any): any {
    if (row === null || row === undefined) return undefined;
    return Object.assign(Object.create(null), row);
  }
  all(...args: any[]): any[] {
    this.#db.__check();
    if (this.#arrays) return guard(() => this.#st.values(...args));
    return guard(() => this.#st.all(...args)).map((r: any) => this.#object(r));
  }
  get(...args: any[]): any {
    this.#db.__check();
    if (this.#arrays) {
      const rows = guard(() => this.#st.values(...args));
      return rows.length > 0 ? rows[0] : undefined;
    }
    return this.#object(guard(() => this.#st.get(...args)));
  }
  *iterate(...args: any[]): Generator<any> {
    this.#db.__check();
    const it = guard(() => this.#st.iterate(...args));
    for (;;) {
      const n = guard(() => it.next());
      if (n.done) return;
      yield this.#arrays ? Object.values(n.value) : this.#object(n.value);
    }
  }
  run(...args: any[]): { changes: number | bigint; lastInsertRowid: number | bigint } {
    this.#db.__check();
    const r = guard(() => this.#st.run(...args));
    return { changes: r.changes, lastInsertRowid: r.lastInsertRowid };
  }
  columns(): any[] {
    this.#db.__check();
    const names = this.#st.columnNames, types = this.#st.declaredTypes;
    return names.map((name: string, i: number) => ({ column: null, database: null, name, table: null, type: types[i] ?? null }));
  }
  setReadBigInts(on: boolean): void {
    if (typeof on !== "boolean") throw argType("readBigInts", "of type boolean", on);
    this.#bigInts = on;
    this.#st.safeIntegers(on);
  }
  setReturnArrays(on: boolean): void {
    if (typeof on !== "boolean") throw argType("returnArrays", "of type boolean", on);
    this.#arrays = on;
  }
  setAllowBareNamedParameters(on: boolean): void {
    if (typeof on !== "boolean") throw argType("allowBareNamedParameters", "of type boolean", on);
  }
  setAllowUnknownNamedParameters(on: boolean): void {
    if (typeof on !== "boolean") throw argType("allowUnknownNamedParameters", "of type boolean", on);
  }
  get sourceSQL(): string {
    return this.#sql;
  }
  get expandedSQL(): string {
    return notImplemented("expandedSQL");
  }
}
Object.defineProperty(StatementSync.prototype, Symbol.toStringTag, { value: "StatementSync", configurable: true });

export class DatabaseSync {
  #db: any = null;
  #path: string;
  #options: any;
  constructor(path: any, options: any = {}) {
    if (path instanceof URL) {
      if (path.protocol !== "file:") throw nodeError(TypeError, "ERR_INVALID_URL_SCHEME", "The URL must be of scheme file");
      path = decodeURIComponent(path.pathname);
    } else if (typeof Buffer === "function" && Buffer.isBuffer(path)) {
      path = path.toString();
    }
    if (typeof path !== "string") {
      throw argType("path", "of type string or an instance of Buffer or URL", path);
    }
    if (path.includes("\0")) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'path' must be a string, Uint8Array, or URL without null bytes.");
    if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
    const o = {
      open: boolOption(options, "open", true),
      readOnly: boolOption(options, "readOnly", false),
      enableForeignKeyConstraints: boolOption(options, "enableForeignKeyConstraints", true),
      enableDoubleQuotedStringLiterals: boolOption(options, "enableDoubleQuotedStringLiterals", false),
      allowExtension: boolOption(options, "allowExtension", false),
      readBigInts: boolOption(options, "readBigInts", false),
      returnArrays: boolOption(options, "returnArrays", false),
      allowBareNamedParameters: boolOption(options, "allowBareNamedParameters", true),
      allowUnknownNamedParameters: boolOption(options, "allowUnknownNamedParameters", false),
      timeout: 0,
    };
    if (options.timeout !== undefined) {
      if (typeof options.timeout !== "number" || !Number.isInteger(options.timeout)) throw argType("options.timeout", "of type number", options.timeout);
      o.timeout = options.timeout;
    }
    this.#path = path;
    this.#options = o;
    if (o.open) this.open();
  }
  open(): void {
    if (this.#db !== null) throw nodeError(Error, "ERR_INVALID_STATE", "database is already open");
    const o = this.#options;
    const path = this.#path === "" ? ":memory:" : this.#path;
    const db = guard(() => (o.readOnly ? new Database(path, { readonly: true, strict: true }) : new Database(path, { create: true, strict: true })));
    this.#db = db;
    guard(() => {
      db.run("PRAGMA foreign_keys = " + (o.enableForeignKeyConstraints ? "ON" : "OFF"));
      if (o.timeout > 0) db.run("PRAGMA busy_timeout = " + o.timeout);
    });
  }
  __check(): void {
    if (this.#db === null) throw nodeError(Error, "ERR_INVALID_STATE", "database is not open");
  }
  close(): void {
    this.__check();
    const db = this.#db;
    this.#db = null;
    guard(() => db.close(true));
  }
  get isOpen(): boolean {
    return this.#db !== null;
  }
  get isTransaction(): boolean {
    this.__check();
    return this.#db.inTransaction;
  }
  location(_dbName?: string): string | null {
    this.__check();
    return this.#path === "" || this.#path === ":memory:" ? null : this.#path;
  }
  exec(sql: string): void {
    this.__check();
    if (typeof sql !== "string") throw argType("sql", "of type string", sql);
    guard(() => this.#db.exec(sql));
  }
  prepare(sql: string): StatementSync {
    this.__check();
    if (typeof sql !== "string") throw argType("sql", "of type string", sql);
    const st = guard(() => this.#db.prepare(sql));
    return new StatementSync(kToken, st, this, sql, this.#options.readBigInts, this.#options.returnArrays);
  }
  function(name: string, ...rest: any[]): void {
    this.__check();
    guard(() => this.#db.function(name, ...rest));
  }
  aggregate(name: string, options: any): void {
    this.__check();
    guard(() => this.#db.aggregate(name, options));
  }
  enableLoadExtension(_allow: boolean): void {
    if (!this.#options.allowExtension) throw nodeError(Error, "ERR_INVALID_STATE", "Cannot enable extension loading because it was disabled at database creation.");
    notImplemented("enableLoadExtension");
  }
  loadExtension(_path: string): void {
    notImplemented("loadExtension");
  }
  createSession(_options?: any): never {
    return notImplemented("createSession");
  }
  applyChangeset(_changeset: any, _options?: any): never {
    return notImplemented("applyChangeset");
  }
  [Symbol.dispose](): void {
    if (this.#db !== null) this.close();
  }
}
Object.defineProperty(DatabaseSync.prototype, Symbol.toStringTag, { value: "DatabaseSync", configurable: true });

export function backup(_sourceDb: DatabaseSync, _path: string, _options?: any): never {
  return notImplemented("backup");
}

export const constants = {
  SQLITE_CHANGESET_OMIT: 0,
  SQLITE_CHANGESET_REPLACE: 1,
  SQLITE_CHANGESET_ABORT: 2,
  SQLITE_CHANGESET_DATA: 1,
  SQLITE_CHANGESET_NOTFOUND: 2,
  SQLITE_CHANGESET_CONFLICT: 3,
  SQLITE_CHANGESET_CONSTRAINT: 4,
  SQLITE_CHANGESET_FOREIGN_KEY: 5,
};

export default { DatabaseSync, StatementSync, backup, constants };
