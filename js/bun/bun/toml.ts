// Bun.TOML.parse and Bun.TOML.stringify (doc/js/SPEC.md §17.2's JS10.12): TOML 1.1.0 (toml.io's specification) read into
// plain objects, the date/times as Temporal values (an offset date-time a Temporal.Instant, a local date-time, date and time
// a PlainDateTime, PlainDate and PlainTime), integers within ±(2^53 - 1), and every error a SyntaxError "TOML Parse error:
// ..." in the words Bun's documentation and tests state (a character named as 'c' when printable ASCII, else by its first
// UTF-8 byte, "(0xNN)"); stringify writes a table's keyvals, then its tables, then its arrays of tables, a super-table with
// no keyvals of its own implied. Arbace's own, from the specification and the documentation (docs/runtime/toml.mdx).

const MAX_DEPTH = 10000;
// the deepest table the writer walks: past it a RangeError, as the engine's stack check gives (JSC's frames of its own)
const MAX_WRITE_DEPTH = 4000;

// Temporal for a parsed date/time: BUN_JSC_useTemporal=0 in the process's environment turns Temporal off, as JavaScriptCore's
// option does, and a date/time value is then an error (the same TypeError as an import's)
function parseTemporal(): any {
  const off = (globalThis as any).process?.env?.BUN_JSC_useTemporal;
  if (off === "0" || off === "false") throw new TypeError("Date/time values require Temporal, which is disabled in this process");
  return (globalThis as any).Temporal;
}

function fail(message: string): never {
  throw new SyntaxError("TOML Parse error: " + message);
}

function hex2(n: number): string {
  return "(0x" + n.toString(16).toUpperCase().padStart(2, "0") + ")";
}

// a character as the messages name it
function nameAt(s: string, i: number): string {
  if (i >= s.length) return "end of file";
  const c = s.codePointAt(i)!;
  if (c >= 0x21 && c <= 0x7e) return "'" + String.fromCharCode(c) + "'";
  if (c < 0x80) return hex2(c);
  if (c < 0x800) return hex2(0xc0 | (c >> 6));
  if (c < 0x10000) return hex2(0xe0 | (c >> 12));
  return hex2(0xf0 | (c >> 18));
}

const isDigit = (c: number) => c >= 0x30 && c <= 0x39;
const isBare = (c: number) => (c >= 0x41 && c <= 0x5a) || (c >= 0x61 && c <= 0x7a) || isDigit(c) || c === 0x5f || c === 0x2d;
const isHex = (c: number) => isDigit(c) || (c >= 0x41 && c <= 0x46) || (c >= 0x61 && c <= 0x66);
const isAlnum = (c: number) => (c >= 0x41 && c <= 0x5a) || (c >= 0x61 && c <= 0x7a) || isDigit(c);

// the tables' kinds: implicit (a header's super-table), header (defined by a header or an array of tables' element), dotted
// (made by a dotted key), inline (an inline table: closed)
type Kind = "implicit" | "header" | "dotted" | "inline";
const MAX_SAFE = 2n ** 53n - 1n;
const I64_MAX = 2n ** 63n - 1n;
const I64_MIN = -(2n ** 63n);

function setOwn(o: any, k: string, v: any): void {
  Object.defineProperty(o, k, { value: v, writable: true, enumerable: true, configurable: true });
}
const hasOwn = (o: any, k: string) => Object.prototype.hasOwnProperty.call(o, k);

class Parser {
  s: string;
  i = 0;
  kinds = new WeakMap<object, Kind>();
  aots = new WeakSet<object>();
  root: any = {};
  depth = 0;

  constructor(s: string) {
    this.s = s;
  }

  c(k = 0): number {
    const j = this.i + k;
    return j < this.s.length ? this.s.charCodeAt(j) : -1;
  }

  table(kind: Kind): any {
    const t = {};
    this.kinds.set(t, kind);
    return t;
  }

  isTable(v: any): boolean {
    return v !== null && typeof v === "object" && this.kinds.has(v);
  }

  ws(): void {
    for (;;) {
      const c = this.c();
      if (c === 0x20 || c === 0x09) this.i++;
      else return;
    }
  }

  comment(): void {
    // at '#': to the end of the line
    this.i++;
    for (;;) {
      const c = this.c();
      if (c === -1 || c === 0x0a) return;
      if (c === 0x0d) {
        if (this.c(1) === 0x0a) return;
        fail("Bare carriage return is not allowed; use \\r\\n or \\n");
      }
      if ((c < 0x20 && c !== 0x09) || c === 0x7f) fail("Control character is not allowed in a comment: " + hex2(c));
      this.i++;
    }
  }

