// bun:sqlite's files (doc/js/SPEC.md §17.2's JS10.8): a database file on a writable mount (/data, a fresh directory of
// the check's) created, written, closed and opened again, read-only by the option and through a read-only mount of the
// same directory (/ro: the open succeeds read-only and a write fails SQLITE_READONLY, as Bun's does on a read-only file;
// a database that does not exist there fails SQLITE_CANTOPEN), create: false, a relative path against the working
// directory, a path outside the mounts refused; serialize and deserialize; fileControl; close(false) and close(true).
import { Database, constants } from "bun:sqlite";

const fail = (label, f) => {
  try {
    f();
    console.log(label, "did not throw");
  } catch (e) {
    console.log(label, e.name, e.code, JSON.stringify(e.message));
  }
};

const db = new Database("/data/app.sqlite");
console.log("filename", db.filename);
db.run("CREATE TABLE entries (id INTEGER PRIMARY KEY, text TEXT)");
db.run("INSERT INTO entries (text) VALUES ('first'), ('second')");
console.log("fileControl PERSIST_WAL", db.fileControl(constants.SQLITE_FCNTL_PERSIST_WAL, 0));
const out = new Uint8Array(8);
console.log("fileControl DATA_VERSION", db.fileControl("main", constants.SQLITE_FCNTL_DATA_VERSION, out), out.some(b => b !== 0));
fail("fileControl short buffer", () => db.fileControl(constants.SQLITE_FCNTL_PERSIST_WAL, new Uint8Array(4)));
const image = db.serialize();
console.log("serialize", image instanceof Uint8Array, image.length % 4096 === 0);
db.close();

const again = new Database("/data/app.sqlite", { readonly: true });
console.log("reopened", JSON.stringify(again.query("SELECT text FROM entries ORDER BY id").values()));
fail("readonly option write", () => again.run("INSERT INTO entries (text) VALUES ('third')"));
again.close();

const viaRO = new Database("/ro/app.sqlite");
console.log("read-only mount read", viaRO.query("SELECT count(*) AS n FROM entries").get().n);
fail("read-only mount write", () => viaRO.run("DELETE FROM entries"));
viaRO.close();
fail("read-only mount create", () => new Database("/ro/new.sqlite"));
fail("create false", () => new Database("/data/missing.sqlite", { create: false }));
fail("outside the mounts", () => new Database("/etc/app.sqlite"));
fail("readonly and create", () => new Database("/data/app.sqlite", { readonly: true, create: true }));
fail("anonymous readonly", () => new Database(":memory:", { readonly: true }));

const rel = new Database("rel.sqlite");
rel.run("CREATE TABLE t (a)");
console.log("relative", rel.filename, new Database("/data/rel.sqlite").query("SELECT name FROM sqlite_master").get().name);

const copy = Database.deserialize(image);
console.log("deserialize", copy.filename, JSON.stringify(copy.query("SELECT text FROM entries ORDER BY id").values()));
copy.run("INSERT INTO entries (text) VALUES ('in memory')");
console.log("copy writable", copy.query("SELECT count(*) AS n FROM entries").get().n);
const frozen = Database.deserialize(image.buffer, true);
fail("deserialize readonly", () => frozen.run("DELETE FROM entries"));
fail("deserialize not bytes", () => Database.deserialize("nope"));

const live = new Database("/data/app.sqlite");
const kept = live.prepare("SELECT count(*) AS n FROM entries");
const owned = live.query("SELECT 1 AS one");
live.close(false);
console.log("close(false) keeps prepare()", kept.get().n);
fail("close(false) finalizes query()", () => owned.get());
fail("closed database", () => live.query("SELECT 1"));
live.close(true);
fail("close(true) finalizes prepare()", () => kept.get());
kept.finalize();
console.log("finalized again", kept.isFinalized, JSON.stringify(kept.toString()));
