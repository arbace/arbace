// YAML 1.2 (yaml.org/spec/1.2.2) read into JavaScript values with the core schema: the .yaml and .yml loader's parser on
// Arbace's Bun layer (doc/js/SPEC.md §17.2's JS11.4 loaders). Block mappings and sequences (compact forms, explicit keys),
// flow collections, plain, single- and double-quoted scalars with their folding and escapes, literal and folded block
// scalars with indentation and chomping indicators, anchors and aliases, merge keys, tags (!!str, !!int, !!float, !!bool,
// !!null, !!seq, !!map, !!binary and %TAG handles), directives and documents. A stream of one document is its value, an
// empty one null, several an array. Arbace's own, written from the specification's productions; no third-party code.

const MAX_DEPTH = 1000;

function setKey(o: any, k: string, v: any): void {
  Object.defineProperty(o, k, { value: v, writable: true, enumerable: true, configurable: true });
}

type Props = { anchor?: string; tag?: string };

const isWS = (c: string | undefined) => c === " " || c === "\t";
const isNL = (c: string | undefined) => c === "\n" || c === undefined;
const isWSNL = (c: string | undefined) => c === " " || c === "\t" || c === "\n" || c === undefined;
const isFlowInd = (c: string | undefined) => c === "," || c === "[" || c === "]" || c === "{" || c === "}";

const INT = /^[-+]?[0-9]+$/;
const OCT = /^0o[0-7]+$/;
const HEX = /^0x[0-9a-fA-F]+$/;
const FLOAT = /^[-+]?(?:\.[0-9]+|[0-9]+(?:\.[0-9]*)?)(?:[eE][-+]?[0-9]+)?$/;

// the core schema's resolution of a plain scalar
function resolvePlain(t: string): any {
  switch (t) {
    case "":
    case "~":
    case "null":
    case "Null":
    case "NULL":
      return null;
    case "true":
    case "True":
    case "TRUE":
      return true;
    case "false":
    case "False":
    case "FALSE":
      return false;
    case ".inf":
    case ".Inf":
    case ".INF":
    case "+.inf":
    case "+.Inf":
    case "+.INF":
      return Infinity;
    case "-.inf":
    case "-.Inf":
    case "-.INF":
      return -Infinity;
    case ".nan":
    case ".NaN":
    case ".NAN":
      return NaN;
  }
  const c = t.charCodeAt(0);
  if (!(c === 0x2b || c === 0x2d || c === 0x2e || (c >= 0x30 && c <= 0x39))) return t;
  if (INT.test(t)) return Number(t);
  if (OCT.test(t)) return parseInt(t.slice(2), 8);
  if (HEX.test(t)) return parseInt(t.slice(2), 16);
  if (FLOAT.test(t)) return Number(t);
  return t;
}

class Parser {
  s: string;
  i = 0;
  anchors = new Map<string, any>();
  handles = new Map<string, string>();
  depth = 0;

  constructor(s: string) {
    this.s = s;
  }

  fail(msg: string, at: number = this.i): never {
    let line = 1,
      col = 1;
    for (let j = 0; j < at && j < this.s.length; j++) {
      if (this.s[j] === "\n") {
        line++;
        col = 1;
      } else col++;
    }
    throw new SyntaxError("YAML Parse error: " + msg + " (line " + line + ", column " + col + ")");
  }

  ch(o = 0): string | undefined {
    return this.s[this.i + o];
  }

  col(at: number = this.i): number {
    return at - (this.s.lastIndexOf("\n", at - 1) + 1);
  }

  // skip blanks and an end-of-line comment on this line (not the newline)
  skipInline(): void {
    const s = this.s;
    while (isWS(s[this.i])) this.i++;
    if (s[this.i] === "#" && (this.i === 0 || isWSNL(s[this.i - 1]))) while (!isNL(s[this.i])) this.i++;
  }

  // skip blanks, comments and line breaks to the next token; whether a line break was crossed
  skipSep(): boolean {
    let nl = false;
    for (;;) {
      this.skipInline();
      if (this.s[this.i] === "\n") {
        this.i++;
        nl = true;
        continue;
      }
      return nl;
    }
  }