  // a newline at i: its length, else 0
  newline(): number {
    const c = this.c();
    if (c === 0x0a) return 1;
    if (c === 0x0d && this.c(1) === 0x0a) return 2;
    return 0;
  }

  // whitespace, comments and newlines (arrays, TOML 1.1's inline tables)
  wsAll(): void {
    for (;;) {
      this.ws();
      const c = this.c();
      if (c === 0x23) { this.comment(); continue; }
      const n = this.newline();
      if (n) { this.i += n; continue; }
      if (c === 0x0d) fail("Bare carriage return is not allowed; use \\r\\n or \\n");
      return;
    }
  }

  // the end of a line: whitespace, a comment, then a newline or the end
  eol(what: string): void {
    this.ws();
    if (this.c() === 0x23) this.comment();
    if (this.c() === -1) return;
    const n = this.newline();
    if (n) { this.i += n; return; }
    if (this.c() === 0x0d) fail("Bare carriage return is not allowed; use \\r\\n or \\n");
    fail("Expected a newline or end of file after " + what);
  }

  parse(): any {
    let current = this.root;
    for (;;) {
      this.wsAll();
      const c = this.c();
      if (c === -1) return this.root;
      if (c === 0x5b) {
        current = this.header();
        this.eol("a table header");
      } else {
        this.keyval(current, false);
        this.eol("a key/value pair");
      }
    }
  }

  // a key: its segments
  key(): string[] {
    const out: string[] = [];
    for (;;) {
      this.ws();
      const c = this.c();
      let k: string;
      if (c === 0x22) k = this.basic(true);
      else if (c === 0x27) k = this.literal(true);
      else if (c !== -1 && isBare(c)) {
        const j = this.i;
        while (this.c() !== -1 && isBare(this.c())) this.i++;
        k = this.s.slice(j, this.i);
      } else fail("Expected a key but found " + nameAt(this.s, this.i));
      out.push(k);
      if (out.length > MAX_DEPTH) throw new RangeError("Maximum call stack size exceeded");
      this.ws();
      if (this.c() !== 0x2e) return out;
      this.i++;
    }
  }

  header(): any {
    this.i++;
    const aot = this.c() === 0x5b;
    if (aot) this.i++;
    const path = this.key();
    if (aot) {
      if (this.c() !== 0x5d || this.c(1) !== 0x5d) fail("Expected ']]' to close an array-of-tables header but found " + nameAt(this.s, this.c() === 0x5d ? this.i + 1 : this.i));
      this.i += 2;
    } else {
      if (this.c() !== 0x5d) fail("Expected ']' to close a table header but found " + nameAt(this.s, this.i));
      this.i++;
    }
    let t = this.root;
    for (let n = 0; n < path.length - 1; n++) {
      const k = path[n];
      if (!hasOwn(t, k)) {
        const u = this.table("implicit");
        setOwn(t, k, u);
        t = u;
        continue;
      }
      const v = t[k];
      if (Array.isArray(v)) {
        if (!this.aots.has(v)) fail("Cannot extend array '" + k + "'");
        t = v[v.length - 1];
      } else if (this.isTable(v)) {
        if (this.kinds.get(v) === "inline") fail("Cannot extend inline table '" + k + "'");
        t = v;
      } else fail("Cannot redefine key '" + k + "' as a table");
    }
    const k = path[path.length - 1];
    if (aot) {
      if (!hasOwn(t, k)) {
        const a: any[] = [];
        this.aots.add(a);
        setOwn(t, k, a);
      }
      const a = t[k];
      if (Array.isArray(a)) {
        if (!this.aots.has(a)) fail("Cannot extend array '" + k + "'");
        const e = this.table("header");
        a.push(e);
        return e;
      }
      if (this.isTable(a)) fail("Cannot redefine table '" + k + "' as an array of tables");
      fail("Cannot redefine key '" + k + "' as an array of tables");
    }
    if (!hasOwn(t, k)) {
      const u = this.table("header");
      setOwn(t, k, u);
      return u;
    }
    const v = t[k];
    if (Array.isArray(v)) {
      if (this.aots.has(v)) fail("Cannot redefine array of tables '" + k + "' as a table");
      fail("Cannot redefine key '" + k + "' as a table");
    }
    if (!this.isTable(v)) fail("Cannot redefine key '" + k + "' as a table");
    const kind = this.kinds.get(v);
    if (kind === "implicit") {
      this.kinds.set(v, "header");
      return v;
    }
    if (kind === "inline") fail("Cannot redefine inline table '" + k + "'");
    fail("Cannot redefine table '" + k + "'");
  }

