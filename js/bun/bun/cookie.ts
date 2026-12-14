// Bun.Cookie and Bun.CookieMap (doc/js/SPEC.md §17.2's JS10.12), as Bun's documentation states them (docs/runtime/cookies.mdx)
// over RFC 6265's syntax: a Cookie's name, value and attributes (domain, path "/" by default, expires as a Date, maxAge,
// secure, httpOnly, partitioned, sameSite "lax" by default), serialized for Set-Cookie (the value percent-encoded as UTF-8,
// Expires an IMF-fixdate), parsed from a Set-Cookie string; a CookieMap over a Cookie header (values percent-decoded, names
// literal), an object or pairs, its changes (set and delete, a deletion an expired cookie, Secure for the __Host- and
// __Secure- prefixes) kept in order apart from the original cookies and listed by toSetCookieHeaders. Arbace's own, from the
// documentation.
import { checkAllocation } from "arbace:layer/internal/errors";


function typeError(message: string, code?: string): any {
  const e: any = new TypeError(message);
  if (code) e.code = code;
  return e;
}

// a cookie name: RFC 6265's token (no control character, space, separator '=' or ';', nothing beyond ASCII)
function validName(s: string): boolean {
  for (let i = 0; i < s.length; i++) {
    const c = s.charCodeAt(i);
    if (c <= 0x20 || c >= 0x7f || c === 0x3d || c === 0x3b) return false;
  }
  return true;
}

// a domain or path attribute: no control character, ';' or anything beyond ASCII (a domain no space or comma either)
function validAttr(s: string, domain: boolean): boolean {
  for (let i = 0; i < s.length; i++) {
    const c = s.charCodeAt(i);
    if (c < 0x20 || c >= 0x7f || c === 0x3b) return false;
    if (domain && (c === 0x20 || c === 0x2c || c === 0x2f || c === 0x2a)) return false;
  }
  return true;
}

function checkName(name: any): string {
  const s = String(name);
  if (s === "") throw typeError("Cookie name is required", "ERR_INVALID_ARG_VALUE");
  if (!validName(s)) throw typeError("Invalid cookie name: contains invalid characters", "ERR_INVALID_ARG_VALUE");
  return s;
}

function checkDomain(v: any): string | null {
  if (v === undefined || v === null) return null;
  const s = String(v);
  if (!validAttr(s, true)) throw typeError("Invalid cookie domain: contains invalid characters", "ERR_INVALID_ARG_VALUE");
  return s;
}

function checkPath(v: any): string {
  const s = String(v);
  if (!validAttr(s, false)) throw typeError("Invalid cookie path: contains invalid characters", "ERR_INVALID_ARG_VALUE");
  return s;
}

function checkSameSite(v: any): string {
  if (v === "strict" || v === "lax" || v === "none") return v;
  throw typeError("Invalid sameSite value. Must be 'strict', 'lax', or 'none'", "ERR_INVALID_ARG_VALUE");
}

function inspect(v: any): string {
  const B = (globalThis as any).Bun;
  try {
    return B && typeof B.inspect === "function" ? B.inspect(v) : String(v);
  } catch {
    return String(v);
  }
}

function checkExpires(v: any): Date | undefined {
  if (v === undefined || v === null) return undefined;
  if (v instanceof Date) {
    const t = v.getTime();
    if (Number.isNaN(t)) throw typeError("expires must be a valid Date (or Number)", "ERR_INVALID_ARG_VALUE");
    return new Date(t);
  }
  if (typeof v === "number") {
    if (!Number.isFinite(v)) throw typeError("expires must be a valid Number", "ERR_INVALID_ARG_VALUE");
    return new Date(v * 1000);
  }
  if (typeof v === "string") {
    const t = Date.parse(v);
    if (Number.isNaN(t)) throw typeError("Invalid cookie expiration date", "ERR_INVALID_ARG_VALUE");
    return new Date(t);
  }
  throw typeError("The argument 'expires' Invalid expires value. Must be a Date or a number. Received " + inspect(v),
    "ERR_INVALID_ARG_VALUE");
}

const wellFormed = (s: string) => ((s as any).toWellFormed ? (s as any).toWellFormed() : s);

// the value as Set-Cookie writes it: UTF-8, every byte outside RFC 6265's cookie-octet set (and '%') percent-encoded
function encodeValue(s: string): string {
  let out = "";
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c < 0x80 && /[A-Za-z0-9\-_.!~*'()]/.test(ch)) out += ch;
    else out += encodeURIComponent(ch);
  }
  return out;
}

