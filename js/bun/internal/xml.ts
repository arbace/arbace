// XML 1.0 (Fifth Edition, w3.org/TR/xml) read into Bun's compact object shape: the .xml loader's parser on Arbace's Bun
// layer (doc/js/SPEC.md §17.2's JS11.4 loaders; the shape is docs/runtime/xml.mdx's). A non-validating processor that does
// not read external entities: the prolog, the internal DTD subset's general entities and attribute defaults, elements,
// attributes (normalized), character data, CDATA sections, character and entity references, comments and processing
// instructions (not represented); every document must be well-formed. Iterative, so a deep document cannot overflow the stack:
// past MAX_DEPTH it throws "Nesting is too deep". Arbace's own, written from the specification's grammar; no third-party code.

export const MAX_DEPTH = 10000;
const MAX_EXPANSION = 1 << 24; // characters one document's entity references may add up to
const MAX_ENTITY_DEPTH = 40;

export class XMLError extends Error {
  pos: number;
  deep: boolean;
  constructor(message: string, pos: number, deep = false) {
    super(message);
    this.pos = pos;
    this.deep = deep;
  }
}

// bytes (a string of code units 0..255) decoded as XML does: a byte-order mark or the declaration's encoding picks UTF-8,
// UTF-16 or ISO-8859-1
export function decodeXMLBytes(b: string): string {
  const n = b.length;
  const at = (i: number) => b.charCodeAt(i);
  if (n >= 2 && at(0) === 0xfe && at(1) === 0xff) return utf16(b, 2, false);
  if (n >= 2 && at(0) === 0xff && at(1) === 0xfe) return utf16(b, 2, true);
  if (n >= 3 && at(0) === 0xef && at(1) === 0xbb && at(2) === 0xbf) return utf8(b, 3);
  if (n >= 4 && at(0) === 0x3c && at(1) === 0 && at(2) === 0x3f && at(3) === 0) return utf16(b, 0, true);
  if (n >= 4 && at(0) === 0 && at(1) === 0x3c && at(2) === 0 && at(3) === 0x3f) return utf16(b, 0, false);
  let enc = "utf-8";
  if (b.startsWith("<?xml")) {
    const end = b.indexOf("?>");
    const m = /\sencoding\s*=\s*(?:"([A-Za-z][A-Za-z0-9._-]*)"|'([A-Za-z][A-Za-z0-9._-]*)')/.exec(end < 0 ? b : b.slice(0, end));
    if (m) enc = (m[1] ?? m[2]).toLowerCase();
  }
  switch (enc) {
    case "utf-8":
    case "utf8":
      return utf8(b, 0);
    case "iso-8859-1":
    case "iso_8859-1":
    case "latin1":
    case "l1":
    case "iso-ir-100":
    case "us-ascii":
    case "ascii":
      return b;
    case "utf-16":
    case "utf-16le":
    case "utf-16be":
    case "ucs-2":
      throw new XMLError("Encoding " + enc + " needs a byte-order mark", 0);
  }
  throw new XMLError("Unsupported encoding " + enc, 0);
}

function utf16(b: string, from: number, le: boolean): string {
  const out: string[] = [];
  let chunk = "";
  for (let i = from; i + 1 < b.length; i += 2) {
    const lo = le ? b.charCodeAt(i) : b.charCodeAt(i + 1);
    const hi = le ? b.charCodeAt(i + 1) : b.charCodeAt(i);
    chunk += String.fromCharCode((hi << 8) | lo);
    if (chunk.length >= 8192) {
      out.push(chunk);
      chunk = "";
    }
  }
  out.push(chunk);
  return out.join("");
}

