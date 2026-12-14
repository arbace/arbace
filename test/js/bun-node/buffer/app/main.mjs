// node:buffer (doc/js/SPEC.md §17.2's JS10.4): the encodings, alloc, from, concat, reads and writes, toString.
import { Buffer, constants, isUtf8, isAscii, transcode } from "node:buffer";
const p = (...xs) => console.log(xs.map((x) => (typeof x === "string" ? x : x instanceof Uint8Array ? "<" + Buffer.from(x).toString("hex") + ">" : JSON.stringify(x, (k, v) => (typeof v === "bigint" ? v + "n" : v)))).join(" | "));
const b = Buffer.from("héllo €𝄞", "utf8");
p(b.length, b.toString("hex"), b.toString("base64"), b.toString("base64url"), b.toString("utf8"));
p(b.toString("latin1").length, Buffer.from("héllo", "latin1"), Buffer.from("héllo", "ascii"), Buffer.from("h€", "utf16le"), Buffer.from("h€", "ucs2").toString("utf16le"));
p(Buffer.from("aGk", "base64").toString("utf8"), Buffer.from("_-8", "base64url"), Buffer.from("zz00ff", "hex"), Buffer.from("ff00zz", "hex"), Buffer.from("abc", "binary"));
p(Buffer.byteLength("€𝄞", "utf8"), Buffer.byteLength("aGk=", "base64"), Buffer.byteLength("abcd", "hex"), Buffer.isEncoding("UTF-8"), Buffer.isEncoding("utf-32"));
const c = Buffer.alloc(10, "ab");
p(c.toString("utf8"), c.readUInt16BE(0), c.readUInt32LE(2), c.writeInt32BE(-2, 4), c, c.readInt32BE(4), Buffer.isBuffer(c), c instanceof Uint8Array);
const d = Buffer.alloc(16);
d.writeDoubleLE(1.5, 0); d.writeFloatBE(-2.25, 8); d.writeBigInt64LE(-3n, 8);
p(d.readDoubleLE(0), d.readBigInt64LE(8), d.readBigUInt64BE(8), d.writeUIntBE(0x123456, 0, 3), d.readUIntBE(0, 3), d.readIntLE(0, 6));
p(Buffer.concat([Buffer.from("a"), Buffer.from("bc")]).toString("utf8"), Buffer.concat([Buffer.from("abc")], 2), Buffer.compare(Buffer.from("a"), Buffer.from("b")), Buffer.from("b").compare(Buffer.from("a")));
const s = c.subarray(2, 4); s[0] = 0; p(c[2], s.constructor.name, c.slice(0, 2) instanceof Buffer, globalThis.Buffer === Buffer);
p(Buffer.from([1, 2, 3]).toJSON(), b.indexOf("llo", 0, "utf8"), b.lastIndexOf(0x6c), b.includes("x"), Buffer.from("abc").equals(Buffer.from("abc")));
p(Buffer.from([0xe2, 0x82]).toString("utf8"), Buffer.from([0xff, 0x41]).toString("utf8"), Buffer.from("ab").fill("xyz"), Buffer.alloc(4).fill(0x101), Buffer.from("abcd").swap16());
const w = Buffer.alloc(5); p(w.write("€€", "utf8"), w, w.write("zz", 3, "latin1"), w);
p(isUtf8(Buffer.from([0xc3, 0xa9])), isUtf8(Buffer.from([0xc3])), isAscii(Buffer.from("abc")), transcode(Buffer.from("é"), "utf8", "latin1"), constants.MAX_LENGTH > 0);
for (const f of [() => c.readUInt8(10), () => c.writeUInt8(256, 0), () => Buffer.from("x", "nope"), () => Buffer.alloc(-1), () => Buffer.from({})]) {
  try { f() } catch (e) { p(e.name, e.code, e.message) }
}