function decodeValue(s: string): string | undefined {
  if (s.indexOf("%") < 0) return s;
  try {
    return decodeURIComponent(s);
  } catch {
    return undefined;
  }
}

const imfDate = (d: Date) => d.toUTCString();

export class Cookie {
  #name = "";
  #value = "";
  #domain: string | null = null;
  #path = "/";
  #expires: Date | undefined = undefined;
  #maxAge: number | undefined = undefined;
  #secure = false;
  #httpOnly = false;
  #partitioned = false;
  #sameSite = "lax";

  constructor(a?: any, b?: any, c?: any) {
    if (typeof a === "string" && arguments.length === 1) {
      parseInto(this, a);
      return;
    }
    if (a !== null && typeof a === "object" && !(typeof a === "string")) {
      if (a.name === undefined || a.name === null) throw typeError("Cookie name is required", "ERR_INVALID_ARG_VALUE");
      this.#name = checkName(a.name);
      this.#value = wellFormed(a.value === undefined || a.value === null ? "" : String(a.value));
      this.#options(a);
      return;
    }
    if (a === undefined || a === null) throw typeError("Cookie name is required", "ERR_INVALID_ARG_VALUE");
    this.#name = checkName(a);
    this.#value = wellFormed(b === undefined || b === null ? "" : String(b));
    if (c !== undefined && c !== null) {
      if (typeof c !== "object") throw typeError("Options must be an object", "ERR_INVALID_ARG_TYPE");
      this.#options(c);
    }
  }