function utf8(b: string, from: number): string {
  const out: string[] = [];
  let chunk: number[] = [];
  const flush = () => {
    out.push(String.fromCharCode.apply(null, chunk as any));
    chunk = [];
  };
  const n = b.length;
  const bad = (i: number): never => {
    throw new XMLError("Invalid UTF-8 byte sequence", i);
  };
  for (let i = from; i < n; ) {
    const c = b.charCodeAt(i);
    let cp: number;
    if (c < 0x80) {
      cp = c;
      i++;
    } else if (c >= 0xc2 && c <= 0xdf) {
      const c1 = b.charCodeAt(i + 1);
      if ((c1 & 0xc0) !== 0x80) bad(i);
      cp = ((c & 0x1f) << 6) | (c1 & 0x3f);
      i += 2;
    } else if (c >= 0xe0 && c <= 0xef) {
      const c1 = b.charCodeAt(i + 1),
        c2 = b.charCodeAt(i + 2);
      if ((c1 & 0xc0) !== 0x80 || (c2 & 0xc0) !== 0x80) bad(i);
      cp = ((c & 0x0f) << 12) | ((c1 & 0x3f) << 6) | (c2 & 0x3f);
      if (cp < 0x800 || (cp >= 0xd800 && cp <= 0xdfff)) bad(i);
      i += 3;
    } else if (c >= 0xf0 && c <= 0xf4) {
      const c1 = b.charCodeAt(i + 1),
        c2 = b.charCodeAt(i + 2),
        c3 = b.charCodeAt(i + 3);
      if ((c1 & 0xc0) !== 0x80 || (c2 & 0xc0) !== 0x80 || (c3 & 0xc0) !== 0x80) bad(i);
      cp = ((c & 0x07) << 18) | ((c1 & 0x3f) << 12) | ((c2 & 0x3f) << 6) | (c3 & 0x3f);
      if (cp < 0x10000 || cp > 0x10ffff) bad(i);
      i += 4;
    } else return bad(i);
    if (cp >= 0x10000) {
      cp -= 0x10000;
      chunk.push(0xd800 + (cp >> 10), 0xdc00 + (cp & 0x3ff));
    } else chunk.push(cp);
    if (chunk.length >= 8192) flush();
  }
  flush();
  return out.join("");
}

// XML 1.0 5th edition: NameStartChar and NameChar
const NAME_START = /[:A-Z_a-z\u00C0-\u00D6\u00D8-\u00F6\u00F8-\u02FF\u0370-\u037D\u037F-\u1FFF\u200C\u200D\u2070-\u218F\u2C00-\u2FEF\u3001-\uD7FF\uF900-\uFDCF\uFDF0-\uFFFD]|[\uD800-\uDB7F][\uDC00-\uDFFF]/y;
const NAME_REST = /(?:[:A-Z_a-z\-.0-9\u00B7\u00C0-\u00D6\u00D8-\u00F6\u00F8-\u037D\u037F-\u1FFF\u200C\u200D\u203F\u2040\u2070-\u218F\u2C00-\u2FEF\u3001-\uD7FF\uF900-\uFDCF\uFDF0-\uFFFD]|[\uD800-\uDB7F][\uDC00-\uDFFF])*/y;
// characters XML 1.0 forbids: controls but tab, LF and CR, lone surrogates, U+FFFE and U+FFFF
const BAD_CHAR = /[\u0000-\u0008\u000B\u000C\u000E-\u001F\uFFFE\uFFFF]|[\uD800-\uDBFF](?![\uDC00-\uDFFF])|(?<![\uD800-\uDBFF])[\uDC00-\uDFFF]/;
const WS_ONLY = /^[ \t\r\n]*$/;

type Frame = {
  name: string;
  tag: number; // where its start tag began
  obj: any; // the compact object, once the element has an attribute or a child
  hasAttr: boolean;
  hasChild: boolean;
  run: string; // the text since the last child
};

function setKey(o: any, k: string, v: any): void {
  Object.defineProperty(o, k, { value: v, writable: true, enumerable: true, configurable: true });
}

function addChild(o: any, name: string, v: any): void {
  if (Object.prototype.hasOwnProperty.call(o, name)) {
    const cur = o[name];
    if (Array.isArray(cur)) cur.push(v);
    else setKey(o, name, [cur, v]);
  } else setKey(o, name, v);
}

type Entity = { value: string };