  atDocMarker(at: number = this.i): boolean {
    const s = this.s;
    if (this.col(at) !== 0) return false;
    const m = s.substr(at, 3);
    return (m === "---" || m === "...") && isWSNL(s[at + 3]);
  }

  // ---- the stream -------------------------------------------------------------------------------------------------

  stream(): any {
    const docs: any[] = [];
    let first = true;
    this.skipSep();
    for (;;) {
      this.skipSep();
      // directives
      let sawDirective = false;
      while (this.ch() === "%" && this.col() === 0) {
        sawDirective = true;
        const end = this.s.indexOf("\n", this.i);
        const line = this.s.slice(this.i, end < 0 ? this.s.length : end).replace(/\s+#.*$/, "");
        const parts = line.split(/[ \t]+/);
        if (parts[0] === "%TAG" && parts.length >= 3) this.handles.set(parts[1], parts[2]);
        else if (parts[0] === "%YAML") {
          if (!/^[0-9]+\.[0-9]+$/.test(parts[1] ?? "")) this.fail("Bad %YAML directive");
        }
        this.i = end < 0 ? this.s.length : end + 1;
        this.skipSep();
      }
      if (this.i >= this.s.length) {
        if (sawDirective) this.fail("A directive needs a document");
        break;
      }
      let explicit = false;
      if (this.atDocMarker() && this.s.startsWith("---", this.i)) {
        explicit = true;
        this.i += 3;
      } else if (sawDirective) this.fail("Expected '---' after a directive");
      else if (this.atDocMarker()) {
        // "..." with no document before it
        this.i += 3;
        this.skipInline();
        continue;
      }
      this.anchors = new Map();
      const v = this.node(-1, true, explicit);
      docs.push(v);
      first = false;
      this.skipSep();
      if (this.i >= this.s.length) break;
      if (this.atDocMarker()) {
        if (this.s.startsWith("...", this.i)) {
          this.i += 3;
          this.skipInline();
          if (!isNL(this.ch())) this.fail("Unexpected content after '...'");
          this.handles = new Map();
        }
        continue;
      }
      this.fail("Unexpected content");
    }
    void first;
    if (docs.length === 0) return null;
    return docs.length === 1 ? docs[0] : docs;
  }

  // ---- properties -------------------------------------------------------------------------------------------------

  tagText(): string {
    const s = this.s;
    const start = this.i;
    if (s[this.i + 1] === "<") {
      const e = s.indexOf(">", this.i);
      if (e < 0) this.fail("Unterminated verbatim tag");
      this.i = e + 1;
      return s.slice(start + 2, e);
    }
    let j = this.i + 1;
    while (j < s.length && !isWSNL(s[j]) && !isFlowInd(s[j])) j++;
    const raw = s.slice(start, j);
    this.i = j;
    const m = /^(!(?:[0-9A-Za-z-]*!)?)(.*)$/.exec(raw)!;
    let handle = m[1];
    let suffix = m[2];
    if (handle === "!" && suffix === "") return "!";
    if (!raw.includes("!", 1)) {
      handle = "!";
      suffix = raw.slice(1);
    }
    let prefix = this.handles.get(handle);
    if (prefix === undefined) {
      if (handle === "!!") prefix = "tag:yaml.org,2002:";
      else if (handle === "!") prefix = "!";
      else this.fail("Undeclared tag handle " + handle, start);
    }
    try {
      suffix = decodeURIComponent(suffix);
    } catch {}
    return prefix + suffix;
  }

  // anchors and tags before a node, whitespace and (when the node moves to a later line) line breaks after them
  props(): Props {
    const p: Props = {};
    for (;;) {
      const c = this.ch();
      if (c === "&") {
        if (p.anchor !== undefined) this.fail("Two anchors on a node");
        const st = this.i + 1;
        let j = st;
        while (j < this.s.length && !isWSNL(this.s[j]) && !isFlowInd(this.s[j])) j++;
        if (j === st) this.fail("An anchor needs a name");
        p.anchor = this.s.slice(st, j);
        this.i = j;
      } else if (c === "!") {
        if (p.tag !== undefined) this.fail("Two tags on a node");
        p.tag = this.tagText();
      } else return p;
      this.skipInline();
    }
  }

  // ---- values -----------------------------------------------------------------------------------------------------

  apply(p: Props, kind: "scalar" | "seq" | "map", v: any, plain: boolean, text?: string): any {
    let out = kind === "scalar" && !plain && v === undefined ? text : v;
    const tag = p.tag;
    if (tag !== undefined) {
      switch (tag) {
        case "tag:yaml.org,2002:str":
          if (kind === "scalar") out = text ?? String(v ?? "");
          break;
        case "!":
          if (kind === "scalar") out = text ?? String(v ?? "");
          break;
        case "tag:yaml.org,2002:int": {
          const t = text ?? "";
          if (INT.test(t)) out = Number(t);
          else if (OCT.test(t)) out = parseInt(t.slice(2), 8);
          else if (HEX.test(t)) out = parseInt(t.slice(2), 16);
          else this.fail("Not an !!int: " + JSON.stringify(t));
          break;
        }
        case "tag:yaml.org,2002:float": {
          const r = resolvePlain(text ?? "");
          if (typeof r !== "number") {
            this.fail("Not a !!float: " + JSON.stringify(text));
          }
          out = r;
          break;
        }
        case "tag:yaml.org,2002:bool": {
          const r = resolvePlain(text ?? "");
          if (typeof r !== "boolean") this.fail("Not a !!bool: " + JSON.stringify(text));
          out = r;
          break;
        }
        case "tag:yaml.org,2002:null":
          out = null;
          break;
        case "tag:yaml.org,2002:binary": {
          const t = (text ?? "").replace(/\s+/g, "");
          const bin = atob(t);
          const u = new Uint8Array(bin.length);
          for (let k = 0; k < bin.length; k++) u[k] = bin.charCodeAt(k);
          out = u;
          break;
        }
        default:
          break;
      }
    }
    void plain;
    if (p.anchor !== undefined) this.anchors.set(p.anchor, out);
    return out;
  }

  alias(): any {
    const st = this.i + 1;
    let j = st;
    while (j < this.s.length && !isWSNL(this.s[j]) && !isFlowInd(this.s[j])) j++;
    const name = this.s.slice(st, j);
    if (name === "") this.fail("An alias needs a name");
    if (!this.anchors.has(name)) this.fail("Unknown anchor '" + name + "'");
    this.i = j;
    return this.anchors.get(name);
  }

  // Is the flow/scalar/alias key at this position followed by ":" (an implicit key)? Parses the key.
  // A block node whose indentation must exceed `parent` ... returns the node's value.
  //   parent: the parent block's indentation (-1 at the top); seqOk: a "-" sequence may sit at the parent's own indentation
  //   (a mapping's value); inlineStart: the node starts on the line of its parent's indicator
  node(parent: number, seqOk: boolean, inlineStart: boolean, afterKey = false): any {
    if (++this.depth > MAX_DEPTH) throw new RangeError("YAML Parse error: nesting is too deep");
    try {
      return this.node1(parent, seqOk, inlineStart, afterKey);
    } finally {
      this.depth--;
    }
  }

  empty(p: Props): any {
    return this.apply(p, "scalar", p.tag === "tag:yaml.org,2002:str" ? "" : null, true, "");
  }

  node1(parent: number, seqOk: boolean, inlineStart: boolean, afterKey: boolean): any {
    const s = this.s;
    let nl = false;
    this.skipInline();
    if (s[this.i] === "\n") {
      this.skipSep();
      nl = true;
    }
    let p: Props = {};
    let sameLineProps = false;
    const startCol = this.col();
    if (s[this.i] === "&" || s[this.i] === "!") {
      p = this.props();
      if (s[this.i] === "\n" || s[this.i] === "#" || this.i >= s.length) {
        if (this.skipSep()) nl = true;
        else sameLineProps = false;
      } else sameLineProps = true;
    }
    if (this.i >= s.length || this.atDocMarker()) return this.empty(p);
    const c0 = sameLineProps ? startCol : this.col();
    if (nl) {
      if (c0 < parent + 1) {
        // may be a sequence at the parent's own indentation
        if (!(seqOk && c0 === parent && s[this.i] === "-" && isWSNL(s[this.i + 1]))) return this.empty(p);
      }
    }
    const c = s[this.i];
    if (c === "-" && isWSNL(s[this.i + 1])) {
      if (!nl && !inlineStart && parent >= 0) this.fail("A block sequence cannot start on a mapping key's line");
      return this.apply(p, "seq", this.blockSeq(c0), false);
    }
    if (c === "?" && isWSNL(s[this.i + 1])) return this.apply(p, "map", this.blockMap(c0, undefined), false);
    if (c === "|" || c === ">") {
      const bt = this.blockScalar(parent);
      return this.apply(p, "scalar", bt, false, bt);
    }
    // a flow node, a quoted scalar, an alias or a plain scalar: maybe an implicit key
    const start = this.i;
    const startLine = start;
    const keyProps: Props = sameLineProps ? p : {};
    let keyHolder: any;
    let isPlainKey = false;
    let kv: any;
    let ktext: string | undefined;
    if (c === "*") {
      kv = this.alias();
      ktext = undefined;
    } else if (c === "[" || c === "{") {
      kv = this.flowNode();
    } else if (c === '"' || c === "'") {
      ktext = this.quoted(c);
      kv = ktext;
    } else {
      isPlainKey = true;
      ktext = this.plainLine(false);
      if (ktext === "" && (c === "#" || c === ":")) {
        // a plain scalar can't start with these
      }
    }
    this.skipInline();
    if (s[this.i] === ":" && isWSNL(s[this.i + 1]) && this.sameLine(startLine, this.i)) {
      if (afterKey && !nl) this.fail("A mapping cannot start on its key's line");
      // an implicit key: a block mapping at the key's column
      const key = isPlainKey ? this.apply(keyProps, "scalar", resolvePlain(ktext!), true, ktext) : this.keyValue(c, kv, ktext);
      keyHolder = { key, plainText: isPlainKey ? ktext : undefined, quoted: !isPlainKey && (c === '"' || c === "'") };
      return this.apply(sameLineProps ? {} : p, "map", this.blockMap(c0, keyHolder), false);
    }
    // not a key: the scalar or collection itself
    if (isPlainKey) {
      // a plain scalar may continue on following lines (indented more than the parent)
      this.i = start;
      const text = this.plainMulti(parent);
      return this.apply(p, "scalar", resolvePlain(text), true, text);
    }
    if (c === "*") return kv;
    if (c === "[" || c === "{") return this.apply(p, c === "[" ? "seq" : "map", kv, false);
    return this.apply(p, "scalar", ktext, false, ktext);
  }

  keyValue(c: string, kv: any, ktext: string | undefined): any {
    if (c === '"' || c === "'") return kv;
    return kv;
  }

  sameLine(a: number, b: number): boolean {
    return this.s.indexOf("\n", a) < 0 || this.s.indexOf("\n", a) >= b;
  }

  // ---- block collections ------------------------------------------------------------------------------------------

  blockSeq(col: number): any[] {
    const out: any[] = [];
    for (;;) {
      // at "-"
      this.i++;
      out.push(this.node(col, false, true));
      this.skipSep();
      if (this.i >= this.s.length || this.atDocMarker()) break;
      const c = this.col();
      if (c === col && this.ch() === "-" && isWSNL(this.ch(1))) continue;
      if (c > col) this.fail("Bad indentation of a sequence entry");
      break;
    }
    return out;
  }

  blockMap(col: number, first: { key: any; plainText?: string; quoted: boolean } | undefined): any {
    const m: any = {};
    const merges: any[] = [];
    let pending = first;
    for (;;) {
      let key: any;
      let isMerge = false;
      let explicitValue = false;
      if (pending) {
        key = pending.key;
        isMerge = pending.plainText === "<<" && !pending.quoted;
        pending = undefined;
        // at ":"
        this.i++;
      } else {
        if (this.ch() === "?" && isWSNL(this.ch(1))) {
          this.i++;
          key = this.node(col, false, true);
          this.skipSep();
          explicitValue = true;
          if (this.col() === col && this.ch() === ":" && isWSNL(this.ch(1))) this.i++;
          else {
            // a key with no value
            this.addEntry(m, key, null, false, merges);
            if (!this.nextKey(col)) break;
            continue;
          }
        } else {
          const props = this.props();
          const c = this.ch();
          let kt: string | undefined;
          if (c === "*") {
            key = this.alias();
          } else if (c === "[" || c === "{") key = this.flowNode();
          else if (c === '"' || c === "'") key = this.quoted(c);
          else {
            kt = this.plainLine(false);
            isMerge = kt === "<<";
            key = this.apply(props, "scalar", resolvePlain(kt), true, kt);
            void kt;
          }
          if (c === "*" || c === "[" || c === "{" || c === '"' || c === "'") key = this.apply(props, "scalar", key, false, typeof key === "string" ? key : undefined);
          this.skipInline();
          if (this.ch() !== ":" || !isWSNL(this.ch(1))) this.fail("Expected ':' after a mapping key");
          this.i++;
        }
      }
      void explicitValue;
      const val = this.node(col, true, true, true);
      this.addEntry(m, key, val, isMerge, merges);
      if (!this.nextKey(col)) break;
    }
    return m;
  }

  // after an entry: is another key at this column? (leaves the position at it)
  nextKey(col: number): boolean {
    this.skipSep();
    if (this.i >= this.s.length || this.atDocMarker()) return false;
    const c = this.col();
    if (c === col) {
      if (this.ch() === "-" && isWSNL(this.ch(1))) return false;
      return true;
    }
    if (c > col) this.fail("Bad indentation of a mapping entry");
    return false;
  }

  addEntry(m: any, key: any, val: any, isMerge: boolean, merges: any[]): void {
    if (isMerge && val !== null && typeof val === "object") {
      const srcs = Array.isArray(val) ? val : [val];
      let ok = true;
      for (const x of srcs) if (x === null || typeof x !== "object" || Array.isArray(x)) ok = false;
      if (ok) {
        for (const x of srcs) {
          for (const k of Object.keys(x)) if (!Object.prototype.hasOwnProperty.call(m, k)) setKey(m, k, x[k]);
        }
        merges.push(val);
        return;
      }
    }
    setKey(m, this.keyString(key), val);
  }

  keyString(k: any): string {
    if (typeof k === "string") return k;
    if (k === null) return "null";
    if (typeof k === "object") {
      try {
        return Array.isArray(k) ? k.map((x) => this.keyString(x)).join(",") : "[object Object]";
      } catch {
        return "[object Object]";
      }
    }
    return String(k);
  }

  // ---- flow collections -------------------------------------------------------------------------------------------

  // skip blanks, comments and line breaks inside a flow collection
  flowSkip(): void {
    this.skipSep();
  }

  flowNode(): any {
    if (++this.depth > MAX_DEPTH) throw new RangeError("YAML Parse error: nesting is too deep");
    try {
      return this.flowNode1();
    } finally {
      this.depth--;
    }
  }

  flowNode1(): any {
    const s = this.s;
    const open = s[this.i];
    const close = open === "[" ? "]" : "}";
    const at = this.i;
    this.i++;
    const seq: any[] = [];
    const map: any = {};
    const merges: any[] = [];
    for (;;) {
      this.flowSkip();
      if (this.i >= s.length) this.fail("Unterminated flow collection", at);
      if (s[this.i] === close) {
        this.i++;
        break;
      }
      if (s[this.i] === ",") this.fail("Unexpected ','");
      // one entry
      let explicit = false;
      if (s[this.i] === "?" && isWSNL(s[this.i + 1])) {
        explicit = true;
        this.i++;
        this.flowSkip();
      }
      let key: any = undefined;
      let hasKey = false;
      let isMerge = false;
      if (!(s[this.i] === ":" && (isWSNL(s[this.i + 1]) || isFlowInd(s[this.i + 1])))) {
        const r = this.flowEntryNode();
        key = r.v;
        isMerge = r.merge;
        hasKey = true;
      } else {
        key = null;
        hasKey = true;
      }
      this.flowSkip();
      let val: any = undefined;
      let hasVal = false;
      if (s[this.i] === ":" && (isWSNL(s[this.i + 1]) || isFlowInd(s[this.i + 1]) || this.adjacentOk(key))) {
        this.i++;
        this.flowSkip();
        if (s[this.i] === "," || s[this.i] === close) val = null;
        else val = this.flowEntryNode().v;
        hasVal = true;
      }
      if (open === "[") {
        if (hasVal || explicit) {
          const one: any = {};
          setKey(one, this.keyString(key), hasVal ? val : null);
          seq.push(one);
        } else seq.push(key);
      } else this.addEntry(map, key, hasVal ? val : null, isMerge, merges);
      void hasKey;
      this.flowSkip();
      if (s[this.i] === ",") {
        this.i++;
        continue;
      }
      if (s[this.i] === close) {
        this.i++;
        break;
      }
      this.fail("Expected ',' or '" + close + "' in a flow collection");
    }
    return open === "[" ? seq : map;
  }

  // after a quoted or flow key JSON-style ("a":1) no space is needed
  adjacentOk(key: any): boolean {
    return typeof key === "object" && key !== null ? true : this.lastWasQuoted;
  }
  lastWasQuoted = false;

  flowEntryNode(): { v: any; merge: boolean } {
    const s = this.s;
    this.lastWasQuoted = false;
    const p = this.props();
    this.flowSkip();
    const c = s[this.i];
    if (c === "*") return { v: this.alias(), merge: false };
    if (c === "[" || c === "{") return { v: this.apply(p, c === "[" ? "seq" : "map", this.flowNode(), false), merge: false };
    if (c === '"' || c === "'") {
      const t = this.quoted(c);
      this.lastWasQuoted = true;
      return { v: this.apply(p, "scalar", t, false, t), merge: false };
    }
    if (c === "," || c === "]" || c === "}" || (c === ":" && isWSNL(s[this.i + 1]))) return { v: this.empty(p), merge: false };
    const t = this.plainFlow();
    return { v: this.apply(p, "scalar", resolvePlain(t), true, t), merge: t === "<<" };
  }

  // ---- scalars ----------------------------------------------------------------------------------------------------

  // a plain scalar's first line in the block context: up to ": ", " #" or the line's end
  plainLine(flow: boolean): string {
    const s = this.s;
    const start = this.i;
    const c = s[start];
    if (c === undefined) return "";
    if ((c === "-" || c === "?" || c === ":") && isWSNL(s[start + 1])) this.fail("Unexpected '" + c + "'");
    if ("#,[]{}&*!|>'\"%@`".includes(c) && !(flow === false && (c === "," || c === "[" || c === "]" || c === "{" || c === "}" ? false : false))) {
      if (c === "#" || c === "%" || c === "@" || c === "`" || c === "," || c === "[" || c === "]" || c === "{" || c === "}")
        this.fail("Unexpected '" + c + "'");
    }
    let j = start;
    for (;;) {
      const d = s[j];
      if (d === undefined || d === "\n") break;
      if (d === ":" && isWSNL(s[j + 1])) break;
      if (d === "#" && j > start && isWS(s[j - 1])) break;
      j++;
    }
    this.i = j;
    return s.slice(start, j).replace(/[ \t]+$/, "");
  }

  // a plain scalar inside a flow collection (may span lines)
  plainFlow(): string {
    const c = this.s[this.i];
    if ((c === "-" || c === "?" || c === ":") && isWSNL(this.s[this.i + 1])) this.fail("Unexpected '" + c + "'");
    return this.plainFlowRest();
  }

  // the rest of a multi-line flow plain scalar after its separator
  plainFlowRest(): string {
    const s = this.s;
    let out = "";
    for (;;) {
      const start = this.i;
      let j = start;
      for (;;) {
        const d = s[j];
        if (d === undefined || d === "\n" || isFlowInd(d)) break;
        if (d === ":" && (isWSNL(s[j + 1]) || isFlowInd(s[j + 1]))) break;
        if (d === "#" && j > start && isWS(s[j - 1])) break;
        j++;
      }
      out += s.slice(start, j).replace(/[ \t]+$/, "");
      this.i = j;
      if (s[j] === undefined || isFlowInd(s[j]) || s[j] === ":" || s[j] === "#") return out;
      let k = j;
      while (isWS(s[k])) k++;
      if (s[k] !== "\n") return out;
      let m = k;
      let breaks = 0;
      for (;;) {
        m++;
        let n = m;
        while (isWS(s[n])) n++;
        if (s[n] === "\n") {
          breaks++;
          m = n;
          continue;
        }
        if (s[n] === "#" || n >= s.length || isFlowInd(s[n]) || (s[n] === ":" && (isWSNL(s[n + 1]) || isFlowInd(s[n + 1])))) return out;
        if (this.atDocMarker(n)) return out;
        this.i = n;
        out += breaks === 0 ? " " : "\n".repeat(breaks);
        break;
      }
    }
  }

  // a plain scalar in the block context, continuing on lines indented more than `parent`
  plainMulti(parent: number): string {
    const s = this.s;
    let out = this.plainLine(false);
    for (;;) {
      // the line ended (at "\n", ": " or " #")
      let j = this.i;
      while (isWS(s[j])) j++;
      if (s[j] === "#" || s[j] === ":" || j >= s.length) return out;
      if (s[j] !== "\n") return out;
      let m = j;
      let breaks = 0;
      let found = -1;
      for (;;) {
        m++;
        let n = m;
        while (isWS(s[n])) n++;
        if (s[n] === "\n") {
          breaks++;
          m = n;
          continue;
        }
        found = n;
        break;
      }
      if (found >= s.length || s[found] === "#") return out;
      if (this.col(found) <= parent) return out;
      if (this.atDocMarker(found)) return out;
      // an indented line that is a key or a sequence entry ends the scalar (it would be a mapping line) only when it holds ": "
      this.i = found;
      const save = found;
      const line = this.plainLine(false);
      const after = this.i;
      // "a: b" on a continuation line is an error in YAML; treat the whole line as text up to a ": " check
      if (s[after] === ":" && isWSNL(s[after + 1])) this.fail("A mapping key where a plain scalar continues", save);
      out += breaks === 0 ? " " : "\n".repeat(breaks);
      out += line;
    }
  }

  quoted(q: string): string {
    const s = this.s;
    const at = this.i;
    this.i++;
    let out = "";
    // a line's pieces: text accumulates; line breaks fold
    for (;;) {
      if (this.i >= s.length) this.fail("Unterminated quoted scalar", at);
      const c = s[this.i];
      if (c === q) {
        if (q === "'" && s[this.i + 1] === "'") {
          out += "'";
          this.i += 2;
          continue;
        }
        this.i++;
        return out;
      }
      if (c === "\\" && q === '"') {
        this.i++;
        const e = s[this.i];
        this.i++;
        switch (e) {
          case "0":
            out += "\0";
            break;
          case "a":
            out += "\x07";
            break;
          case "b":
            out += "\b";
            break;
          case "t":
          case "\t":
            out += "\t";
            break;
          case "n":
            out += "\n";
            break;
          case "v":
            out += "\v";
            break;
          case "f":
            out += "\f";
            break;
          case "r":
            out += "\r";
            break;
          case "e":
            out += "\x1b";
            break;
          case " ":
            out += " ";
            break;
          case '"':
            out += '"';
            break;
          case "/":
            out += "/";
            break;
          case "\\":
            out += "\\";
            break;
          case "N":
            out += "\u0085";
            break;
          case "_":
            out += "\u00a0";
            break;
          case "L":
            out += "\u2028";
            break;
          case "P":
            out += "\u2029";
            break;
          case "x":
          case "u":
          case "U": {
            const n = e === "x" ? 2 : e === "u" ? 4 : 8;
            const h = s.slice(this.i, this.i + n);
            if (h.length !== n || !/^[0-9a-fA-F]+$/.test(h)) this.fail("Invalid escape sequence", this.i - 2);
            const cp = parseInt(h, 16);
            if (cp > 0x10ffff) this.fail("Invalid escape sequence", this.i - 2);
            out += String.fromCodePoint(cp);
            this.i += n;
            break;
          }
          case "\n": {
            // an escaped line break: joined with no space; leading blanks of the next line dropped
            while (isWS(s[this.i])) this.i++;
            break;
          }
          default:
            this.fail("Invalid escape sequence", this.i - 2);
        }
        continue;
      }
      if (c === "\n" || isWS(c)) {
        // blanks then maybe a line break: trailing blanks drop, the break folds
        let j = this.i;
        while (isWS(s[j])) j++;
        if (s[j] === "\n") {
          let breaks = 0;
          let m = j;
          for (;;) {
            m++;
            let n = m;
            while (isWS(s[n])) n++;
            if (s[n] === "\n") {
              breaks++;
              m = n;
              continue;
            }
            m = n;
            break;
          }
          if (this.atDocMarker(m - this.col(m))) this.fail("Unterminated quoted scalar", at);
          out += breaks === 0 ? " " : "\n".repeat(breaks);
          this.i = m;
          continue;
        }
        out += s.slice(this.i, j);
        this.i = j;
        continue;
      }
      out += c;
      this.i++;
    }
  }

  blockScalar(parent: number): string {
    const s = this.s;
    const style = s[this.i];
    this.i++;
    let chomp: "clip" | "strip" | "keep" = "clip";
    let explicit = 0;
    for (let k = 0; k < 2; k++) {
      const c = s[this.i];
      if (c === "+" || c === "-") {
        chomp = c === "+" ? "keep" : "strip";
        this.i++;
      } else if (c !== undefined && c >= "1" && c <= "9") {
        explicit = c.charCodeAt(0) - 48;
        this.i++;
      }
    }
    this.skipInline();
    if (!isNL(s[this.i])) this.fail("Unexpected content after a block scalar header");
    if (s[this.i] === "\n") this.i++;
    const base = parent < 0 ? 0 : parent + 1;
    let indent = explicit > 0 ? (parent < 0 ? 0 : parent) + explicit : -1;
    if (explicit > 0 && parent < 0) indent = explicit;
    // content lines
    const lines: string[] = [];
    let pos = this.i;
    // auto-detect from the first non-empty line
    if (indent < 0) {
      let q = pos;
      let max = 0;
      for (;;) {
        let n = q;
        while (s[n] === " ") n++;
        if (n >= s.length) break;
        if (s[n] === "\n") {
          max = Math.max(max, n - q);
          q = n + 1;
          continue;
        }
        indent = n - q;
        if (indent < base) indent = -2;
        break;
      }
      if (indent === -1) indent = Math.max(max, base);
      if (indent === -2) indent = base;
    }
    for (;;) {
      if (pos >= s.length) break;
      let n = pos;
      while (s[n] === " " && n - pos < indent) n++;
      if (s[n] === "\n" || n >= s.length) {
        // a blank (or short) line
        if (n - pos < indent || s[n] === "\n" || n >= s.length) {
          if (n >= s.length && n === pos) break;
          lines.push("");
          pos = n + 1;
          if (n >= s.length) break;
          continue;
        }
      }
      if (n - pos < indent) break;
      if (this.atDocMarker(pos)) break;
      let e = s.indexOf("\n", n);
      if (e < 0) e = s.length;
      lines.push(s.slice(pos + indent, e));
      pos = e + 1;
    }
    if (pos > s.length) pos = s.length;
    this.i = pos;
    // trailing blank lines
    let trailing = 0;
    while (lines.length > 0 && lines[lines.length - 1] === "") {
      lines.pop();
      trailing++;
    }
    let text: string;
    if (style === "|") text = lines.join("\n");
    else {
      // folding: a line break between two non-indented lines is a space; breaks around more-indented lines stay
      text = "";
      let prevMore = false;
      let started = false;
      let pendingBlank = 0;
      for (const ln of lines) {
        if (ln === "") {
          pendingBlank++;
          continue;
        }
        const more = ln[0] === " " || ln[0] === "\t";
        if (!started) {
          text = "\n".repeat(pendingBlank) + ln;
          started = true;
        } else if (more || prevMore) text += "\n".repeat(pendingBlank + 1) + ln;
        else text += (pendingBlank === 0 ? " " : "\n".repeat(pendingBlank)) + ln;
        pendingBlank = 0;
        prevMore = more;
      }
    }
    if (lines.length === 0) return chomp === "keep" ? "\n".repeat(trailing) : "";
    if (chomp === "strip") return text;
    if (chomp === "clip") return text + "\n";
    return text + "\n" + "\n".repeat(trailing);
  }
}

export function parseYAML(src: string): any {
  let t = src.charCodeAt(0) === 0xfeff ? src.slice(1) : src;
  if (t.indexOf("\r") >= 0) t = t.replace(/\r\n?/g, "\n");
  return new Parser(t).stream();
}
