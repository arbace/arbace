// Arbace's own case of the WHATWG classes (doc/js/SPEC.md §17.2's JS10.6): each check prints "ok NAME" when the value is the
// standard's, else "FAIL NAME: got ... want ..."; want.out is every line ok.
const eq = (name, got, want) => {
  const g = JSON.stringify(got), w = JSON.stringify(want);
  console.log(g === w ? "ok " + name : "FAIL " + name + ": got " + g + " want " + w);
};
const throws = (name, f, want) => {
  try { f(); console.log("FAIL " + name + ": no exception"); } catch (e) { eq(name, e.name, want); }
};
const rejects = async (name, p, want) => {
  try { await p; console.log("FAIL " + name + ": no rejection"); } catch (e) { eq(name, e.name, want); }
};

// Encoding: TextEncoder, TextDecoder (labels, BOM, fatal, streaming), HTML's atob and btoa
const enc = new TextEncoder();
eq("encode", [...enc.encode("aé€😀")], [97, 195, 169, 226, 130, 172, 240, 159, 152, 128]);
eq("encode lone surrogate", [...enc.encode("\ud800")], [239, 191, 189]);
eq("encoding", [enc.encoding, new TextDecoder().encoding, new TextDecoder("latin1").encoding, new TextDecoder(" UTF8 ").encoding, new TextDecoder("utf-16").encoding], ["utf-8", "utf-8", "windows-1252", "utf-8", "utf-16le"]);
const into = new Uint8Array(4);
eq("encodeInto", enc.encodeInto("a😀b", into), { read: 1, written: 1 });
eq("encodeInto whole", enc.encodeInto("ab", new Uint8Array(8)), { read: 2, written: 2 });
const dec = new TextDecoder();
eq("decode BOM", dec.decode(new Uint8Array([0xef, 0xbb, 0xbf, 0x68, 0x69])), "hi");
eq("ignoreBOM", new TextDecoder("utf-8", { ignoreBOM: true }).decode(new Uint8Array([0xef, 0xbb, 0xbf, 0x68])), "﻿h");
eq("replacement", dec.decode(new Uint8Array([0x61, 0xff, 0xe2, 0x82, 0x62])), "a��b");
throws("fatal", () => new TextDecoder("utf-8", { fatal: true }).decode(new Uint8Array([0xc3])), "TypeError");
const s = new TextDecoder();
const bytes = enc.encode("€😀");
eq("stream", s.decode(bytes.subarray(0, 2), { stream: true }) + s.decode(bytes.subarray(2, 5), { stream: true }) + s.decode(bytes.subarray(5)), "€😀");
eq("utf-16le", new TextDecoder("utf-16le").decode(new Uint8Array([0x3d, 0xd8, 0x00, 0xde, 0x41, 0x00])), "😀A");
eq("utf-16be", new TextDecoder("utf-16be").decode(new Uint8Array([0x00, 0x41])), "A");
eq("windows-1252", new TextDecoder("ascii").decode(new Uint8Array([0x80, 0x9f, 0xff])), "€Ÿÿ");
throws("unknown label", () => new TextDecoder("klingon"), "RangeError");
eq("decode views", dec.decode(new DataView(new Uint8Array([104, 105]).buffer)), "hi");
eq("btoa", [btoa(""), btoa("f"), btoa("fo"), btoa("foo"), btoa("\xff\xfe")], ["", "Zg==", "Zm8=", "Zm9v", "//4="]);
eq("atob", [atob("Zm9v"), atob("Zg"), atob(" Z m 9 v\n"), atob("//4=").charCodeAt(0)], ["foo", "f", "foo", 255]);
throws("atob invalid", () => atob("Zm9v="), "InvalidCharacterError");
throws("atob length", () => atob("a"), "InvalidCharacterError");
throws("btoa latin1", () => btoa("€"), "InvalidCharacterError");
(async () => {
  const out = [];
  const r = new ReadableStream({ start(c) { c.enqueue("a\ud83d"); c.enqueue("\ude00b"); c.close(); } }).pipeThrough(new TextEncoderStream());
  for await (const ch of r) out.push(...ch);
  eq("TextEncoderStream surrogate across chunks", out, [97, 240, 159, 152, 128, 98]);
  let text = "";
  const d = new ReadableStream({ start(c) { c.enqueue(new Uint8Array([0xe2, 0x82])); c.enqueue(new Uint8Array([0xac, 0xe2])); c.close(); } }).pipeThrough(new TextDecoderStream());
  for await (const ch of d) text += ch;
  eq("TextDecoderStream", text, "€�");
  await rejects("TextDecoderStream fatal", (async () => {
    for await (const _ of new ReadableStream({ start(c) { c.enqueue(new Uint8Array([0xff])); c.close(); } }).pipeThrough(new TextDecoderStream("utf-8", { fatal: true })));
  })(), "TypeError");
})();