  // a keyval into t (inline: within an inline table, where the value must follow '=' on the same line)
  keyval(t: any, inline: boolean): void {
    const path = this.key();
    if (this.c() !== 0x3d) fail("Expected '=' after a key but found " + nameAt(this.s, this.i));
    this.i++;
    this.ws();
    let cur = t;
    for (let n = 0; n < path.length - 1; n++) {
      const k = path[n];
      if (!hasOwn(cur, k)) {
        const u = this.table("dotted");
        setOwn(cur, k, u);
        cur = u;
        continue;
      }
      const v = cur[k];
      if (!this.isTable(v)) fail("Cannot redefine key '" + k + "'");
      if (this.kinds.get(v) !== "dotted") fail("Cannot extend table '" + k + "' with a dotted key");
      cur = v;
    }
    const k = path[path.length - 1];
    if (hasOwn(cur, k)) fail("Cannot redefine key '" + k + "'");
    const value = this.value();
    setOwn(cur, k, value);
    void inline;
  }

  // after a value: the characters that may follow it
  after(): void {
    const c = this.c();
    if (c === -1 || c === 0x20 || c === 0x09 || c === 0x0a || c === 0x0d || c === 0x23 || c === 0x2c || c === 0x5d || c === 0x7d) return;
    fail("Unexpected character after a value: " + nameAt(this.s, this.i));
  }

  value(): any {
    const c = this.c();
    const v = this.value0();
    // a scalar's next character (a string, array or inline table is followed by what the line allows)
    if (c !== 0x22 && c !== 0x27 && c !== 0x5b && c !== 0x7b) this.after();
    return v;
  }

  value0(): any {
    const c = this.c();
    if (c === 0x22) {
      if (this.c(1) === 0x22 && this.c(2) === 0x22) return this.mlBasic();
      return this.basic(false);
    }
    if (c === 0x27) {
      if (this.c(1) === 0x27 && this.c(2) === 0x27) return this.mlLiteral();
      return this.literal(false);
    }
    if (c === 0x5b) return this.array();
    if (c === 0x7b) return this.inlineTable();
    if (c === 0x2b || c === 0x2d) {
      const sign = c;
      this.i++;
      const d = this.c();
      if (this.word("inf")) return sign === 0x2d ? -Infinity : Infinity;
      if (this.word("nan")) return NaN;
      if (d === -1 || !isDigit(d)) fail("Expected a number but found " + nameAt(this.s, this.i));
      return this.number(sign === 0x2d ? -1 : 1);
    }
    if (c !== -1 && isDigit(c)) {
      if (isDigit(this.c(1)) && isDigit(this.c(2)) && isDigit(this.c(3)) && this.c(4) === 0x2d) return this.date();
      if (isDigit(this.c(1)) && this.c(2) === 0x3a) return this.time();
      return this.number(0);
    }
    if (c !== -1 && ((c >= 0x41 && c <= 0x5a) || (c >= 0x61 && c <= 0x7a))) {
      const j = this.i;
      while (this.c() !== -1 && isBare(this.c())) this.i++;
      const w = this.s.slice(j, this.i);
      if (w === "true") return true;
      if (w === "false") return false;
      if (w === "inf") return Infinity;
      if (w === "nan") return NaN;
      fail('Strings must be quoted: "' + w + '"');
    }
    if (c === 0x0a || (c === 0x0d && this.c(1) === 0x0a)) fail("Missing value after '='; values must be on the same line");
    fail("Expected a value but found " + nameAt(this.s, this.i));
  }

  // inf or nan after a sign
  word(w: string): boolean {
    if (this.s.startsWith(w, this.i)) {
      this.i += w.length;
      return true;
    }
    return false;
  }

  // digits with underscores between them, from a digit at i
  digits(ok: (c: number) => boolean): string {
    const j = this.i;
    this.i++;
    for (;;) {
      const c = this.c();
      if (c === 0x5f) {
        const d = this.c(1);
        if (d === -1 || !ok(d)) fail("Underscores in numbers must be surrounded by digits");
        this.i += 2;
        continue;
      }
      if (c !== -1 && ok(c)) { this.i++; continue; }
      return this.s.slice(j, this.i).replace(/_/g, "");
    }
  }

