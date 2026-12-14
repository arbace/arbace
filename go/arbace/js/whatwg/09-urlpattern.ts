// The URL Pattern standard: the tokenizer (strict and lenient), the pattern parser into parts, each component's regular
// expression and name list, the pattern string generated back, the constructor string parser, URLPatternInit's
// processing with the canonicalizing encoding callbacks (over this package's URL parser with state overrides), and
// URLPattern (test, exec, the components' patterns, hasRegExpGroups, ignoreCase).

type UPToken = { type: string; index: number; value: string };
type UPPart = { type: string; value: string; modifier: string; name: string; prefix: string; suffix: string };
type UPOptions = { delimiter: string; prefix: string; ignoreCase: boolean };

const defaultUPOptions: UPOptions = { delimiter: "", prefix: "", ignoreCase: false };
const hostnameUPOptions: UPOptions = { delimiter: ".", prefix: "", ignoreCase: false };
const pathnameUPOptions: UPOptions = { delimiter: "/", prefix: "/", ignoreCase: false };
const fullWildcardRegexp = ".*";
const upComponents = ["protocol", "username", "password", "hostname", "port", "pathname", "search", "hash"];

const idStartRe = /[\p{ID_Start}$_]/u;
const idContinueRe = /[\p{ID_Continue}$‌‍]/u;

function isValidNameCodePoint(c: string, first: boolean): boolean {
  return first ? idStartRe.test(c) : idContinueRe.test(c);
}

function upTokenize(input: string, policy: "strict" | "lenient"): UPToken[] {
  const cps = [...input];
  // positions are code point indices into cps; a token's index is its code point position, as the standard's
  const tokens: UPToken[] = [];
  let index = 0;
  const add = (type: string, next: number, valueStart: number, valueLength: number) => {
    tokens.push({ type, index, value: cps.slice(valueStart, valueStart + valueLength).join("") });
    index = next;
  };
  const addDefault = (type: string) => add(type, index + 1, index, 1);
  const error = (next: number, valueStart: number) => {
    if (policy === "strict") throw new $TypeError("Invalid URL pattern: " + JSON.stringify(input) + " at " + valueStart);
    add("invalid-char", next, valueStart, next - valueStart);
  };
  while (index < cps.length) {
    const c = cps[index];
    if (c === "*") { addDefault("asterisk"); continue; }
    if (c === "+" || c === "?") { addDefault("other-modifier"); continue; }
    if (c === "\\") {
      if (index === cps.length - 1) { error(index + 1, index); continue; }
      add("escaped-char", index + 2, index + 1, 1);
      continue;
    }
    if (c === "{") { addDefault("open"); continue; }
    if (c === "}") { addDefault("close"); continue; }
    if (c === ":") {
      let p = index + 1;
      const start = p;
      while (p < cps.length && isValidNameCodePoint(cps[p], p === start)) p++;
      if (p <= start) { error(start, index); continue; }
      add("name", p, start, p - start);
      continue;
    }
    if (c === "(") {
      let depth = 1, p = index + 1, failed = false;
      const start = p;
      while (p < cps.length) {
        const d = cps[p];
        if (d.codePointAt(0)! > 0x7f) { error(start, index); failed = true; break; }
        if (p === start && d === "?") { error(start, index); failed = true; break; }
        if (d === "\\") {
          if (p === cps.length - 1) { error(start, index); failed = true; break; }
          if (cps[p + 1].codePointAt(0)! > 0x7f) { error(start, index); failed = true; break; }
          p += 2;
          continue;
        }
        if (d === ")") {
          depth--;
          if (depth === 0) { p++; break; }
        } else if (d === "(") {
          depth++;
          if (p === cps.length - 1) { error(start, index); failed = true; break; }
          if (cps[p + 1] !== "?") { error(start, index); failed = true; break; }
        }
        p++;
      }
      if (failed) continue;
      if (depth !== 0) { error(start, index); continue; }
      const len = p - start - 1;
      if (len === 0) { error(start, index); continue; }
      add("regexp", p, start, len);
      continue;
    }
    addDefault("char");
  }
  tokens.push({ type: "end", index, value: "" });
  return tokens;
}

function escapeRegexpString(s: string): string {
  return s.replace(/[.+*?^${}()[\]|/\\]/g, "\\$&");
}

