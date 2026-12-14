// the parser and the serializer below follow Node's lib/internal/mime.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
/*
 * Copyright Joyent, Inc. and other Node contributors.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 * NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
// util.MIMEType and util.MIMEParams (util.md's "Class: util.MIMEType", "Class: util.MIMEParams"): the MIME Sniffing standard's
// parser and serializer (https://mimesniff.spec.whatwg.org/#parsing-a-mime-type) over HTTP tokens and quoted strings.
import { nodeError } from "arbace:layer/internal/errors";
import { checkAllocation } from "arbace:layer/internal/errors";

const NOT_TOKEN = /[^!#$%&'*+\-.^_`|~A-Za-z0-9]/;
const NOT_QUOTED = /[^\t\u0020-~\u0080-\u00FF]/;

function invalidSyntax(production: string, str: string, index?: number): any {
  return nodeError(
    TypeError,
    "ERR_INVALID_MIME_SYNTAX",
    "The MIME syntax for a " + production + ' in "' + str + '" is invalid' + (index !== undefined && index !== -1 ? " at " + index : ""),
  );
}

function invalidReceiver(): any {
  return nodeError(TypeError, "ERR_INVALID_THIS", "Invalid receiver: value of \"this\" is not a MIME object");
}

const isWS = (c: string): boolean => c === "\r" || c === "\n" || c === "\t" || c === " ";

function lower(s: string): string {
  return /[A-Z]/.test(s) ? s.replace(/[A-Z]+/g, (m) => m.toLowerCase()) : s;
}

function quote(value: string): string {
  if (value.length === 0) return '""';
  if (!NOT_TOKEN.test(value)) return value;
  checkAllocation(value.length * 2 + 2);
  return '"' + value.replace(/(["\\])/g, "\\$1") + '"';
}

const dataOf = new WeakMap<object, Map<string, string>>();
const partsOf = new WeakMap<object, { type: string; subtype: string; params: any }>();

function paramsData(p: any): Map<string, string> {
  const d = p !== null && typeof p === "object" ? dataOf.get(p) : undefined;
  if (d === undefined) throw invalidReceiver();
  return d;
}
function partsData(m: any): { type: string; subtype: string; params: any } {
  const d = m !== null && typeof m === "object" ? partsOf.get(m) : undefined;
  if (d === undefined) throw invalidReceiver();
  return d;
}

export class MIMEParams {
  constructor() {
    dataOf.set(this, new Map());
  }
  delete(name: any): void {
    paramsData(this).delete(String(name));
  }
  get(name: any): string | null {
    const d = paramsData(this);
    name = String(name);
    return d.has(name) ? (d.get(name) as string) : null;
  }
  has(name: any): boolean {
    return paramsData(this).has(String(name));
  }
  set(name: any, value: any): void {
    const d = paramsData(this);
    name = String(name);
    value = String(value);
    const bad = name.search(NOT_TOKEN);
    if (name.length === 0 || bad !== -1) throw invalidSyntax("parameter name", name, bad);
    const badValue = value.search(NOT_QUOTED);
    if (badValue !== -1) throw invalidSyntax("parameter value", value, badValue);
    d.set(name, value);
  }
  *entries(): IterableIterator<[string, string]> {
    yield* paramsData(this).entries();
  }
  *keys(): IterableIterator<string> {
    yield* paramsData(this).keys();
  }
  *values(): IterableIterator<string> {
    yield* paramsData(this).values();
  }
  toString(): string {
    const d = paramsData(this);
    const parts: string[] = [];
    let total = 0;
    for (const [k, v] of d) {
      const q = quote(v);
      total += k.length + q.length + 2;
      checkAllocation(total);
      parts.push(k + "=" + q);
    }
    return parts.join(";");
  }
  toJSON(): string {
    return this.toString();
  }
  [Symbol.iterator](): IterableIterator<[string, string]> {
    return this.entries();
  }
}
Object.defineProperty(MIMEParams.prototype, Symbol.toStringTag, { value: "MIMEParams", configurable: true });

export class MIMEType {
  constructor(input: any) {
    const str = String(input);
    let pos = 0;
    while (pos < str.length && isWS(str[pos])) pos++;
    const slash = str.indexOf("/", pos);
    const typeText = slash === -1 ? str.slice(pos) : str.slice(pos, slash);
    const badType = typeText.search(NOT_TOKEN);
    if (typeText === "" || badType !== -1 || slash === -1) throw invalidSyntax("type", str, badType);
    pos = slash + 1;
    const semi = str.indexOf(";", pos);
    const rawSub = semi === -1 ? str.slice(pos) : str.slice(pos, semi);
    pos += rawSub.length;
    if (semi !== -1) pos += 1;
    let end = rawSub.length;
    while (end > 0 && isWS(rawSub[end - 1])) end--;
    const subText = rawSub.slice(0, end);
    const badSub = subText.search(NOT_TOKEN);
    if (subText === "" || badSub !== -1) throw invalidSyntax("subtype", str, badSub);
    const params = new MIMEParams();
    const d = dataOf.get(params) as Map<string, string>;
    partsOf.set(this, { type: lower(typeText), subtype: lower(subText), params });
    while (pos < str.length) {
      while (pos < str.length && isWS(str[pos])) pos++;
      const start = pos;
      while (pos < str.length && str[pos] !== ";" && str[pos] !== "=") pos++;
      const name = lower(str.slice(start, pos));
      if (pos >= str.length) break;
      if (str[pos] === ";") {
        pos++;
        continue;
      }
      pos++; // '='
      let value = "";
      if (str[pos] === '"') {
        pos++;
        let closed = false;
        while (pos < str.length) {
          const c = str[pos++];
          if (c === "\\") {
            if (pos < str.length) value += str[pos++];
            else value += c;
          } else if (c === '"') {
            closed = true;
            break;
          } else value += c;
        }
        void closed;
        const next = str.indexOf(";", pos);
        pos = next === -1 ? str.length : next + 1;
      } else {
        const next = str.indexOf(";", pos);
        const raw = next === -1 ? str.slice(pos) : str.slice(pos, next);
        pos = next === -1 ? str.length : next + 1;
        let e = raw.length;
        while (e > 0 && isWS(raw[e - 1])) e--;
        value = raw.slice(0, e);
        if (value === "") continue;
      }
      if (name !== "" && NOT_TOKEN.test(name) === false && NOT_QUOTED.test(value) === false && !d.has(name)) d.set(name, value);
    }
  }
  get type(): string {
    return partsData(this).type;
  }
  set type(v: any) {
    const p = partsData(this);
    v = String(v);
    const bad = v.search(NOT_TOKEN);
    if (v.length === 0 || bad !== -1) throw invalidSyntax("type", v, bad);
    p.type = lower(v);
  }
  get subtype(): string {
    return partsData(this).subtype;
  }
  set subtype(v: any) {
    const p = partsData(this);
    v = String(v);
    const bad = v.search(NOT_TOKEN);
    if (v.length === 0 || bad !== -1) throw invalidSyntax("subtype", v, bad);
    p.subtype = lower(v);
  }
  get essence(): string {
    const p = partsData(this);
    checkAllocation(p.type.length + p.subtype.length + 1);
    return p.type + "/" + p.subtype;
  }
  get params(): MIMEParams {
    return partsData(this).params;
  }
  toString(): string {
    const p = partsData(this);
    const ps = p.params.toString();
    checkAllocation(p.type.length + p.subtype.length + 2 + ps.length);
    return p.type + "/" + p.subtype + (ps.length > 0 ? ";" + ps : "");
  }
  toJSON(): string {
    return this.toString();
  }
}
Object.defineProperty(MIMEType.prototype, Symbol.toStringTag, { value: "MIMEType", configurable: true });