class Parser {
  s: string;
  i = 0;
  entities = new Map<string, Entity>();
  attDefaults = new Map<string, [string, string][]>();
  expanded = 0;
  external = false; // the DOCTYPE names an external subset (or parameter entities): unknown entities stay as written
  standalone = false;
  constructor(s: string) {
    this.s = s;
  }

  fail(msg: string, at: number = this.i): never {
    throw new XMLError(msg, at);
  }

  skipWS(): boolean {
    const s = this.s;
    const j = this.i;
    while (this.i < s.length) {
      const c = s.charCodeAt(this.i);
      if (c === 0x20 || c === 0x09 || c === 0x0a || c === 0x0d) this.i++;
      else break;
    }
    return this.i > j;
  }

  name(): string {
    NAME_START.lastIndex = this.i;
    if (!NAME_START.test(this.s)) this.fail("Expected a name");
    const start = this.i;
    this.i = NAME_START.lastIndex;
    NAME_REST.lastIndex = this.i;
    NAME_REST.exec(this.s);
    this.i = NAME_REST.lastIndex;
    return this.s.slice(start, this.i);
  }

  checkChars(t: string, at: number): void {
    const m = BAD_CHAR.exec(t);
    if (m) this.fail("Invalid character U+" + t.charCodeAt(m.index).toString(16).toUpperCase().padStart(4, "0"), at + m.index);
  }

  // a character reference's or entity reference's replacement, `&` at this.i; attr: inside an attribute value
  reference(attr: boolean, depth: number): string {
    const s = this.s;
    const start = this.i;
    const semi = s.indexOf(";", start);
    if (semi < 0) this.fail("Unterminated reference");
    const body = s.slice(start + 1, semi);
    this.i = semi + 1;
    if (body[0] === "#") {
      const hex = body[1] === "x";
      const digits = hex ? body.slice(2) : body.slice(1);
      if (!(hex ? /^[0-9a-fA-F]+$/ : /^[0-9]+$/).test(digits)) this.fail("Invalid character reference", start);
      const cp = parseInt(digits, hex ? 16 : 10);
      if (!(cp === 9 || cp === 10 || cp === 13 || (cp >= 0x20 && cp <= 0xd7ff) || (cp >= 0xe000 && cp <= 0xfffd) || (cp >= 0x10000 && cp <= 0x10ffff)))
        this.fail("Invalid character reference", start);
      return String.fromCodePoint(cp);
    }
    switch (body) {
      case "lt":
        return "<";
      case "gt":
        return ">";
      case "amp":
        return "&";
      case "quot":
        return '"';
      case "apos":
        return "'";
    }
    if (!/^[^\s&<;]+$/.test(body)) this.fail("Invalid reference", start);
    const e = this.entities.get(body);
    if (!e) {
      if (this.external && !this.standalone) return "&" + body + ";";
      this.fail("Reference to the undeclared entity '" + body + "'", start);
    }
    if (depth >= MAX_ENTITY_DEPTH) this.fail("Entity references nest too deeply", start);
    this.expanded += e!.value.length;
    if (this.expanded > MAX_EXPANSION) this.fail("Entity expansion is too large", start);
    return this.expandText(e!.value, attr, depth + 1);
  }

  // an entity's replacement text with its own references expanded
  expandText(v: string, attr: boolean, depth: number): string {
    if (v.indexOf("&") < 0) {
      if (attr && v.indexOf("<") >= 0) this.fail("'<' in an attribute value");
      return v;
    }
    const sub = new Parser(v);
    sub.entities = this.entities;
    sub.expanded = this.expanded;
    sub.external = this.external;
    sub.standalone = this.standalone;
    let out = "";
    while (sub.i < v.length) {
      const j = v.indexOf("&", sub.i);
      if (j < 0) {
        out += v.slice(sub.i);
        break;
      }
      out += v.slice(sub.i, j);
      sub.i = j;
      out += sub.reference(attr, depth);
    }
    this.expanded = sub.expanded;
    if (attr && out.indexOf("<") >= 0 && v.indexOf("<") >= 0) this.fail("'<' in an attribute value");
    return out;
  }

