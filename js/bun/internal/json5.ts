// JSON5 (json5.org, the specification v1.0.0) read into JavaScript values: Bun's .json5 loader's parser on Arbace's Bun
// layer (doc/js/SPEC.md §17.2's JS11.4 loaders). Comments (// and /* */), unquoted and single-quoted keys, single-quoted
// strings with line continuations and the \x, \v, \0 escapes, trailing commas, hexadecimal numbers, a leading + sign, a
// leading or trailing decimal point, Infinity and NaN, and ECMAScript's whitespace. Arbace's own, written from the
// specification's grammar; no third-party code.

const WS = /[\t\n\v\f\r \u00a0\u1680\u2000-\u200a\u2028\u2029\u202f\u205f\u3000\ufeff]/;
const NUM = /[+-]?(?:Infinity|NaN|0[xX][0-9a-fA-F]+|(?:0|[1-9][0-9]*)(?:\.[0-9]*)?(?:[eE][+-]?[0-9]+)?|\.[0-9]+(?:[eE][+-]?[0-9]+)?)/y;
const ID_START = /[\p{ID_Start}$_]/u;
const ID_PART = /[\p{ID_Continue}$\u200c\u200d]/u;
const MAX_DEPTH = 10000;

function setKey(o: any, k: string, v: any): void {
  Object.defineProperty(o, k, { value: v, writable: true, enumerable: true, configurable: true });
}

class Parser {
  s: string;
  i = 0;
  depth = 0;
  constructor(s: string) {
    this.s = s;
  }

  fail(msg: string, at: number = this.i): never {
    let line = 1,
      col = 1;
    for (let j = 0; j < at && j < this.s.length; j++) {
      const c = this.s[j];
      if (c === "\n" || c === "\u2028" || c === "\u2029" || (c === "\r" && this.s[j + 1] !== "\n")) {
        line++;
        col = 1;
      } else col++;
    }
    throw new SyntaxError("JSON5 Parse error: " + msg + " (line " + line + ", column " + col + ")");
  }

  unexpected(): never {
    if (this.i >= this.s.length) this.fail("Unexpected end of input");
    const cp = this.s.codePointAt(this.i)!;
    this.fail("Unexpected character " + JSON.stringify(String.fromCodePoint(cp)));
  }

  // whitespace and comments
  skip(): void {
    const s = this.s;
    for (;;) {
      const c = s[this.i];
      if (c === undefined) return;
      if (c === "/") {
        const d = s[this.i + 1];
        if (d === "/") {
          this.i += 2;
          while (this.i < s.length && s[this.i] !== "\n" && s[this.i] !== "\r" && s[this.i] !== "\u2028" && s[this.i] !== "\u2029") this.i++;
          continue;
        }
        if (d === "*") {
          const e = s.indexOf("*/", this.i + 2);
          if (e < 0) this.fail("Unterminated comment");
          this.i = e + 2;
          continue;
        }
        return;
      }
      if (WS.test(c)) {
        this.i++;
        continue;
      }
      return;
    }
  }

  value(): any {
    this.skip();
    const s = this.s;
    const c = s[this.i];
    if (c === undefined) this.unexpected();
    if (c === "{") return this.object();
    if (c === "[") return this.array();
    if (c === '"' || c === "'") return this.string(c);
    if (c === "t" && s.startsWith("true", this.i) && !this.identContinues(this.i + 4)) return ((this.i += 4), true);
    if (c === "f" && s.startsWith("false", this.i) && !this.identContinues(this.i + 5)) return ((this.i += 5), false);
    if (c === "n" && s.startsWith("null", this.i) && !this.identContinues(this.i + 4)) return ((this.i += 4), null);
    if (c === "+" || c === "-" || c === "." || (c >= "0" && c <= "9") || c === "I" || c === "N") return this.number();
    this.unexpected();
  }

  identContinues(j: number): boolean {
    const cp = this.s.codePointAt(j);
    if (cp === undefined) return false;
    return ID_PART.test(String.fromCodePoint(cp)) || cp === 0x5c;
  }

  number(): number {
    NUM.lastIndex = this.i;
    const m = NUM.exec(this.s);
    if (!m) this.unexpected();
    const t = m[0];
    const end = this.i + t.length;
    // a number runs into no identifier character (1a, 0x, 01)
    if (end < this.s.length && (this.identContinues(end) || (this.s[end] >= "0" && this.s[end] <= "9") || this.s[end] === ".")) {
      this.i = end;
      this.unexpected();
    }
    this.i = end;
    let sign = 1;
    let body = t;
    if (body[0] === "+") body = body.slice(1);
    else if (body[0] === "-") {
      sign = -1;
      body = body.slice(1);
    }
    if (body === "Infinity") return sign * Infinity;
    if (body === "NaN") return NaN;
    if (body[0] === "0" && (body[1] === "x" || body[1] === "X")) return sign * Number(body);
    return sign * Number(body);
  }