  #options(o: any): void {
    const domain = o.domain;
    const path = o.path;
    const expires = o.expires;
    const maxAge = o.maxAge;
    const sameSite = o.sameSite;
    this.#domain = checkDomain(domain);
    if (path !== undefined && path !== null) this.#path = checkPath(path);
    this.#expires = checkExpires(expires);
    if (maxAge !== undefined && maxAge !== null) this.#maxAge = Number(maxAge);
    this.#secure = !!o.secure;
    this.#httpOnly = !!o.httpOnly;
    this.#partitioned = !!o.partitioned;
    if (sameSite !== undefined && sameSite !== null) this.#sameSite = checkSameSite(sameSite);
  }

  // the parser's setters (Cookie.parse)
  static $set(c: Cookie, k: string, v: any): void {
    switch (k) {
      case "name": c.#name = v; break;
      case "value": c.#value = v; break;
      case "domain": c.#domain = v; break;
      case "path": c.#path = v; break;
      case "expires": c.#expires = v; break;
      case "maxAge": c.#maxAge = v; break;
      case "secure": c.#secure = v; break;
      case "httpOnly": c.#httpOnly = v; break;
      case "partitioned": c.#partitioned = v; break;
      case "sameSite": c.#sameSite = v; break;
    }
  }

  get name(): string { return this.#name; }
  set name(_v: any) {}
  get value(): string { return this.#value; }
  set value(v: any) { this.#value = wellFormed(String(v)); }
  get domain(): string | null { return this.#domain; }
  set domain(v: any) { this.#domain = checkDomain(v); }
  get path(): string { return this.#path; }
  set path(v: any) { this.#path = checkPath(v); }
  get expires(): Date | undefined { return this.#expires === undefined ? undefined : new Date(this.#expires.getTime()); }
  set expires(v: any) { this.#expires = checkExpires(v); }
  get maxAge(): number | undefined { return this.#maxAge; }
  set maxAge(v: any) { this.#maxAge = v === undefined || v === null ? undefined : Number(v); }
  get secure(): boolean { return this.#secure; }
  set secure(v: any) { this.#secure = !!v; }
  get httpOnly(): boolean { return this.#httpOnly; }
  set httpOnly(v: any) { this.#httpOnly = !!v; }
  get partitioned(): boolean { return this.#partitioned; }
  set partitioned(v: any) { this.#partitioned = !!v; }
  get sameSite(): string { return this.#sameSite; }
  set sameSite(v: any) { this.#sameSite = checkSameSite(v); }

  isExpired(): boolean {
    if (this.#maxAge !== undefined && !Number.isNaN(this.#maxAge)) return this.#maxAge <= 0;
    if (this.#expires !== undefined) return this.#expires.getTime() < Date.now();
    return false;
  }

  serialize(): string {
    let s = this.#name + "=" + encodeValue(this.#value);
    if (this.#domain !== null) s += "; Domain=" + this.#domain;
    if (this.#path !== "") s += "; Path=" + this.#path;
    if (this.#expires !== undefined) s += "; Expires=" + imfDate(this.#expires);
    if (this.#maxAge !== undefined && Number.isFinite(this.#maxAge)) s += "; Max-Age=" + Math.trunc(this.#maxAge);
    if (this.#secure) s += "; Secure";
    if (this.#httpOnly) s += "; HttpOnly";
    if (this.#partitioned) s += "; Partitioned";
    s += "; SameSite=" + this.#sameSite[0].toUpperCase() + this.#sameSite.slice(1);
    checkAllocation(s.length);
    return s;
  }

  toString(): string {
    return this.serialize();
  }

  toJSON(): any {
    const o: any = { name: this.#name, value: this.#value };
    if (this.#domain !== null) o.domain = this.#domain;
    o.path = this.#path;
    if (this.#expires !== undefined) o.expires = new Date(this.#expires.getTime());
    if (this.#maxAge !== undefined) o.maxAge = this.#maxAge;
    o.secure = this.#secure;
    o.sameSite = this.#sameSite;
    o.httpOnly = this.#httpOnly;
    o.partitioned = this.#partitioned;
    return o;
  }

  static parse(s: any): Cookie {
    return new Cookie(String(s));
  }

  static from(name: any, value: any, options?: any): Cookie {
    return new Cookie(name, value, options);
  }
}

// parseInto: a Set-Cookie string's cookie into c (its first pair the name and value, then the attributes, a repeated one's
// last value winning); a line break, a NUL or a character beyond ASCII is refused
function parseInto(c: Cookie, s: string): void {
  for (let i = 0; i < s.length; i++) {
    const k = s.charCodeAt(i);
    if (k === 0 || k === 0x0a || k === 0x0d || k > 0x7e) throw typeError("Invalid cookie string: contains invalid characters", "ERR_INVALID_ARG_VALUE");
  }
  const parts = s.split(";");
  const first = parts[0];
  const eq = first.indexOf("=");
  if (eq < 0) throw typeError("Invalid cookie string: no '=' found", "ERR_INVALID_ARG_VALUE");
  const name = first.slice(0, eq).trim();
  if (name === "") throw typeError("Cookie name is required", "ERR_INVALID_ARG_VALUE");
  if (!validName(name)) throw typeError("Invalid cookie name: contains invalid characters", "ERR_INVALID_ARG_VALUE");
  const raw = first.slice(eq + 1).trim();
  Cookie.$set(c, "name", name);
  Cookie.$set(c, "value", decodeValue(raw) ?? raw);
  for (let i = 1; i < parts.length; i++) {
    const p = parts[i].trim();
    if (p === "") continue;
    const e = p.indexOf("=");
    const key = (e < 0 ? p : p.slice(0, e)).trim().toLowerCase();
    const val = e < 0 ? "" : p.slice(e + 1).trim();
    switch (key) {
      case "domain":
        if (val !== "" && validAttr(val, true)) Cookie.$set(c, "domain", val);
        break;
      case "path":
        if (validAttr(val, false)) Cookie.$set(c, "path", val === "" ? "/" : val);
        break;
      case "expires": {
        const t = Date.parse(val);
        if (!Number.isNaN(t)) Cookie.$set(c, "expires", new Date(t));
        break;
      }
      case "max-age": {
        if (/^-?\d+$/.test(val)) {
          const n = Number(val);
          if (Number.isFinite(n)) Cookie.$set(c, "maxAge", n);
        }
        break;
      }
      case "secure": Cookie.$set(c, "secure", true); break;
      case "httponly": Cookie.$set(c, "httpOnly", true); break;
      case "partitioned": Cookie.$set(c, "partitioned", true); break;
      case "samesite": {
        const v = val.toLowerCase();
        if (v === "strict" || v === "lax" || v === "none") Cookie.$set(c, "sameSite", v);
        break;
      }
    }
  }
}

// CookieMap

type Change = { name: string; cookie: Cookie; deleted: boolean };
type Original = { name: string; value: string; hidden: boolean };

// the Cookie header's cookies: name=value pairs split at ';', whitespace around them dropped, the values percent-decoded
// (a value that does not decode is dropped), the names literal; a name given twice is kept twice, in order (JS10.15: get
// answers the first, as Bun.serve's req.cookies does, and the iterators give both, the later last)
function parseHeader(s: string): Original[] {
  const out: Original[] = [];
  for (const part of s.split(";")) {
    const eq = part.indexOf("=");
    if (eq < 0) continue;
    const name = part.slice(0, eq).replace(/^[ \t]+|[ \t]+$/g, "");
    if (name === "") continue;
    const v = decodeValue(part.slice(eq + 1).replace(/^[ \t]+|[ \t]+$/g, ""));
    if (v === undefined) continue;
    out.push({ name, value: v, hidden: false });
  }
  return out;
}

const deletedPrefix = (name: string) => name.startsWith("__Host-") || name.startsWith("__Secure-");

export class CookieMap {
  #changes: Change[] = [];
  #originals: Original[] = [];

  constructor(init?: any) {
    if (init === undefined || init === null) return;
    if (typeof init === "string") {
      this.#originals = parseHeader(init);
      return;
    }
    const add = (name: string, value: string) => {
      const o = this.#originals.find(e => e.name === name);
      if (o) o.value = value;
      else this.#originals.push({ name, value, hidden: false });
    };
    if (Array.isArray(init)) {
      for (const pair of init) {
        if (!Array.isArray(pair) || pair.length !== 2) throw typeError("Expected arrays of exactly two strings", "ERR_INVALID_ARG_TYPE");
        add(String(pair[0]), String(pair[1]));
      }
      return;
    }
    if (typeof init === "object" || typeof init === "function") {
      for (const [k, v] of Object.entries(init)) add(k, String(v));
    }
  }

  #live(): Change[] {
    return this.#changes.filter(e => !e.deleted);
  }

  #hide(name: string): void {
    const i = this.#changes.findIndex(e => e.name === name);
    if (i >= 0) this.#changes.splice(i, 1);
    for (const o of this.#originals) if (o.name === name) o.hidden = true;
  }

  get(name: any): string | null {
    const n = String(name);
    const c = this.#changes.find(e => e.name === n);
    if (c) return c.deleted ? null : c.cookie.value;
    const o = this.#originals.find(e => e.name === n && !e.hidden);
    return o ? o.value : null;
  }

  has(name: any): boolean {
    return this.get(name) !== null;
  }

  set(a: any, b?: any, c?: any): void {
    let cookie: Cookie;
    if (a instanceof Cookie) cookie = a;
    else if (a !== null && typeof a === "object") cookie = new Cookie(a);
    else cookie = new Cookie(a, b, c ?? {});
    this.#hide(cookie.name);
    this.#changes.push({ name: cookie.name, cookie, deleted: false });
  }

  delete(a: any, b?: any): void {
    let name: any;
    let o: any = {};
    if (a !== null && typeof a === "object") {
      name = a.name;
      o = a;
    } else {
      name = a;
      if (b !== null && typeof b === "object") o = b;
    }
    if (typeof name !== "string" || name === "") throw typeError("Cookie name is required", "ERR_INVALID_ARG_VALUE");
    const n = checkName(name);
    const opts: any = { expires: new Date(0), path: o.path === undefined || o.path === null ? "/" : o.path };
    if (o.domain !== undefined && o.domain !== null) opts.domain = o.domain;
    if (deletedPrefix(n)) opts.secure = true;
    const cookie = new Cookie(n, "", opts);
    this.#hide(n);
    this.#changes.push({ name: n, cookie, deleted: true });
  }

  get size(): number {
    return this.#live().length + this.#originals.filter(o => !o.hidden).length;
  }

  toSetCookieHeaders(): string[] {
    return this.#changes.map(e => e.cookie.serialize());
  }

  toJSON(): Record<string, string> {
    const o: any = {};
    for (const [k, v] of this.entries()) Object.defineProperty(o, k, { value: v, writable: true, enumerable: true, configurable: true });
    return o;
  }

  // the entries: the changes that set a cookie, in order, then the original cookies not changed; a live walk by index (a
  // change deleted while walking shifts the ones after it, as FormData's iterator does)
  *#walk(): Generator<[string, string]> {
    let i = 0;
    for (;;) {
      const live = this.#live();
      if (i < live.length) {
        const e = live[i++];
        yield [e.name, e.cookie.value];
        continue;
      }
      const k = i - live.length;
      if (k >= this.#originals.length) return;
      i++;
      const o = this.#originals[k];
      if (!o.hidden) yield [o.name, o.value];
    }
  }

  entries(): IterableIterator<[string, string]> {
    return this.#walk();
  }

  *keys(): IterableIterator<string> {
    for (const [k] of this.#walk()) yield k;
  }

  *values(): IterableIterator<string> {
    for (const [, v] of this.#walk()) yield v;
  }

  forEach(cb: any, thisArg?: any): void {
    for (const [k, v] of this.#walk()) cb.call(thisArg, v, k, this);
  }

  [Symbol.iterator](): IterableIterator<[string, string]> {
    return this.#walk();
  }
}

export default { Cookie, CookieMap };