  number(sign: number): any {
    const c = this.c();
    if (c === 0x30) {
      const d = this.c(1);
      if (d === 0x78 || d === 0x6f || d === 0x62) {
        if (sign !== 0) fail("A sign is not allowed on hexadecimal, octal, or binary integers");
        this.i += 2;
        const ok = d === 0x78 ? isHex : d === 0x6f ? (x: number) => x >= 0x30 && x <= 0x37 : (x: number) => x === 0x30 || x === 0x31;
        const f = this.c();
        if (f === -1 || !ok(f)) fail("Expected at least one digit after the radix prefix");
        const ds = this.digits(ok);
        const g = this.c();
        if (g !== -1 && isAlnum(g)) fail("Invalid digit in number: " + nameAt(this.s, this.i));
        const n = BigInt((d === 0x78 ? "0x" : d === 0x6f ? "0o" : "0b") + ds);
        return this.integer(n);
      }
      if (d !== -1 && (isDigit(d) || d === 0x5f)) fail("Leading zeros are not allowed in numbers");
    }
    const ip = this.digits(isDigit);
    let float = false;
    let text = ip;
    if (this.c() === 0x2e) {
      this.i++;
      const f = this.c();
      if (f === -1 || !isDigit(f)) fail("A decimal point must be followed by at least one digit");
      text += "." + this.digits(isDigit);
      float = true;
    }
    if (this.c() === 0x65 || this.c() === 0x45) {
      this.i++;
      let es = "";
      if (this.c() === 0x2b || this.c() === 0x2d) {
        es = this.s[this.i];
        this.i++;
      }
      const f = this.c();
      if (f === -1 || !isDigit(f)) fail("An exponent must contain at least one digit");
      text += "e" + es + this.digits(isDigit);
      float = true;
    }
    if (float) {
      const v = Number(text);
      return sign === -1 ? -v : v;
    }
    let n = BigInt(ip);
    if (sign === -1) n = -n;
    return this.integer(n);
  }

  integer(n: bigint): number {
    if (n > MAX_SAFE || n < -MAX_SAFE) {
      if (n > I64_MAX || n < I64_MIN) fail("Integer is outside the 64-bit signed range");
      fail("Integer cannot be losslessly represented as a JavaScript number; it must be within +/-(2^53 - 1)");
    }
    const v = Number(n);
    return v === 0 ? 0 : v;
  }

  two(): number {
    // two digits at i, else -1
    const a = this.c();
    const b = this.c(1);
    if (a === -1 || b === -1 || !isDigit(a) || !isDigit(b)) return -1;
    this.i += 2;
    return (a - 0x30) * 10 + (b - 0x30);
  }

  date(): any {
    const year = Number(this.s.slice(this.i, this.i + 4));
    this.i += 5;
    const month = this.two();
    if (month < 0 || isDigit(this.c())) fail("Invalid date: expected a 2-digit month");
    if (month < 1 || month > 12) fail("Invalid date: month must be between 01 and 12");
    if (this.c() !== 0x2d) fail("Invalid date: expected a 2-digit day");
    this.i++;
    const day = this.two();
    if (day < 0) fail("Invalid date: expected a 2-digit day");
    const leap = (year % 4 === 0 && year % 100 !== 0) || year % 400 === 0;
    const dim = [31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31][month - 1];
    if (day < 1 || day > dim) fail("Invalid date: day is out of range for the month");
    const ds = String(year).padStart(4, "0") + "-" + String(month).padStart(2, "0") + "-" + String(day).padStart(2, "0");
    const c = this.c();
    let timed = false;
    if (c === 0x54 || c === 0x74) {
      this.i++;
      timed = true;
    } else if (c === 0x20 && isDigit(this.c(1))) {
      this.i++;
      timed = true;
    }
    const T = parseTemporal();
    if (!timed) return T.PlainDate.from(ds);
    const ts = this.timeText();
    const z = this.c();
    if (z === 0x5a || z === 0x7a) {
      this.i++;
      return T.Instant.from(ds + "T" + ts + "Z");
    }
    if (z === 0x2b || z === 0x2d) {
      this.i++;
      const oh = this.two();
      if (oh < 0) fail("Invalid date-time offset: expected 2-digit hours");
      if (oh > 23) fail("Invalid date-time offset: hours must be between 00 and 23");
      if (this.c() !== 0x3a) fail("Invalid date-time offset: expected ':' between hours and minutes");
      this.i++;
      const om = this.two();
      if (om < 0) fail("Invalid date-time offset: expected 2-digit minutes");
      if (om > 59) fail("Invalid date-time offset: minutes must be between 00 and 59");
      return T.Instant.from(ds + "T" + ts + String.fromCharCode(z) + String(oh).padStart(2, "0") + ":" + String(om).padStart(2, "0"));
    }
    return T.PlainDateTime.from(ds + "T" + ts);
  }

  time(): any {
    return parseTemporal().PlainTime.from(this.timeText());
  }