  string(q: string): string {
    const s = this.s;
    const start = this.i;
    this.i++;
    let out = "";
    for (;;) {
      const c = s[this.i];
      if (c === undefined) this.fail("Unterminated string", start);
      if (c === q) {
        this.i++;
        return out;
      }
      if (c === "\n" || c === "\r") this.fail("Unterminated string", start);
      if (c !== "\\") {
        out += c;
        this.i++;
        continue;
      }
      this.i++;
      const e = s[this.i];
      if (e === undefined) this.fail("Unterminated string", start);
      this.i++;
      switch (e) {
        case "'":
        case '"':
        case "\\":
          out += e;
          break;
        case "/":
          out += "/";
          break;
        case "b":
          out += "\b";
          break;
        case "f":
          out += "\f";
          break;
        case "n":
          out += "\n";
          break;
        case "r":
          out += "\r";
          break;
        case "t":
          out += "\t";
          break;
        case "v":
          out += "\v";
          break;
        case "0":
          if (s[this.i] >= "0" && s[this.i] <= "9") this.fail("Invalid escape sequence");
          out += "\0";
          break;
        case "x": {
          const h = s.slice(this.i, this.i + 2);
          if (!/^[0-9a-fA-F]{2}$/.test(h)) this.fail("Invalid escape sequence");
          out += String.fromCharCode(parseInt(h, 16));
          this.i += 2;
          break;
        }
        case "u": {
          const h = s.slice(this.i, this.i + 4);
          if (!/^[0-9a-fA-F]{4}$/.test(h)) this.fail("Invalid escape sequence");
          out += String.fromCharCode(parseInt(h, 16));
          this.i += 4;
          break;
        }
        case "\r":
          if (s[this.i] === "\n") this.i++;
          break;
        case "\n":
        case "\u2028":
        case "\u2029":
          break;
        default:
          if (e >= "1" && e <= "9") this.fail("Invalid escape sequence");
          out += e;
      }
    }
  }

  // an IdentifierName, \uXXXX escapes allowed
  ident(): string {
    const s = this.s;
    let out = "";
    let first = true;
    for (;;) {
      const cp = s.codePointAt(this.i);
      if (cp === undefined) break;
      let ch: string;
      let width: number;
      if (cp === 0x5c) {
        if (s[this.i + 1] !== "u") this.fail("Invalid escape sequence");
        const h = s.slice(this.i + 2, this.i + 6);
        if (!/^[0-9a-fA-F]{4}$/.test(h)) this.fail("Invalid escape sequence");
        ch = String.fromCharCode(parseInt(h, 16));
        width = 6;
        if (!(first ? ID_START : ID_PART).test(ch)) this.fail("Invalid identifier escape");
      } else {
        ch = String.fromCodePoint(cp);
        width = ch.length;
        if (!(first ? ID_START : ID_PART).test(ch)) break;
      }
      out += ch;
      this.i += width;
      first = false;
    }
    if (first) this.unexpected();
    return out;
  }

  object(): any {
    if (++this.depth > MAX_DEPTH) throw new RangeError("JSON5 Parse error: nesting is too deep");
    this.i++;
    const o: any = {};
    for (;;) {
      this.skip();
      if (this.s[this.i] === "}") {
        this.i++;
        break;
      }
      const c = this.s[this.i];
      const key = c === '"' || c === "'" ? this.string(c) : this.ident();
      this.skip();
      if (this.s[this.i] !== ":") this.unexpected();
      this.i++;
      setKey(o, key, this.value());
      this.skip();
      const d = this.s[this.i];
      if (d === ",") {
        this.i++;
        continue;
      }
      if (d === "}") {
        this.i++;
        break;
      }
      this.unexpected();
    }
    this.depth--;
    return o;
  }

  array(): any[] {
    if (++this.depth > MAX_DEPTH) throw new RangeError("JSON5 Parse error: nesting is too deep");
    this.i++;
    const a: any[] = [];
    for (;;) {
      this.skip();
      if (this.s[this.i] === "]") {
        this.i++;
        break;
      }
      a.push(this.value());
      this.skip();
      const d = this.s[this.i];
      if (d === ",") {
        this.i++;
        continue;
      }
      if (d === "]") {
        this.i++;
        break;
      }
      this.unexpected();
    }
    this.depth--;
    return a;
  }
}

export function parseJSON5(src: string): any {
  const p = new Parser(src.charCodeAt(0) === 0xfeff ? src.slice(1) : src);
  const v = p.value();
  p.skip();
  if (p.i < p.s.length) p.unexpected();
  return v;
}