function escapePatternString(s: string): string {
  return s.replace(/[+*?:{}()\\]/g, "\\$&");
}

function segmentWildcardRegexp(o: UPOptions): string {
  return "[^" + escapeRegexpString(o.delimiter) + "]+?";
}

const modifierString: Record<string, string> = { "none": "", "optional": "?", "zero-or-more": "*", "one-or-more": "+" };

function parsePatternString(input: string, options: UPOptions, encode: (s: string) => string): UPPart[] {
  const tokens = upTokenize(input, "strict");
  const parts: UPPart[] = [];
  const segWildcard = segmentWildcardRegexp(options);
  let pending = "", i = 0, nextNumericName = 0;
  const tryConsume = (type: string): UPToken | null => {
    const t = tokens[i];
    if (t.type !== type) return null;
    i++;
    return t;
  };
  const tryConsumeModifier = () => tryConsume("other-modifier") || tryConsume("asterisk");
  const tryConsumeRegexpOrWildcard = (name: UPToken | null) => {
    const t = tryConsume("regexp");
    if (name === null && t === null) return tryConsume("asterisk");
    return t;
  };
  const consumeRequired = (type: string) => {
    const t = tryConsume(type);
    if (t === null) throw new $TypeError("Invalid URL pattern: " + JSON.stringify(input) + ": expected a " + type + " token");
    return t;
  };
  const consumeText = () => {
    let r = "";
    for (;;) {
      const t = tryConsume("char") || tryConsume("escaped-char");
      if (t === null) return r;
      r += t.value;
    }
  };
  const flushPending = () => {
    if (pending === "") return;
    const encoded = encode(pending);
    pending = "";
    parts.push({ type: "fixed-text", value: encoded, modifier: "none", name: "", prefix: "", suffix: "" });
  };
  const addPart = (prefix: string, nameToken: UPToken | null, regexpToken: UPToken | null, suffix: string, modifierToken: UPToken | null) => {
    let modifier = "none";
    if (modifierToken !== null) modifier = modifierToken.value === "?" ? "optional" : modifierToken.value === "*" ? "zero-or-more" : "one-or-more";
    if (nameToken === null && regexpToken === null && modifier === "none") {
      pending += prefix;
      return;
    }
    flushPending();
    if (nameToken === null && regexpToken === null) {
      if (prefix === "") return;
      parts.push({ type: "fixed-text", value: encode(prefix), modifier, name: "", prefix: "", suffix: "" });
      return;
    }
    let regexpValue: string;
    if (regexpToken === null) regexpValue = segWildcard;
    else if (regexpToken.type === "asterisk") regexpValue = fullWildcardRegexp;
    else regexpValue = regexpToken.value;
    let type = "regexp";
    if (regexpValue === segWildcard) { type = "segment-wildcard"; regexpValue = ""; }
    else if (regexpValue === fullWildcardRegexp) { type = "full-wildcard"; regexpValue = ""; }
    let name = "";
    if (nameToken !== null) name = nameToken.value;
    else if (regexpToken !== null) name = $String(nextNumericName++);
    if (parts.some((p) => p.name === name && name !== "")) throw new $TypeError("Invalid URL pattern: the name " + name + " is used twice");
    parts.push({ type, value: regexpValue, modifier, name, prefix: encode(prefix), suffix: encode(suffix) });
  };
  while (i < tokens.length) {
    const charToken = tryConsume("char");
    let nameToken = tryConsume("name");
    let regexpToken = tryConsumeRegexpOrWildcard(nameToken);
    if (nameToken !== null || regexpToken !== null) {
      let prefix = charToken !== null ? charToken.value : "";
      if (prefix !== "" && prefix !== options.prefix) {
        pending += prefix;
        prefix = "";
      }
      flushPending();
      addPart(prefix, nameToken, regexpToken, "", tryConsumeModifier());
      continue;
    }
    const fixed = charToken !== null ? charToken : tryConsume("escaped-char");
    if (fixed !== null) {
      pending += fixed.value;
      continue;
    }
    if (tryConsume("open") !== null) {
      const prefix = consumeText();
      nameToken = tryConsume("name");
      regexpToken = tryConsumeRegexpOrWildcard(nameToken);
      const suffix = consumeText();
      consumeRequired("close");
      addPart(prefix, nameToken, regexpToken, suffix, tryConsumeModifier());
      continue;
    }
    flushPending();
    consumeRequired("end");
  }
  return parts;
}

