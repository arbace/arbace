// node:string_decoder (doc/js/SPEC.md §17.2's JS10.4): characters split across writes kept until complete.
import { StringDecoder } from "node:string_decoder";
const e = Buffer.from("€𝄞é");
const d = new StringDecoder("utf8");
const parts = [];
for (let i = 0; i < e.length; i++) parts.push(JSON.stringify(d.write(e.subarray(i, i + 1))));
console.log(parts.join(" "), JSON.stringify(d.end()));
const t = new StringDecoder("utf8");
console.log(JSON.stringify(t.write(Buffer.from([0xe2, 0x82]))), JSON.stringify(t.end()), JSON.stringify(t.end(Buffer.from("ok"))));
const h = new StringDecoder("base64");
console.log(h.write(Buffer.from("ab")), h.write(Buffer.from("cd")), h.end(Buffer.from("e")));
const u = new StringDecoder("utf16le");
console.log(JSON.stringify(u.write(Buffer.from([0x61]))), JSON.stringify(u.write(Buffer.from([0x00, 0x3d, 0xd8]))), JSON.stringify(u.write(Buffer.from([0x00, 0xde]))));
const x = new StringDecoder("hex"); console.log(x.write(Buffer.from([1, 255])), new StringDecoder().encoding, new StringDecoder("latin1").write(Buffer.from([0xe9])));
try { new StringDecoder("nope") } catch (e) { console.log(e.code, e.message) }
