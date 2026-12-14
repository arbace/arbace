// JS11.4 slice C1's behaviours (node/fs, util, stream, crypto, toml and io leftovers), each against what Node's and Bun's
// documentation state: the standard descriptors written in sequence (a pipe has no offset), the lowest free descriptor, copyFile of
// a directory (ENOTSUP), symlink's ignored non-function callback, a closed FileHandle's "Bad file descriptor", the birth time kept
// by a rewrite, fs.watch's events, fs.Utf8Stream's drain, node:dns on the loopback, util.inspect's classes, iterators and symbol
// keys, util.types.isKeyObject, one chunk a read(), the base64 decoder over UTF-16 units, argon2's allocation limit, TOML's
// writer depth and the async frames of Bun.file's errors.
import fs from "node:fs";
import dns from "node:dns";
import util from "node:util";
import crypto from "node:crypto";
import { Readable } from "node:stream";

const out: string[] = [];
const say = (k: string, v: unknown) => out.push(k + ": " + v);
const code = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.code ?? e.message;
  }
};

// the standard descriptors: written in sequence (a pipe's offset is none)
say("writeSync(1) on a pipe", fs.writeSync(1, "std-1\n"));
say("writeFileSync(2)", fs.writeFileSync(2, "") === undefined);

// the lowest free descriptor, after close
const a = fs.openSync("/tmp/c1-a", "w");
const b = fs.openSync("/tmp/c1-b", "w");
fs.closeSync(a);
const c = fs.openSync("/tmp/c1-c", "w");
say("lowest free descriptor", c === a);
fs.closeSync(b);
fs.closeSync(c);

// copyFile of a directory
fs.mkdirSync("/tmp/c1-dir");
say("copyFile of a directory", code(() => fs.copyFileSync("/tmp/c1-dir", "/tmp/c1-dir-copy")));
say("copyFile of a directory to an empty path", code(() => fs.copyFileSync("/tmp/c1-dir", "")));

// symlink's fourth argument that is no function is an ignored handler
fs.writeFileSync("/tmp/c1-target", "x");
fs.symlink("/tmp/c1-target", "/tmp/c1-link", "file", "notafunc" as any);
say("symlink with a non-function callback", fs.readlinkSync("/tmp/c1-link"));
say("symlink with a bad type", code(() => (fs.symlink as any)("/tmp/c1-target", "/tmp/c1-link2", "bogus", () => {})));

// a closed FileHandle's operations
const fh = await fs.promises.open("/tmp/c1-target", "r");
await fh.close();
const closedErr: any = await fh.read(Buffer.alloc(1)).catch((e: any) => e);
say("closed FileHandle", closedErr.message + " " + closedErr.code + " " + closedErr.syscall);

// birth time
fs.writeFileSync("/tmp/c1-birth", "one");
const born = fs.statSync("/tmp/c1-birth").birthtimeMs;
await Bun.sleep(15);
fs.writeFileSync("/tmp/c1-birth", "two");
say("birthtime kept by a rewrite", fs.statSync("/tmp/c1-birth").birthtimeMs === born && fs.lstatSync("/tmp/c1-birth").birthtimeMs === born);

// the executable's path is a file
say("process.execPath is a file", fs.statSync(process.execPath).size > 0);

// fs.watch
fs.mkdirSync("/tmp/c1-watch");
const events: string[] = [];
const w = fs.watch("/tmp/c1-watch", (ev, name) => events.push(ev + ":" + name));
fs.writeFileSync("/tmp/c1-watch/new.txt", "x");
await Bun.sleep(60);
w.close();
say("fs.watch of a created file", events[0]);
say("fs.watch of a missing path", code(() => fs.watch("/tmp/c1-nothing")));

// fs.Utf8Stream
const u = new fs.Utf8Stream({ dest: "/tmp/c1-u8.log", sync: false });
await new Promise<void>(r => u.once("ready", () => r()));
u.write("line 1\n");
await new Promise<void>(r => u.once("drain", () => r()));
u.end();
await new Promise<void>(r => u.once("close", () => r()));
say("Utf8Stream", JSON.stringify(fs.readFileSync("/tmp/c1-u8.log", "utf8")));

// fs.glob's callback does not wait for process.nextTick
await new Promise<void>(r => {
  const real = process.nextTick;
  process.nextTick = (() => {}) as any;
  fs.glob("*.ts", { cwd: "/app" }, (e, list) => {
    process.nextTick = real;
    say("fs.glob with nextTick replaced", e === null && list.join());
    r();
  });
});