function generateRegexp(parts: UPPart[], options: UPOptions): [string, string[]] {
  let r = "^";
  const names: string[] = [];
  const seg = segmentWildcardRegexp(options);
  for (const p of parts) {
    const mod = modifierString[p.modifier];
    if (p.type === "fixed-text") {
      r += p.modifier === "none" ? escapeRegexpString(p.value) : "(?:" + escapeRegexpString(p.value) + ")" + mod;
      continue;
    }
    names.push(p.name);
    const rv = p.type === "segment-wildcard" ? seg : p.type === "full-wildcard" ? fullWildcardRegexp : p.value;
    if (p.prefix === "" && p.suffix === "") {
      r += p.modifier === "none" || p.modifier === "optional" ? "(" + rv + ")" + mod : "((?:" + rv + ")" + mod + ")";
      continue;
    }
    if (p.modifier === "none" || p.modifier === "optional") {
      r += "(?:" + escapeRegexpString(p.prefix) + "(" + rv + ")" + escapeRegexpString(p.suffix) + ")" + mod;
      continue;
    }
    r += "(?:" + escapeRegexpString(p.prefix) + "((?:" + rv + ")(?:" + escapeRegexpString(p.suffix) + escapeRegexpString(p.prefix) + "(?:" + rv + "))*)" +
      escapeRegexpString(p.suffix) + ")";
    if (p.modifier === "zero-or-more") r += "?";
  }
  return [r + "$", names];
}

function generatePatternString(parts: UPPart[], options: UPOptions): string {
  let r = "";
  const seg = segmentWildcardRegexp(options);
  for (let i = 0; i < parts.length; i++) {
    const p = parts[i], prev = i > 0 ? parts[i - 1] : null, next = i + 1 < parts.length ? parts[i + 1] : null;
    const mod = modifierString[p.modifier];
    if (p.type === "fixed-text") {
      r += p.modifier === "none" ? escapePatternString(p.value) : "{" + escapePatternString(p.value) + "}" + mod;
      continue;
    }
    const custom = !/^[0-9]/.test(p.name);
    let grouping = p.suffix !== "" || (p.prefix !== "" && p.prefix !== options.prefix);
    if (!grouping && custom && p.type === "segment-wildcard" && p.modifier === "none" && next !== null && next.prefix === "" && next.suffix === "") {
      if (next.type === "fixed-text") grouping = next.value !== "" && isValidNameCodePoint([...next.value][0], false);
      else grouping = /^[0-9]/.test(next.name);
    }
    if (!grouping && p.prefix === "" && prev !== null && prev.type === "fixed-text" && prev.value !== "" && [...prev.value].pop() === options.prefix) grouping = true;
    if (grouping) r += "{";
    r += escapePatternString(p.prefix);
    if (custom) r += ":" + p.name;
    if (p.type === "regexp") r += "(" + p.value + ")";
    else if (p.type === "segment-wildcard" && !custom) r += "(" + seg + ")";
    else if (p.type === "full-wildcard") {
      if (!custom && (prev === null || prev.type === "fixed-text" || prev.modifier !== "none" || grouping || p.prefix !== "")) r += "*";
      else r += "(" + fullWildcardRegexp + ")";
    }
    if (p.type === "segment-wildcard" && custom && p.suffix !== "" && isValidNameCodePoint([...p.suffix][0], false)) r += "\\";
    r += escapePatternString(p.suffix);
    if (grouping) r += "}";
    r += mod;
  }
  return r;
}

type UPComponent = { pattern: string; regexp: RegExp; names: string[]; hasGroups: boolean };

function compileComponent(input: string, encode: (s: string) => string, options: UPOptions): UPComponent {
  const parts = parsePatternString(input, options, encode);
  const [source, names] = generateRegexp(parts, options);
  let regexp: RegExp;
  try {
    regexp = new RegExp(source, options.ignoreCase ? "vi" : "v");
  } catch (e) {
    throw new $TypeError("Invalid URL pattern: " + JSON.stringify(input) + ": " + (e as any).message);
  }
  return { pattern: generatePatternString(parts, options), regexp, names, hasGroups: parts.some((p) => p.type === "regexp") };
}