  // HH:MM[:SS[.f]], as Temporal reads it (seconds supplied, a leap second clamped, the fraction truncated to 9 digits)
  timeText(): string {
    const h = this.two();
    if (h < 0) fail("Invalid time: expected 2-digit hours");
    if (h > 23) fail("Invalid time: hours must be between 00 and 23");
    if (this.c() !== 0x3a) fail("Invalid time: expected 2-digit minutes");
    this.i++;
    const m = this.two();
    if (m < 0) fail("Invalid time: expected 2-digit minutes");
    if (m > 59) fail("Invalid time: minutes must be between 00 and 59");
    let sec = 0;
    let frac = "";
    if (this.c() === 0x3a) {
      this.i++;
      sec = this.two();
      if (sec < 0) fail("Invalid time: expected 2-digit seconds");
      if (sec > 60) fail("Invalid time: seconds must be between 00 and 60");
      if (this.c() === 0x2e) {
        this.i++;
        const j = this.i;
        while (this.c() !== -1 && isDigit(this.c())) this.i++;
        if (this.i === j) fail("Invalid time: expected at least one digit of fractional seconds");
        frac = "." + this.s.slice(j, Math.min(this.i, j + 9));
      }
    }
    if (sec === 60) sec = 59;
    return String(h).padStart(2, "0") + ":" + String(m).padStart(2, "0") + ":" + String(sec).padStart(2, "0") + frac;
  }

  escape(out: string[]): void {
    // at '\\'
    this.i++;
    const c = this.c();
    const simple: Record<number, string> = { 0x62: "\b", 0x74: "\t", 0x6e: "\n", 0x66: "\f", 0x72: "\r", 0x22: '"', 0x5c: "\\", 0x65: "\x1b" };
    if (c !== -1 && simple[c] !== undefined) {
      out.push(simple[c]);
      this.i++;
      return;
    }
    const n = c === 0x78 ? 2 : c === 0x75 ? 4 : c === 0x55 ? 8 : 0;
    if (n === 0) {
      if (c === -1) fail("Unterminated string");
      fail("Invalid escape sequence: " + nameAt(this.s, this.i));
    }
    this.i++;
    const h = this.s.slice(this.i, this.i + n);
    if (h.length !== n || ![...h].every(x => isHex(x.charCodeAt(0)))) {
      fail(n === 2 ? "A hex escape must be followed by exactly 2 hex digits" : "A Unicode escape must be followed by exactly " + n + " hex digits");
    }
    this.i += n;
    const v = parseInt(h, 16);
    if (v > 0x10ffff || (v >= 0xd800 && v <= 0xdfff)) fail("Escaped code point must be a Unicode scalar value");
    out.push(String.fromCodePoint(v));
  }

  basic(isKey: boolean): string {
    this.i++;
    const out: string[] = [];
    let j = this.i;
    for (;;) {
      const c = this.c();
      if (c === -1) fail("Unterminated string");
      if (c === 0x22) {
        out.push(this.s.slice(j, this.i));
        this.i++;
        return out.join("");
      }
      if (c === 0x5c) {
        out.push(this.s.slice(j, this.i));
        this.escape(out);
        j = this.i;
        continue;
      }
      if (c === 0x0a || (c === 0x0d && this.c(1) === 0x0a)) fail("Unterminated string; newlines must be escaped in basic strings");
      if (c === 0x0d) fail("Bare carriage return is not allowed; use \\r\\n or \\n");
      if ((c < 0x20 && c !== 0x09) || c === 0x7f) fail("Control character must be escaped in a string: " + hex2(c));
      this.i++;
    }
    void isKey;
  }

  literal(isKey: boolean): string {
    this.i++;
    const j = this.i;
    for (;;) {
      const c = this.c();
      if (c === -1) fail("Unterminated string");
      if (c === 0x27) {
        this.i++;
        return this.s.slice(j, this.i - 1);
      }
      if (c === 0x0a || (c === 0x0d && this.c(1) === 0x0a)) fail("Unterminated string; literal strings cannot contain newlines");
      if (c === 0x0d) fail("Bare carriage return is not allowed; use \\r\\n or \\n");
      if ((c < 0x20 && c !== 0x09) || c === 0x7f) fail("Control character is not allowed in a literal string: " + hex2(c));
      this.i++;
    }
    void isKey;
  }

  // the closing quotes of a multi-line string at i: the content's extra quotes, or -1 when they do not close it
  closing(q: number): number {
    let n = 0;
    while (this.c(n) === q) n++;
    if (n < 3) return -1;
    if (n > 5) fail("Too many quotes at the end of a multi-line string");
    return n - 3;
  }