  attrValue(): string {
    const s = this.s;
    const q = s[this.i];
    if (q !== '"' && q !== "'") this.fail("Expected a quoted attribute value");
    const start = this.i;
    this.i++;
    let out = "";
    for (;;) {
      if (this.i >= s.length) this.fail("Unterminated attribute value", start);
      // a run to the next delimiter
      let j = this.i;
      while (j < s.length) {
        const c = s.charCodeAt(j);
        if (c === 0x26 || c === 0x3c || c === q.charCodeAt(0)) break;
        j++;
      }
      if (j > this.i) {
        const t = s.slice(this.i, j);
        this.checkChars(t, this.i);
        out += t.replace(/\r\n|[\t\n\r]/g, " ");
        this.i = j;
      }
      if (j >= s.length) this.fail("Unterminated attribute value", start);
      const c = s[j];
      if (c === q) {
        this.i++;
        return out;
      }
      if (c === "<") this.fail("'<' in an attribute value", j);
      // c === "&"
      const refStart = this.i;
      const r = this.reference(true, 0);
      // a character reference to a whitespace character stays itself; entity text is normalized already by expandText's
      // recursion only for its own plain text, so normalize here the plain text of entity replacement
      out += s[refStart + 1] === "#" ? r : r.replace(/\r\n|[\t\n\r]/g, " ");
    }
  }

