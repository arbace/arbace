// rt's own conversions past the run's room (queue 699): a string read as UTF-8 by a native API (X509Certificate's input) is
// converted when it fits, past 2^28 bytes too; a Latin-1 string of 2^30 units that is not all ASCII does not convert, as in
// Bun (JavaScriptCore's tryGetUTF8 refuses it: two bytes counted a unit past 2^31 - 1), and a 16-bit string's case mapping
// past the run's memory cap (the samples run under ulimit -v 4 GiB) is not made: each is Bun's RangeError "Out of memory",
// a catchable error instead of Go's fatal out-of-memory, and the run goes on.
import crypto from "node:crypto";

const tried = (what, f) => {
  try {
    console.log(what, f());
  } catch (e) {
    console.log(what, "threw", e.name, e.message);
  }
};
let text = "\u00e9".repeat(2 ** 27 + 1);
tried("X509Certificate of 2^27+1 Latin-1 units:", () => new crypto.X509Certificate(text));
text = "\u00e9".repeat(2 ** 30);
tried("X509Certificate of 2^30 Latin-1 units:", () => new crypto.X509Certificate(text));
text = undefined;
tried("toLowerCase of 2^28 16-bit units:", () => "\u0100".repeat(2 ** 28).toLowerCase().length);
console.log("after");