  mlBasic(): string {
    this.i += 3;
    const nl = this.newline();
    this.i += nl;
    const out: string[] = [];
    let j = this.i;
    for (;;) {
      const c = this.c();
      if (c === -1) fail("Unterminated string");
      if (c === 0x22) {
        const extra = this.closing(0x22);
        if (extra >= 0) {
          out.push(this.s.slice(j, this.i), '"'.repeat(extra));
          this.i += extra + 3;
          return out.join("");
        }
        this.i++;
        continue;
      }
      if (c === 0x5c) {
        out.push(this.s.slice(j, this.i));
        // a line-ending backslash: whitespace, then a newline, then every whitespace and newline after it
        let k = this.i + 1;
        while (k < this.s.length && (this.s.charCodeAt(k) === 0x20 || this.s.charCodeAt(k) === 0x09)) k++;
        const save = this.i;
        this.i = k;
        const n = this.newline();
        if (n) {
          this.i += n;
          for (;;) {
            const d = this.c();
            if (d === 0x20 || d === 0x09) { this.i++; continue; }
            const m = this.newline();
            if (m) { this.i += m; continue; }
            break;
          }
        } else {
          this.i = save;
          this.escape(out);
        }
        j = this.i;
        continue;
      }
      if (c === 0x0d) {
        if (this.c(1) === 0x0a) {
          out.push(this.s.slice(j, this.i), "\n");
          this.i += 2;
          j = this.i;
          continue;
        }
        fail("Bare carriage return is not allowed; use \\r\\n or \\n");
      }
      if ((c < 0x20 && c !== 0x09 && c !== 0x0a) || c === 0x7f) fail("Control character must be escaped in a string: " + hex2(c));
      this.i++;
    }
  }

  mlLiteral(): string {
    this.i += 3;
    this.i += this.newline();
    const out: string[] = [];
    let j = this.i;
    for (;;) {
      const c = this.c();
      if (c === -1) fail("Unterminated string");
      if (c === 0x27) {
        const extra = this.closing(0x27);
        if (extra >= 0) {
          out.push(this.s.slice(j, this.i), "'".repeat(extra));
          this.i += extra + 3;
          return out.join("");
        }
        this.i++;
        continue;
      }
      if (c === 0x0d) {
        if (this.c(1) === 0x0a) {
          out.push(this.s.slice(j, this.i), "\n");
          this.i += 2;
          j = this.i;
          continue;
        }
        fail("Bare carriage return is not allowed; use \\r\\n or \\n");
      }
      if ((c < 0x20 && c !== 0x09 && c !== 0x0a) || c === 0x7f) fail("Control character is not allowed in a literal string: " + hex2(c));
      this.i++;
    }
  }

  enter(): void {
    if (++this.depth > MAX_DEPTH) throw new RangeError("Maximum call stack size exceeded");
  }

  array(): any[] {
    this.enter();
    this.i++;
    const a: any[] = [];
    for (;;) {
      this.wsAll();
      const c = this.c();
      if (c === -1) fail("Unterminated array; expected ']'");
      if (c === 0x5d) {
        this.i++;
        break;
      }
      a.push(this.value());
      this.wsAll();
      const d = this.c();
      if (d === 0x2c) { this.i++; continue; }
      if (d === 0x5d) { this.i++; break; }
      fail("Expected ',' or ']' in an array but found " + nameAt(this.s, this.i));
    }
    this.depth--;
    return a;
  }

  inlineTable(): any {
    this.enter();
    this.i++;
    const t = this.table("inline");
    // the inline table's own dotted tables are extended within it alone: closed once it ends
    const made: any[] = [];
    const before = this.kinds;
    void before;
    for (;;) {
      this.wsAll();
      const c = this.c();
      if (c === -1) fail("Unterminated inline table; expected '}'");
      if (c === 0x7d) {
        this.i++;
        break;
      }
      this.keyval(t, true);
      this.wsAll();
      const d = this.c();
      if (d === 0x2c) { this.i++; continue; }
      if (d === 0x7d) { this.i++; break; }
      fail("Expected ',' or '}' in an inline table but found " + nameAt(this.s, this.i));
    }
    // close the dotted tables made inside it
    const close = (o: any) => {
      for (const k of Object.keys(o)) {
        const v = o[k];
        if (this.isTable(v) && this.kinds.get(v) === "dotted") {
          this.kinds.set(v, "inline");
          close(v);
        }
      }
    };
    close(t);
    void made;
    this.depth--;
    return t;
  }
}

export function parse(s: string): any {
  return new Parser(s).parse();
}

// stringify

function stringifyFail(message: string): never {
  throw new TypeError(message);
}

const TOP = "TOML.stringify expects an object at the top level (a TOML document is a table)";

