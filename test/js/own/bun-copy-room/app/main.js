// The layer's own copies past the run's room (queue 687-2): Buffer's toString and TextDecoder's decode of a buffer whose text
// does not fit under the run's memory cap (the samples run under ulimit -v 4 GiB) are Bun's RangeError "Out of memory", a
// catchable error instead of Go's fatal out-of-memory (Bun, whose text of 7e8 bytes is one Latin-1 copy, makes it); copies past
// 2^28 bytes that fit are made as before, first, since what a run has mapped stays mapped. The buffers are zeroed and never
// written, so their pages stay untouched.
const fits = 2 ** 28 + 1;
const big = 700_000_000;
const tried = (what, f) => {
  try {
    console.log(what, f());
  } catch (e) {
    console.log(what, "threw", e.name, e.message);
  }
};
tried("Buffer toString, 2^28+1 bytes:", () => Buffer.alloc(fits).toString().length);
tried("TextDecoder decode, 2^28+1 bytes:", () => new TextDecoder().decode(new Uint8Array(fits)).length);
tried("Buffer.byteLength of 2^26 characters:", () => Buffer.byteLength("\u00e9".repeat(2 ** 26)));
// one buffer of 7e8 bytes (it fits), whose text does not
const b = Buffer.alloc(big);
console.log("buffer:", b.length);
tried("Buffer toString, 7e8 bytes:", () => b.toString().length);
tried("TextDecoder decode, 7e8 bytes:", () => new TextDecoder().decode(b).length);
console.log("after");