  // the prolog's pieces, up to the root element
  prolog(): void {
    const s = this.s;
    if (s.charCodeAt(0) === 0xfeff) this.i = 1;
    if (s.startsWith("<?xml", this.i) && /[ \t\r\n?]/.test(s[this.i + 5] ?? "")) {
      const end = s.indexOf("?>", this.i);
      if (end < 0) this.fail("Unterminated XML declaration");
      const decl = s.slice(this.i, end + 2);
      if (!/^<\?xml\s+version\s*=\s*("1\.[0-9]+"|'1\.[0-9]+')(\s+encoding\s*=\s*("[A-Za-z][A-Za-z0-9._-]*"|'[A-Za-z][A-Za-z0-9._-]*'))?(\s+standalone\s*=\s*("(yes|no)"|'(yes|no)'))?\s*\?>$/.test(decl))
        this.fail("Malformed XML declaration");
      this.standalone = /standalone\s*=\s*["']yes/.test(decl);
      this.i = end + 2;
    }
    let sawDoctype = false;
    for (;;) {
      this.skipWS();
      if (s.startsWith("<!--", this.i)) this.comment();
      else if (s.startsWith("<?", this.i)) this.pi();
      else if (s.startsWith("<!DOCTYPE", this.i)) {
        if (sawDoctype) this.fail("A second DOCTYPE");
        sawDoctype = true;
        this.doctype();
      } else break;
    }
  }

  comment(): void {
    const s = this.s;
    const start = this.i;
    const end = s.indexOf("-->", this.i + 4);
    if (end < 0) this.fail("Unterminated comment", start);
    const body = s.slice(this.i + 4, end);
    if (body.indexOf("--") >= 0 || body.endsWith("-")) this.fail("'--' inside a comment", start);
    this.checkChars(body, this.i + 4);
    this.i = end + 3;
  }

  pi(): void {
    const s = this.s;
    const start = this.i;
    this.i += 2;
    const target = this.name();
    if (target.toLowerCase() === "xml") this.fail("Reserved processing instruction target", start);
    const end = s.indexOf("?>", this.i);
    if (end < 0) this.fail("Unterminated processing instruction", start);
    if (end > this.i && !/[ \t\r\n]/.test(s[this.i])) this.fail("Expected whitespace after the processing instruction's target", this.i);
    this.checkChars(s.slice(this.i, end), this.i);
    this.i = end + 2;
  }

  literal(): string {
    const s = this.s;
    const q = s[this.i];
    if (q !== '"' && q !== "'") this.fail("Expected a quoted literal");
    const end = s.indexOf(q, this.i + 1);
    if (end < 0) this.fail("Unterminated literal");
    const v = s.slice(this.i + 1, end);
    this.i = end + 1;
    return v;
  }

  doctype(): void {
    const s = this.s;
    this.i += 9;
    if (!this.skipWS()) this.fail("Expected whitespace after DOCTYPE");
    this.name();
    this.skipWS();
    if (s.startsWith("SYSTEM", this.i)) {
      this.i += 6;
      this.skipWS();
      this.literal();
      this.external = true;
    } else if (s.startsWith("PUBLIC", this.i)) {
      this.i += 6;
      this.skipWS();
      this.literal();
      this.skipWS();
      this.literal();
      this.external = true;
    }
    this.skipWS();
    if (s[this.i] === "[") {
      this.i++;
      this.subset();
      this.skipWS();
    }
    if (s[this.i] !== ">") this.fail("Expected '>' to end the DOCTYPE");
    this.i++;
  }

  // the internal subset: general entities and attribute defaults kept, the rest read and ignored
  subset(): void {
    const s = this.s;
    for (;;) {
      this.skipWS();
      if (this.i >= s.length) this.fail("Unterminated DOCTYPE");
      const c = s[this.i];
      if (c === "]") {
        this.i++;
        return;
      }
      if (c === "%") {
        // a parameter entity reference: the subset may declare what the document uses
        this.external = true;
        const semi = s.indexOf(";", this.i);
        if (semi < 0) this.fail("Unterminated parameter entity reference");
        this.i = semi + 1;
        continue;
      }
      if (s.startsWith("<!--", this.i)) this.comment();
      else if (s.startsWith("<?", this.i)) this.pi();
      else if (s.startsWith("<!ENTITY", this.i)) this.entityDecl();
      else if (s.startsWith("<!ATTLIST", this.i)) this.attlist();
      else if (s.startsWith("<!ELEMENT", this.i) || s.startsWith("<!NOTATION", this.i)) this.skipDecl();
      else this.fail("Unexpected markup in the DOCTYPE");
    }
  }

  skipDecl(): void {
    const s = this.s;
    let q = "";
    for (; this.i < s.length; this.i++) {
      const c = s[this.i];
      if (q) {
        if (c === q) q = "";
      } else if (c === '"' || c === "'") q = c;
      else if (c === ">") {
        this.i++;
        return;
      }
    }
    this.fail("Unterminated declaration");
  }

  entityDecl(): void {
    const s = this.s;
    this.i += 8;
    if (!this.skipWS()) this.fail("Expected whitespace in an ENTITY declaration");
    if (s[this.i] === "%") {
      this.i++;
      this.external = true;
      this.skipDecl();
      return;
    }
    const name = this.name();
    this.skipWS();
    if (s[this.i] === '"' || s[this.i] === "'") {
      const raw = this.literal();
      // character references in the literal are expanded now, general entity references later (kept as written)
      const v = raw.replace(/&#(x[0-9a-fA-F]+|[0-9]+);/g, (_m, d) => String.fromCodePoint(d[0] === "x" ? parseInt(d.slice(1), 16) : parseInt(d, 10)));
      this.checkChars(v, this.i);
      if (!this.entities.has(name)) this.entities.set(name, { value: v });
    } else {
      // an external entity (SYSTEM or PUBLIC): never read; a reference to it stays as written
      this.external = true;
    }
    this.skipDecl();
  }

  attlist(): void {
    const s = this.s;
    this.i += 9;
    if (!this.skipWS()) this.fail("Expected whitespace in an ATTLIST declaration");
    const el = this.name();
    const list = this.attDefaults.get(el) ?? [];
    for (;;) {
      this.skipWS();
      if (s[this.i] === ">") {
        this.i++;
        break;
      }
      const an = this.name();
      this.skipWS();
      // the type: a keyword, NOTATION (...) or an enumeration (...)
      if (s[this.i] === "(") {
        const e = s.indexOf(")", this.i);
        if (e < 0) this.fail("Unterminated enumeration");
        this.i = e + 1;
      } else {
        const t = this.name();
        if (t === "NOTATION") {
          this.skipWS();
          const e = s.indexOf(")", this.i);
          if (e < 0) this.fail("Unterminated NOTATION type");
          this.i = e + 1;
        }
      }
      this.skipWS();
      if (s.startsWith("#REQUIRED", this.i)) this.i += 9;
      else if (s.startsWith("#IMPLIED", this.i)) this.i += 8;
      else {
        if (s.startsWith("#FIXED", this.i)) {
          this.i += 6;
          this.skipWS();
        }
        const save = this.i;
        const val = this.attrValueFrom(this.literalAsValue());
        void save;
        if (!list.some(([n]) => n === an)) list.push([an, val]);
      }
    }
    this.attDefaults.set(el, list);
  }

  // a default's literal text, to be normalized as an attribute value
  literalAsValue(): string {
    const q = this.s[this.i];
    const raw = this.literal();
    return q + raw + q;
  }

  attrValueFrom(lit: string): string {
    const sub = new Parser(lit);
    sub.entities = this.entities;
    sub.external = this.external;
    return sub.attrValue();
  }

  // the document's compact value
  document(): any {
    this.prolog();
    const s = this.s;
    if (s[this.i] !== "<" || !this.startsName(this.i + 1)) this.fail(this.i >= s.length ? "No root element" : "Expected the root element");
    const root = this.elements();
    // after the root element: comments, processing instructions and whitespace
    for (;;) {
      this.skipWS();
      if (this.i >= s.length) break;
      if (s.startsWith("<!--", this.i)) this.comment();
      else if (s.startsWith("<?", this.i)) this.pi();
      else this.fail("Content after the root element");
    }
    return root;
  }

  startsName(j: number): boolean {
    NAME_START.lastIndex = j;
    return NAME_START.test(this.s);
  }

  flush(f: Frame, _final: boolean): void {
    const t = f.run;
    if (t === "") return;
    f.run = "";
    // text beside child elements: its whitespace-only runs are the document's layout
    if (WS_ONLY.test(t) && f.hasChild) return;
    if (!f.obj) f.obj = {};
    const cur = Object.prototype.hasOwnProperty.call(f.obj, "#text") ? f.obj["#text"] : "";
    setKey(f.obj, "#text", cur + t);
  }

  // the root element and everything inside it, iteratively
  elements(): any {
    const s = this.s;
    const stack: Frame[] = [];
    let result: any = undefined;
    const open = (): boolean => {
      // this.i at "<" of a start tag; returns true when the element was empty-element-closed
      const tag = this.i;
      this.i++;
      const name = this.name();
      const f: Frame = { name, tag, obj: null, hasAttr: false, hasChild: false, run: "" };
      const seen = new Set<string>();
      const attrs: [string, string][] = [];
      for (;;) {
        const had = this.skipWS();
        const c = s[this.i];
        if (c === ">" || c === "/") break;
        if (this.i >= s.length) this.fail("Unterminated start tag", tag);
        if (!had) this.fail("Expected whitespace between attributes");
        const an = this.name();
        this.skipWS();
        if (s[this.i] !== "=") this.fail("Expected '=' after the attribute name '" + an + "'");
        this.i++;
        this.skipWS();
        const v = this.attrValue();
        if (seen.has(an)) this.fail("Duplicate attribute '" + an + "'", this.i);
        seen.add(an);
        attrs.push([an, v]);
      }
      const defs = this.attDefaults.get(name);
      if (defs) for (const [dn, dv] of defs) if (!seen.has(dn)) attrs.push([dn, dv]);
      if (attrs.length > 0) {
        f.obj = {};
        f.hasAttr = true;
        for (const [an, v] of attrs) setKey(f.obj, "@" + an, v);
      }
      const parent = stack[stack.length - 1];
      if (parent) {
        parent.hasChild = true;
        this.flush(parent, false);
        if (!parent.obj) parent.obj = {};
      }
      if (stack.length >= MAX_DEPTH) throw new XMLError("Nesting is too deep", tag, true);
      let empty = false;
      if (s[this.i] === "/") {
        if (s[this.i + 1] !== ">") this.fail("Expected '>' after '/'");
        this.i += 2;
        empty = true;
      } else this.i++;
      stack.push(f);
      return empty;
    };
    const close = (): void => {
      const f = stack.pop()!;
      let v: any;
      if (!f.hasChild) {
        // no child elements: one run of text
        if (f.hasAttr) {
          v = f.obj;
          if (f.run !== "") setKey(v, "#text", f.run);
        } else v = f.run;
      } else {
        this.flush(f, true);
        v = f.obj;
      }
      const parent = stack[stack.length - 1];
      if (parent) addChild(parent.obj, f.name, v);
      else {
        result = {};
        setKey(result, f.name, v);
      }
    };
    if (open()) close();
    while (stack.length > 0) {
      const f = stack[stack.length - 1];
      // character data up to the next "<" or "&"
      let j = this.i;
      const n = s.length;
      let run = "";
      for (;;) {
        let k = j;
        while (k < n) {
          const c = s.charCodeAt(k);
          if (c === 0x3c || c === 0x26) break;
          k++;
        }
        if (k > j) {
          const t = s.slice(j, k);
          this.checkChars(t, j);
          if (t.indexOf("]]>") >= 0) this.fail("']]>' in character data", j + t.indexOf("]]>"));
          run += t.indexOf("\r") >= 0 ? t.replace(/\r\n?/g, "\n") : t;
        }
        if (k >= n) {
          this.i = k;
          this.fail("Unexpected end of input: the element '" + f.name + "' is not closed", k);
        }
        if (s.charCodeAt(k) === 0x26) {
          this.i = k;
          run += this.reference(false, 0);
          j = this.i;
          continue;
        }
        this.i = k;
        break;
      }
      f.run += run;
      // at "<"
      if (s.startsWith("</", this.i)) {
        const at = this.i;
        this.i += 2;
        const nm = this.name();
        this.skipWS();
        if (s[this.i] !== ">") this.fail("Expected '>' to end the closing tag");
        if (nm !== f.name) this.fail("Expected closing tag </" + f.name + "> but found </" + nm + ">", at);
        this.i++;
        close();
      } else if (s.startsWith("<!--", this.i)) this.comment();
      else if (s.startsWith("<![CDATA[", this.i)) {
        const end = s.indexOf("]]>", this.i + 9);
        if (end < 0) this.fail("Unterminated CDATA section");
        const t = s.slice(this.i + 9, end);
        this.checkChars(t, this.i + 9);
        f.run += t.indexOf("\r") >= 0 ? t.replace(/\r\n?/g, "\n") : t;
        this.i = end + 3;
      } else if (s.startsWith("<?", this.i)) this.pi();
      else if (this.startsName(this.i + 1)) {
        if (open()) close();
      } else this.fail("Unexpected '<'");
    }
    return result;
  }
}

// the compact value of an XML document held as text
export function parseXML(text: string): any {
  return new Parser(text).document();
}

// where an error is: the 1-based line and column of offset `pos`, and the line's text
export function locate(text: string, pos: number): { line: number; column: number; lineText: string; offset: number } {
  let line = 1;
  let ls = 0;
  const lim = Math.min(pos, text.length);
  for (let j = 0; j < lim; j++) {
    const c = text.charCodeAt(j);
    if (c === 0x0a) {
      line++;
      ls = j + 1;
    } else if (c === 0x0d && text.charCodeAt(j + 1) !== 0x0a) {
      line++;
      ls = j + 1;
    }
  }
  let le = ls;
  while (le < text.length && text.charCodeAt(le) !== 0x0a && text.charCodeAt(le) !== 0x0d) le++;
  return { line, column: lim - ls + 1, lineText: text.slice(ls, le), offset: lim };
}