function temporalKind(v: any): string | undefined {
  const T = (globalThis as any).Temporal;
  if (!T || v === null || typeof v !== "object") return undefined;
  for (const k of ["Instant", "ZonedDateTime", "PlainDateTime", "PlainDate", "PlainTime", "PlainYearMonth", "PlainMonthDay", "Duration"]) {
    if (T[k] && v instanceof T[k]) return k;
  }
  return undefined;
}

function unbox(v: any): any {
  if (v instanceof Number || v instanceof String || v instanceof Boolean) return v.valueOf();
  return v;
}

const isTableValue = (v: any) =>
  v !== null && typeof v === "object" && !Array.isArray(v) && !(v instanceof Date) && temporalKind(v) === undefined &&
  !(v instanceof Number || v instanceof String || v instanceof Boolean);

const skipped = (v: any) => v === undefined || typeof v === "function" || typeof v === "symbol";

function quote(s: string): string {
  s = (s as any).toWellFormed ? (s as any).toWellFormed() : s;
  let out = '"';
  for (let i = 0; i < s.length; i++) {
    const c = s.charCodeAt(i);
    if (c === 0x22) out += '\\"';
    else if (c === 0x5c) out += "\\\\";
    else if (c === 0x0a) out += "\\n";
    else if (c === 0x09) out += "\\t";
    else if (c === 0x08) out += "\\b";
    else if (c === 0x0c) out += "\\f";
    else if (c === 0x0d) out += "\\r";
    else if (c < 0x20 || c === 0x7f) out += "\\u" + c.toString(16).toUpperCase().padStart(4, "0");
    else out += s[i];
  }
  return out + '"';
}

const keyText = (k: string) => (/^[A-Za-z0-9_-]+$/.test(k) ? k : quote(k));

function numberText(n: number): string {
  if (Number.isNaN(n)) return "nan";
  if (n === Infinity) return "inf";
  if (n === -Infinity) return "-inf";
  if (Object.is(n, -0)) return "-0.0";
  if (Number.isInteger(n)) {
    if (Math.abs(n) <= Number.MAX_SAFE_INTEGER) return String(n);
    const t = String(n);
    return t.includes("e") ? t : BigInt(n).toString() + ".0";
  }
  return String(n);
}

const pad = (n: number, w = 2) => String(n).padStart(w, "0");

function offsetText(min: number): string {
  const a = Math.abs(min);
  return (min < 0 ? "-" : "+") + pad(Math.floor(a / 60)) + ":" + pad(a % 60);
}

// an instant: in UTC when its year is 0000-9999, else at the whole-hour offset (at most ±23:59) that brings it in range
function instantText(i: any, own?: number): string {
  const T = (globalThis as any).Temporal;
  const at = (min: number) => {
    const z = i.toZonedDateTimeISO(offsetText(min));
    const pdt = z.toPlainDateTime().toString({ calendarName: "never" });
    return { pdt, year: z.year };
  };
  if (own !== undefined) {
    const r = at(own);
    if (r.year >= 0 && r.year <= 9999) return r.pdt + offsetText(own);
  }
  const u = at(0);
  if (u.year >= 0 && u.year <= 9999) return i.toString();
  const ns = BigInt(i.epochNanoseconds);
  const lo = -62167219200000000000n;
  const hi = 253402300800000000000n;
  const minute = 60000000000n;
  let need: bigint;
  if (ns < lo) need = lo - ns;
  else need = -(ns - hi + 1n);
  const sign = need < 0n ? -1n : 1n;
  const mag = need < 0n ? -need : need;
  let mins = Number((mag + 3600000000000n - 1n) / 3600000000000n) * 60;
  if (mins > 23 * 60 + 59) {
    mins = 23 * 60 + 59;
    if (mag > BigInt(mins) * minute) stringifyFail("TOML.stringify cannot serialize a Temporal.Instant outside years 0000-9999");
  }
  void T;
  const min = Number(sign) * mins;
  return at(min).pdt + offsetText(min);
}

function dateText(d: Date): string {
  const t = d.getTime();
  if (Number.isNaN(t)) stringifyFail("TOML.stringify cannot serialize an invalid Date");
  if (t < -62167219200000 || t > 253402300799999) stringifyFail("TOML.stringify cannot serialize a Date outside years 0000-9999");
  let s = d.toISOString();
  s = s.replace(/\.(\d{3})Z$/, (_m, f) => (f === "000" ? "Z" : "." + f.replace(/0+$/, "") + "Z"));
  return s;
}