function matchesSpecialScheme(c: UPComponent): boolean {
  return Object.keys(specialSchemes).some((s) => c.regexp.exec(s) !== null);
}

// ---- the encoding callbacks

function dummyURL(): URLRecord {
  return basicURLParse("https://dummy.invalid/", null) as URLRecord;
}

function canonFail(what: string, v: string): never {
  throw new $TypeError("Invalid URL pattern: " + JSON.stringify(v) + " is not a valid " + what);
}

function canonicalizeProtocol(v: string): string {
  if (v === "") return v;
  const r = basicURLParse(v + "://dummy.invalid/", null);
  if (r === null || r === "unchanged") canonFail("protocol", v);
  return (r as URLRecord).scheme;
}

function canonicalizeUsername(v: string): string {
  return v === "" ? v : percentEncodeString(v, inUserinfoSet);
}

function canonicalizeHostname(v: string): string {
  if (v === "") return v;
  const u = dummyURL();
  const r = basicURLParse(v, null, u, "hostname");
  if (r === null || r === "unchanged") canonFail("hostname", v);
  return (r as URLRecord).host === null ? "" : serializeHost((r as URLRecord).host);
}

function canonicalizeIPv6Hostname(v: string): string {
  let r = "";
  for (const c of v) {
    if (!isASCIIHex(c) && c !== "[" && c !== "]" && c !== ":") canonFail("IPv6 hostname", v);
    r += c.toLowerCase();
  }
  return r;
}

function canonicalizePort(v: string, protocol?: string): string {
  if (v === "") return v;
  const u = dummyURL();
  if (protocol !== undefined) u.scheme = protocol;
  const r = basicURLParse(v, null, u, "port");
  if (r === null || r === "unchanged") canonFail("port", v);
  const p = (r as URLRecord).port;
  return p === null ? "" : $String(p);
}

function canonicalizePathname(v: string): string {
  if (v === "") return v;
  const leadingSlash = v[0] === "/";
  const modified = leadingSlash ? v : "/-" + v;
  const u = dummyURL();
  u.path = [];
  const r = basicURLParse(modified, null, u, "path start");
  if (r === null || r === "unchanged") canonFail("pathname", v);
  const s = serializePath(r as URLRecord);
  return leadingSlash ? s : s.slice(2);
}

function canonicalizeOpaquePathname(v: string): string {
  if (v === "") return v;
  const u = dummyURL();
  u.path = "";
  const r = basicURLParse(v, null, u, "opaque path");
  if (r === null || r === "unchanged") canonFail("pathname", v);
  return (r as URLRecord).path as string;
}

function canonicalizeSearch(v: string): string {
  if (v === "") return v;
  const u = dummyURL();
  u.query = "";
  const r = basicURLParse(v, null, u, "query");
  if (r === null || r === "unchanged") canonFail("search", v);
  return (r as URLRecord).query || "";
}

function canonicalizeHash(v: string): string {
  if (v === "") return v;
  const u = dummyURL();
  u.fragment = "";
  const r = basicURLParse(v, null, u, "fragment");
  if (r === null || r === "unchanged") canonFail("hash", v);
  return (r as URLRecord).fragment || "";
}

function isIPv6Pattern(v: string): boolean {
  return v.length >= 2 && (v[0] === "[" || (v[0] === "{" || v[0] === "\\") && v[1] === "[");
}

// ---- URLPatternInit

function isAbsolutePathname(v: string, type: string): boolean {
  if (v === "") return false;
  if (v[0] === "/") return true;
  if (type === "url") return false;
  if (v.length < 2) return false;
  return (v[0] === "\\" || v[0] === "{") && v[1] === "/";
}