// node:dns on the loopback
await new Promise<void>(r => dns.lookup("localhost", (e, address, family) => (say("dns.lookup localhost", e === null && address + "/" + family), r())));
await new Promise<void>(r => dns.lookup("no-such-name.invalid", e => (say("dns.lookup of a name", e && (e as any).code + " " + e.message), r())));
await new Promise<void>(r => dns.reverse("127.0.0.1", (e, names) => (say("dns.reverse", names!.join()), r())));
say("dns.promises.lookup all", (await dns.promises.lookup("localhost", { all: true })).map(x => x.family).join());

// util.inspect
class Foo {}
say("inspect class", util.inspect(class {}) + " " + util.inspect(Foo));
const tagged = class X extends Map {};
Object.defineProperty(tagged, Symbol.toStringTag, { value: "Woohoo" });
say("inspect class with a tag", util.inspect(tagged));
say("inspect method named class", util.inspect({ class() {} }));
function BadCustomError(this: any, msg: string) {
  Error.call(this);
  Object.defineProperty(this, "message", { value: msg, enumerable: false });
  Object.defineProperty(this, "name", { value: "BadCustomError", enumerable: false });
}
Object.setPrototypeOf(BadCustomError.prototype, Error.prototype);
say("util.format of an Error that never called Error", util.format(new (BadCustomError as any)("foo")));
say("inspect Set entries", util.inspect(new Set([1, 2]).entries()));
say("inspect Map keys", util.inspect(new Map([[1, 2]]).keys()));
const boxed: any = new String("55");
boxed[Symbol("foo")] = "yeah";
say("inspect a boxed string with a symbol key", util.inspect(boxed));
say("isKeyObject", util.types.isKeyObject(crypto.generateKeySync("aes", { length: 128 })) + " " + util.types.isKeyObject({}));

// Readable.read() gives one buffered chunk
const r = new Readable({ read() {} });
r.push(new Uint8Array([4, 5, 6]));
r.unshift(new Uint8Array([1, 2, 3]));
say("read() gives a chunk", [...r.read()].join("") + " " + [...r.read()].join(""));

// the base64 decoder reads UTF-16 units as their low bytes
say("base64 of UTF-16 text", Buffer.from("utf16 \u{1F347}\u{1F348}", "base64").toString("hex"));

// argon2 over the synthetic allocation limit
const limitErr = (() => {
  try {
    crypto.argon2Sync("argon2id", { message: "pw", nonce: "saltsalt", parallelism: 1, tagLength: 32, memory: 8, passes: 1, ...({ memory: 1 << 30 }) });
    return "no error";
  } catch (e: any) {
    return e.message;
  }
})();
say("argon2 of 1 TiB", limitErr);

// TOML's writer depth
const deep = (n: number) => {
  let t = {};
  for (let i = 0; i < n; i++) t = { a: t };
  return t;
};
say("TOML depth 500", (Bun.TOML.stringify(deep(500)) as string).length > 0);
say("TOML depth 100000", code(() => Bun.TOML.stringify(deep(100000))) === "no error" ? "no error" : "RangeError");

// Bun.file's errors hold the async frames
async function level2() {
  await Bun.file("/nonexistent-path/does-not-exist.txt").text();
}
async function level1() {
  await level2();
}
const asyncErr: any = await level1().catch(e => e);
say("Bun.file error's async frames", asyncErr.code + " " + asyncErr.stack.includes("at async level2") + " " + asyncErr.stack.includes("at async level1"));

// WebCrypto: crypto.subtle is read-only with an ignored assignment; a JsonWebKey whose key_ops holds a value beyond KeyUsage is
// a TypeError of the dictionary's conversion
(globalThis.crypto as any).subtle = 123;
say("crypto.subtle assignment ignored", globalThis.crypto.subtle instanceof SubtleCrypto);
const jwkErr: any = await globalThis.crypto.subtle
  .importKey("jwk", { kty: "oct", k: "AAAAAAAAAAAAAAAAAAAAAA", key_ops: ["bogus"] }, "AES-GCM", true, ["encrypt"])
  .catch((e: any) => e);
say("JWK key_ops beyond KeyUsage", jwkErr.constructor.name + ": " + jwkErr.message);

console.log(out.join("\n"));