function temporalText(v: any, kind: string): string {
  const range = (s: string) => {
    if (s.startsWith("+") || s.startsWith("-")) stringifyFail("TOML.stringify cannot serialize a Temporal." + kind + " outside years 0000-9999");
    return s;
  };
  switch (kind) {
    case "Instant":
      return instantText(v);
    case "ZonedDateTime": {
      const off = v.offsetNanoseconds;
      if (off % 60000000000 !== 0) return instantText(v.toInstant());
      return instantText(v.toInstant(), off / 60000000000);
    }
    case "PlainDateTime":
    case "PlainDate":
      return range(v.toString({ calendarName: "never" }));
    case "PlainTime":
      return v.toString();
  }
  stringifyFail("TOML.stringify cannot serialize Temporal." + kind + " (it has no TOML representation)");
}

class Writer {
  stack = new Set<any>();
  blocks: string[] = [];

  enter(v: any): void {
    if (this.stack.has(v)) stringifyFail("Converting circular structure to TOML");
    this.stack.add(v);
  }

  inline(v: any, where: string): string {
    v = unbox(v);
    if (v === null) stringifyFail(where === "array" ? "TOML cannot represent null in an array" : "TOML cannot represent null");
    if (v === undefined) stringifyFail("TOML cannot represent undefined in an array");
    switch (typeof v) {
      case "string": return quote(v);
      case "number": return numberText(v);
      case "boolean": return v ? "true" : "false";
      case "bigint": stringifyFail("TOML.stringify cannot serialize BigInt");
    }
    if (v instanceof Date) return dateText(v);
    const tk = temporalKind(v);
    if (tk) return temporalText(v, tk);
    if (Array.isArray(v)) {
      this.enter(v);
      const parts = v.map(e => this.inline(e, "array"));
      this.stack.delete(v);
      return "[" + parts.join(", ") + "]";
    }
    if (typeof v === "object") {
      this.enter(v);
      const parts: string[] = [];
      for (const k of Object.keys(v)) {
        const e = v[k];
        if (skipped(e)) continue;
        if (e === null) stringifyFail("TOML cannot represent null (key '" + k + "'); remove the key or use a sentinel value");
        parts.push(keyText(k) + " = " + this.inline(e, "table"));
      }
      this.stack.delete(v);
      return parts.length ? "{ " + parts.join(", ") + " }" : "{}";
    }
    stringifyFail("TOML.stringify cannot serialize " + typeof v);
  }

  // a table at path (one array the walk pushes to and pops from): its block (header 1: [a.b], 2: [[a.b]], 0: none), then its
  // tables and arrays of tables; the header's text made when the block is written, not at each level of a deep chain
  table(t: any, path: string[], header: 0 | 1 | 2, force: boolean): void {
    this.enter(t);
    if (path.length > MAX_WRITE_DEPTH) throw new RangeError("Maximum call stack size exceeded");
    const kv: string[] = [];
    const tables: [string, any][] = [];
    const aots: [string, any[]][] = [];
    for (const k of Object.keys(t)) {
      const raw = t[k];
      if (skipped(raw)) continue;
      if (raw === null) stringifyFail("TOML cannot represent null (key '" + k + "'); remove the key or use a sentinel value");
      const v = unbox(raw);
      if (isTableValue(v)) tables.push([k, v]);
      else if (Array.isArray(v) && v.length > 0 && v.every(e => isTableValue(unbox(e)))) aots.push([k, v]);
      else kv.push(keyText(k) + " = " + this.inline(v, "table"));
    }
    const head = () => (header === 1 ? "[" + path.join(".") + "]" : "[[" + path.join(".") + "]]");
    if (header !== 0 && (force || kv.length > 0 || (tables.length === 0 && aots.length === 0))) {
      this.blocks.push(head() + "\n" + kv.map(l => l + "\n").join(""));
    } else if (header === 0 && kv.length > 0) {
      this.blocks.push(kv.map(l => l + "\n").join(""));
    }
    for (const [k, v] of tables) {
      path.push(keyText(k));
      this.table(v, path, 1, false);
      path.pop();
    }
    for (const [k, a] of aots) {
      path.push(keyText(k));
      this.enter(a);
      for (const e of a) this.table(unbox(e), path, 2, true);
      this.stack.delete(a);
      path.pop();
    }
    this.stack.delete(t);
  }
}

export function stringify(value: any, replacer?: any, _space?: any): string | undefined {
  if (replacer !== undefined && replacer !== null) stringifyFail("TOML.stringify does not support the replacer argument");
  if (value === undefined) return undefined;
  if (!isTableValue(value)) stringifyFail(TOP);
  const w = new Writer();
  w.table(value, [], 0, false);
  return w.blocks.join("\n");
}

export default { parse, stringify };