function processInit(init: any, type: "pattern" | "url", defaults: Record<string, string> | null): Record<string, string> {
  const result: Record<string, string> = defaults ? { ...defaults } : {};
  const has = (k: string) => init[k] !== undefined;
  const str = (k: string) => toUSVString(init[k]);
  const baseString = (s: string) => (type === "pattern" ? escapePatternString(s) : s);
  let base: URLRecord | null = null;
  if (has("baseURL")) {
    base = parseURL(str("baseURL"));
    if (base === null) throw new $TypeError("Invalid URL pattern: the baseURL " + JSON.stringify(str("baseURL")) + " is not a URL");
    const none = (...ks: string[]) => ks.every((k) => !has(k));
    if (!has("protocol")) result.protocol = baseString(base.scheme);
    if (type !== "pattern" && none("protocol", "hostname", "port", "username")) result.username = baseString(base.username);
    if (type !== "pattern" && none("protocol", "hostname", "port", "username", "password")) result.password = baseString(base.password);
    if (none("protocol", "hostname")) result.hostname = baseString(base.host === null ? "" : serializeHost(base.host));
    if (none("protocol", "hostname", "port")) result.port = base.port === null ? "" : $String(base.port);
    if (none("protocol", "hostname", "port", "pathname")) result.pathname = baseString(serializePath(base));
    if (none("protocol", "hostname", "port", "pathname", "search")) result.search = baseString(base.query || "");
    if (none("protocol", "hostname", "port", "pathname", "search", "hash")) result.hash = baseString(base.fragment || "");
  }
  if (has("protocol")) {
    const v = str("protocol").replace(/:$/, "");
    result.protocol = type === "pattern" ? v : canonicalizeProtocol(v);
  }
  if (has("username")) result.username = type === "pattern" ? str("username") : canonicalizeUsername(str("username"));
  if (has("password")) result.password = type === "pattern" ? str("password") : canonicalizeUsername(str("password"));
  if (has("hostname")) result.hostname = type === "pattern" ? str("hostname") : canonicalizeHostname(str("hostname"));
  if (has("port")) result.port = type === "pattern" ? str("port") : canonicalizePort(str("port"), result.protocol);
  if (has("pathname")) {
    let p = str("pathname");
    if (base !== null && typeof base.path !== "string" && !isAbsolutePathname(p, type)) {
      const bp = baseString(serializePath(base));
      const slash = bp.lastIndexOf("/");
      if (slash >= 0) p = bp.slice(0, slash + 1) + p;
    }
    if (type === "pattern") result.pathname = p;
    else result.pathname = result.protocol === undefined || result.protocol === "" || isSpecialScheme(result.protocol) ? canonicalizePathname(p) : canonicalizeOpaquePathname(p);
  }
  if (has("search")) {
    const v = str("search").replace(/^\?/, "");
    result.search = type === "pattern" ? v : canonicalizeSearch(v);
  }
  if (has("hash")) {
    const v = str("hash").replace(/^#/, "");
    result.hash = type === "pattern" ? v : canonicalizeHash(v);
  }
  return result;
}

// ---- the constructor string parser

function parseConstructorString(input: string): Record<string, string> {
  const cps = [...input];
  const tokens = upTokenize(input, "lenient");
  const result: Record<string, string> = {};
  let componentStart = 0, i = 0, increment = 1, groupDepth = 0, bracketDepth = 0, special = false;
  let state = "init";
  const safe = (k: number) => (k < tokens.length ? tokens[k] : tokens[tokens.length - 1]);
  const nonSpecial = (k: number, v: string) => {
    const t = safe(k);
    return t.value === v && (t.type === "char" || t.type === "escaped-char" || t.type === "invalid-char");
  };
  const isSearchPrefix = () => {
    if (nonSpecial(i, "?")) return true;
    if (tokens[i].value !== "?") return false;
    if (i - 1 < 0) return true;
    const prev = safe(i - 1);
    return !["name", "regexp", "close", "asterisk"].includes(prev.type);
  };
  const componentString = () => {
    const start = safe(componentStart).index;
    return cps.slice(start, tokens[i].index).join("");
  };
  const rewind = () => { i = componentStart; increment = 0; };
  const rewindTo = (s: string) => { rewind(); state = s; };
  const change = (next: string, skip: number) => {
    if (state !== "init" && state !== "authority" && state !== "done") result[state] = componentString();
    if (state !== "init" && next !== "done") {
      if (["protocol", "authority", "username", "password"].includes(state) && ["port", "pathname", "search", "hash"].includes(next) && result.hostname === undefined) result.hostname = "";
      if (["protocol", "authority", "username", "password", "hostname", "port"].includes(state) && ["search", "hash"].includes(next) && result.pathname === undefined) result.pathname = special ? "/" : "";
      if (["protocol", "authority", "username", "password", "hostname", "port", "pathname"].includes(state) && next === "hash" && result.search === undefined) result.search = "";
    }
    state = next;
    i += skip;
    componentStart = i;
    increment = 0;
  };
  while (i < tokens.length) {
    increment = 1;
    if (tokens[i].type === "end") {
      if (state === "init") {
        rewind();
        if (nonSpecial(i, "#")) change("hash", 1);
        else if (isSearchPrefix()) change("search", 1);
        else change("pathname", 0);
        i += increment;
        continue;
      }
      if (state === "authority") {
        rewindTo("hostname");
        i += increment;
        continue;
      }
      change("done", 0);
      break;
    }
    if (tokens[i].type === "open") {
      groupDepth++;
      i += increment;
      continue;
    }
    if (groupDepth > 0) {
      if (tokens[i].type === "close") groupDepth--;
      else {
        i += increment;
        continue;
      }
    }
    switch (state) {
      case "init":
        if (nonSpecial(i, ":")) rewindTo("protocol");
        break;
      case "protocol":
        if (nonSpecial(i, ":")) {
          const proto = compileComponent(componentString(), canonicalizeProtocol, defaultUPOptions);
          special = matchesSpecialScheme(proto);
          let next = "pathname", skip = 1;
          if (nonSpecial(i + 1, "/") && nonSpecial(i + 2, "/")) { next = "authority"; skip = 3; }
          else if (special) next = "authority";
          change(next, skip);
        }
        break;
      case "authority":
        if (nonSpecial(i, "@")) rewindTo("username");
        else if (nonSpecial(i, "/") || isSearchPrefix() || nonSpecial(i, "#")) rewindTo("hostname");
        break;
      case "username":
        if (nonSpecial(i, ":")) change("password", 1);
        else if (nonSpecial(i, "@")) change("hostname", 1);
        break;
      case "password":
        if (nonSpecial(i, "@")) change("hostname", 1);
        break;
      case "hostname":
        if (nonSpecial(i, "[")) bracketDepth++;
        else if (nonSpecial(i, "]")) bracketDepth--;
        else if (nonSpecial(i, ":") && bracketDepth === 0) change("port", 1);
        else if (nonSpecial(i, "/")) change("pathname", 0);
        else if (isSearchPrefix()) change("search", 1);
        else if (nonSpecial(i, "#")) change("hash", 1);
        break;
      case "port":
        if (nonSpecial(i, "/")) change("pathname", 0);
        else if (isSearchPrefix()) change("search", 1);
        else if (nonSpecial(i, "#")) change("hash", 1);
        break;
      case "pathname":
        if (isSearchPrefix()) change("search", 1);
        else if (nonSpecial(i, "#")) change("hash", 1);
        break;
      case "search":
        if (nonSpecial(i, "#")) change("hash", 1);
        break;
    }
    i += increment;
  }
  if (result.hostname !== undefined && result.port === undefined) result.port = "";
  return result;
}

// ---- URLPattern

const patternSlot = new WeakMap<object, Record<string, UPComponent>>();

function patternOf(o: any): Record<string, UPComponent> {
  const p = patternSlot.get(o);
  if (!p) illegal("URLPattern");
  return p;
}

function upInit(v: any, what: string): any {
  if (v === undefined || v === null) return {};
  if (!isObject(v)) throw new $TypeError("Failed to " + what + ": the input is not a string or a URLPatternInit.");
  const o: any = {};
  for (const k of [...upComponents, "baseURL"]) if (v[k] !== undefined) o[k] = toUSVString(v[k]);
  return o;
}

function patternMatch(comps: Record<string, UPComponent>, input: any, baseURL: any, hasBase: boolean): any {
  const inputs: any[] = [input];
  let values: Record<string, string>;
  if (typeof input === "object" && input !== null) {
    if (hasBase) throw new $TypeError("Failed to execute 'exec' on 'URLPattern': a baseURL is not allowed with a URLPatternInit.");
    const init = upInit(input, "execute 'exec' on 'URLPattern'");
    const empty: Record<string, string> = {};
    for (const c of upComponents) empty[c] = "";
    try {
      values = processInit(init, "url", empty);
    } catch {
      return null;
    }
  } else {
    const s = toUSVString(input);
    let base: URLRecord | null = null;
    if (hasBase) {
      const b = toUSVString(baseURL);
      inputs.push(b);
      base = parseURL(b);
      if (base === null) return null;
    }
    const url = parseURL(s, base);
    if (url === null) return null;
    values = {
      protocol: url.scheme, username: url.username, password: url.password, hostname: url.host === null ? "" : serializeHost(url.host),
      port: url.port === null ? "" : $String(url.port), pathname: serializePath(url), search: url.query || "", hash: url.fragment || "",
    };
  }
  const result: any = { inputs };
  for (const c of upComponents) {
    const m = comps[c].regexp.exec(values[c]);
    if (m === null) return null;
    const groups: any = {};
    comps[c].names.forEach((n, k) => (groups[n] = m[k + 1]));
    result[c] = { input: values[c], groups };
  }
  return result;
}

class URLPattern {
  constructor(input: any = undefined, baseURL: any = undefined, options: any = undefined) {
    let base: string | null = null;
    if (baseURL !== undefined) {
      if (isObject(baseURL)) {
        options = baseURL;
      } else {
        base = toUSVString(baseURL);
      }
    }
    const ignoreCase = isObject(options) ? !!options.ignoreCase : false;
    let init: any;
    if (input !== undefined && input !== null && !isObject(input)) {
      init = parseConstructorString(toUSVString(input));
      if (base === null && init.protocol === undefined) throw new $TypeError("Failed to construct 'URLPattern': a relative pattern needs a baseURL.");
      if (base !== null) init.baseURL = base;
    } else {
      if (base !== null) throw new $TypeError("Failed to construct 'URLPattern': a baseURL is not allowed with a URLPatternInit.");
      init = upInit(input, "construct 'URLPattern'");
    }
    const p = processInit(init, "pattern", null);
    for (const c of upComponents) if (p[c] === undefined) p[c] = "*";
    if (isSpecialScheme(p.protocol) && p.port === $String(specialSchemes[p.protocol])) p.port = "";
    const comps: Record<string, UPComponent> = {};
    comps.protocol = compileComponent(p.protocol, canonicalizeProtocol, defaultUPOptions);
    comps.username = compileComponent(p.username, canonicalizeUsername, defaultUPOptions);
    comps.password = compileComponent(p.password, canonicalizeUsername, defaultUPOptions);
    comps.hostname = compileComponent(p.hostname, isIPv6Pattern(p.hostname) ? canonicalizeIPv6Hostname : canonicalizeHostname, hostnameUPOptions);
    comps.port = compileComponent(p.port, (v) => canonicalizePort(v), defaultUPOptions);
    const compileOptions = { ...defaultUPOptions, ignoreCase };
    if (matchesSpecialScheme(comps.protocol)) comps.pathname = compileComponent(p.pathname, canonicalizePathname, { ...pathnameUPOptions, ignoreCase });
    else comps.pathname = compileComponent(p.pathname, canonicalizeOpaquePathname, compileOptions);
    comps.search = compileComponent(p.search, canonicalizeSearch, compileOptions);
    comps.hash = compileComponent(p.hash, canonicalizeHash, compileOptions);
    patternSlot.set(this, comps);
  }
  test(input: any = undefined, baseURL: any = undefined) {
    return patternMatch(patternOf(this), input === undefined ? {} : input, baseURL, baseURL !== undefined) !== null;
  }
  exec(input: any = undefined, baseURL: any = undefined) {
    return patternMatch(patternOf(this), input === undefined ? {} : input, baseURL, baseURL !== undefined);
  }
  get protocol() { return patternOf(this).protocol.pattern; }
  get username() { return patternOf(this).username.pattern; }
  get password() { return patternOf(this).password.pattern; }
  get hostname() { return patternOf(this).hostname.pattern; }
  get port() { return patternOf(this).port.pattern; }
  get pathname() { return patternOf(this).pathname.pattern; }
  get search() { return patternOf(this).search.pattern; }
  get hash() { return patternOf(this).hash.pattern; }
  get hasRegExpGroups() {
    const p = patternOf(this);
    return upComponents.some((c) => p[c].hasGroups);
  }
}
idlEnumerable(URLPattern);
setToStringTag(URLPattern, "URLPattern");

exported("URLPattern", URLPattern);
