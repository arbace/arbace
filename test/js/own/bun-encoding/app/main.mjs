// JS11.4's encoding families: the Encoding standard's legacy decoders (labels, fatal mode, streaming, restored bytes),
// node:string_decoder as Node buffers partial characters (called without new too), node:v8's one-byte question, and
// MessageChannel's transfer detaching an ArrayBuffer.
import { StringDecoder } from "node:string_decoder";
import { isStringOneByteRepresentation } from "node:v8";

const hex = (s) => Array.from(s, (c) => c.codePointAt(0).toString(16)).join(" ");
const dec = (label, bytes, opts) => {
  try {
    return hex(new TextDecoder(label, opts).decode(new Uint8Array(bytes)));
  } catch (e) {
    return e.name + " " + (e.code ?? "") + " " + e.message;
  }
};

// labels: whitespace and case, the encoding's name
for (const l of [" Shift_JIS\n", "SJIS", "csEUCKR", "latin1", "ascii", "GB2312", "x-mac-roman", "iso-ir-58", "replacement", "nope"]) {
  let n;
  try {
    n = new TextDecoder(l).encoding;
  } catch (e) {
    n = e.name;
  }
  console.log("label", JSON.stringify(l), n);
}

console.log("shift_jis", dec("shift_jis", [0x82, 0xa0, 0x5c, 0x7e, 0xb1, 0xf0, 0x40, 0x81]));
console.log("shift_jis ascii trail", dec("shift_jis", [0x81, 0x20]));
console.log("euc-jp", dec("euc-jp", [0xa4, 0xa2, 0x8e, 0xb1, 0x8f, 0xa2, 0xaf, 0x8f, 0x41]));
console.log("iso-2022-jp", dec("iso-2022-jp", [0x1b, 0x24, 0x42, 0x24, 0x22, 0x1b, 0x28, 0x4a, 0x5c, 0x1b, 0x28, 0x42, 0x41]));
console.log("iso-2022-jp escapes", dec("iso-2022-jp", [0x1b, 0x28, 0x42, 0x1b, 0x28, 0x42, 0x41, 0x1b, 0x41]));
console.log("euc-kr", dec("euc-kr", [0xb0, 0xa1, 0x81, 0x41, 0xff]));
console.log("gbk", dec("gbk", [0xc4, 0xe3, 0x80, 0x81, 0x30, 0x81, 0x30, 0x84, 0x31, 0xa4, 0x39, 0xe3, 0x32, 0x9a, 0x36]));
console.log("gb18030 cut", dec("gb18030", [0x81, 0x30, 0x81]));
console.log("big5", dec("big5", [0xa4, 0x40, 0x88, 0x62, 0x88, 0x64, 0x81, 0x41, 0xa1]));
console.log("windows-1251", dec("windows-1251", [0xc0, 0xff, 0x98, 0x41]));
console.log("iso-8859-3 hole", dec("iso-8859-3", [0xa5, 0x41]));
console.log("x-user-defined", dec("x-user-defined", [0x41, 0x80, 0xff]));
console.log("fatal", dec("euc-kr", [0xb0, 0x41, 0xb0, 0x20], { fatal: true }));
console.log("no BOM stripped", dec("windows-1252", [0xef, 0xbb, 0xbf, 0x41]));

// streaming: a lead byte held across chunks, flushed as U+FFFD at the end
const sj = new TextDecoder("shift_jis");
console.log("stream", hex(sj.decode(new Uint8Array([0x41, 0x82]), { stream: true })), "|",
  hex(sj.decode(new Uint8Array([0xa0, 0x82]), { stream: true })), "|", hex(sj.decode()));
// a fatal decoder is usable again after its error
const fe = new TextDecoder("big5", { fatal: true });
try {
  fe.decode(new Uint8Array([0xa4]));
} catch (e) {
  console.log("fatal flush", e.name, e.code);
}
console.log("after", hex(fe.decode(new Uint8Array([0xa4, 0x40]))));

// node:string_decoder
const sd = StringDecoder("utf8");
console.log("sd called", sd instanceof StringDecoder, sd.encoding);
const euro = Buffer.from("€");
console.log("sd utf8", JSON.stringify(sd.write(euro.subarray(0, 1))), sd.lastNeed, sd.lastTotal,
  JSON.stringify(sd.write(euro.subarray(1, 2))), sd.lastNeed, JSON.stringify(sd.write(euro.subarray(2))));
console.log("sd utf8 cut", JSON.stringify(sd.write(Buffer.from([0xe2, 0x82]))), JSON.stringify(sd.write(Buffer.from([0x41]))));
console.log("sd end", JSON.stringify(sd.write(Buffer.from([0xf0, 0x9f]))), JSON.stringify(sd.end()), sd.lastChar.subarray(0, 2).toString("hex"));
const u16 = new StringDecoder("utf16le");
const s16 = Buffer.from("a😀", "utf16le");
console.log("sd utf16le", JSON.stringify(u16.write(s16.subarray(0, 3))), JSON.stringify(u16.write(s16.subarray(3, 5))),
  hex(u16.write(s16.subarray(5))), JSON.stringify(u16.end(Buffer.from([0x62]))));
const b64 = new StringDecoder("base64");
console.log("sd base64", b64.write(Buffer.from("ab")), b64.write(Buffer.from("cd")), b64.end());
console.log("sd text", new StringDecoder("utf8").text(Buffer.from("hello"), 2), JSON.stringify(new StringDecoder().text(Buffer.from("x"), -1)));
class Sub extends StringDecoder {}
console.log("sd subclass", new Sub("hex").write(Buffer.from([1, 255])));
const legacy = {};
StringDecoder.call(legacy, "latin1");
console.log("sd receiver", legacy.encoding);
try {
  StringDecoder("nope");
} catch (e) {
  console.log("sd unknown", e.name, e.code, e.message);
}

// node:v8
console.log("one byte", isStringOneByteRepresentation("abc"), isStringOneByteRepresentation("abĀ"));

// MessageChannel: a transferred buffer is detached, a TextDecoder of it decodes nothing
const buf = new ArrayBuffer(2);
const { port1, port2 } = new MessageChannel();
port2.onmessage = (e) => {
  console.log("message", e.data.byteLength, new Uint8Array(e.data).length);
  port2.close();
};
port1.postMessage(buf, [buf]);
console.log("detached", buf.detached, buf.byteLength, JSON.stringify(new TextDecoder().decode(buf)));
