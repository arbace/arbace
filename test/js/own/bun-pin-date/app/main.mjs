// JS11.4 (the engine slice): Date.parse's space-separated date-time form on the Bun host, and the buffers Bun pins while an
// asynchronous fs operation holds them (rt's ArrayBuffer.Pin): a transfer copies a pinned buffer and leaves it attached.
import fs from "node:fs";
import path from "node:path";
const log = (...a) => console.log(...a);

// 1. Date.parse: `YYYY-MM-DD HH:mm[:ss[.sss]]` local time (the zone is UTC here), with an offset as given; the ISO forms
// unchanged; a space after a partial date still NaN.
log("space", Date.parse("2045-04-30 19:32:12.333"), new Date(2045, 3, 30, 19, 32, 12, 333).getTime());
log("space-z", Date.parse("2000-01-01 00:00Z"), Date.parse("2000-01-01 10:00+01:30"));
log("iso", Date.parse("2045-04-30T19:32:12.333"), Date.parse("2000-01-01T00:00Z"));
log("partial", Date.parse("2000-01 10:00"), Date.parse("2000 10:00"), Date.parse("2000-01-01  10:00"));

// 2. An async write's, writev's and read's buffer stays attached until the callback; then it detaches.
const file = path.join("/tmp", "pin.bin");
const fd = fs.openSync(file, "w+");
const wbuf = new Uint8Array(new ArrayBuffer(4)).fill(0x41);
const wrote = new Promise((res, rej) => fs.write(fd, wbuf, 0, 4, 0, (e, n) => (e ? rej(e) : res(n))));
const copy = wbuf.buffer.transfer();
log("write in flight", wbuf.buffer.detached, copy.byteLength, new Uint8Array(copy)[0]);
log("write done", await wrote, (wbuf.buffer.transfer(), wbuf.buffer.detached));

const vbuf = new Uint8Array(new ArrayBuffer(2)).fill(0x42);
const wrotev = new Promise((res, rej) => fs.writev(fd, [vbuf], 4, (e, n) => (e ? rej(e) : res(n))));
vbuf.buffer.transfer();
log("writev in flight", vbuf.buffer.detached);
log("writev done", await wrotev, (vbuf.buffer.transfer(), vbuf.buffer.detached));

const rbuf = new Uint8Array(new ArrayBuffer(6));
const read = new Promise((res, rej) => fs.read(fd, rbuf, 0, 6, 0, (e, n) => (e ? rej(e) : res(n))));
rbuf.buffer.transfer();
log("read in flight", rbuf.buffer.detached);
log("read done", await read, Buffer.from(rbuf).toString("latin1"));

const fbuf = new Uint8Array(new ArrayBuffer(3)).fill(0x43);
const pending = fs.promises.writeFile(path.join("/tmp", "pin2.bin"), fbuf);
fbuf.buffer.transfer();
log("writeFile in flight", fbuf.buffer.detached);
await pending;
log("writeFile done", (fbuf.buffer.transfer(), fbuf.buffer.detached), fs.readFileSync(path.join("/tmp", "pin2.bin"), "latin1"));

// 3. A buffer nothing holds detaches at once; a read whose length's coercion detached its buffer is refused; writevSync reads
// every element before it writes, a detached one writing nothing.
const free = new ArrayBuffer(8);
free.transfer();
log("unpinned", free.detached);
const ab = new ArrayBuffer(8);
try {
  fs.readSync(fd, new Uint8Array(ab), 0, { valueOf() { ab.transfer(); return 8; } }, 0);
  log("readSync", "read");
} catch (e) {
  log("readSync", e.code, ab.detached);
}
const first = new Uint8Array(new ArrayBuffer(4)).fill(0x44);
const list = [first];
Object.defineProperty(list, 1, { enumerable: true, configurable: true, get() { first.buffer.transfer(); return new Uint8Array(2).fill(0x45); } });
log("writevSync", fs.writevSync(fd, list, 0), first.buffer.detached);
fs.closeSync(fd);
log("file", fs.readFileSync(file, "latin1"));

// 4. A typed array's species that is not a constructor: JavaScriptCore's wording on the Bun host (the engine's Messages
// table, MsgTypedArraySpeciesNotConstructor); an Array's species keeps the engine's.
const ta = new Int32Array(1);
ta.constructor = { [Symbol.species]: () => 0 };
try { ta.map((x) => x); } catch (e) { log("typed array species", e.name, e.message); }
const arr = [1];
arr.constructor = { [Symbol.species]: () => 0 };
try { arr.map((x) => x); } catch (e) { log("array species", e.name, e.message); }
