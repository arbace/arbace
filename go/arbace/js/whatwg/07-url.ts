// The URL standard: the URL record, the basic URL parser (its states), the host parser (domains, IPv4, IPv6, opaque
// hosts), the serializers, URL and URLSearchParams, application/x-www-form-urlencoded. Domain to ASCII is the standard's
// with UTS #46's mapping reduced to NFC and lower case (no table), Punycode for the non-ASCII labels.

const specialSchemes: Record<string, number | null> = { ftp: 21, file: null, http: 80, https: 443, ws: 80, wss: 443 };

function isSpecialScheme(s: string): boolean {
  return s === "http" || s === "https" || s === "file" || s === "ws" || s === "wss" || s === "ftp";
}

type URLRecord = {
  scheme: string; username: string; password: string; host: any; port: number | null; path: string[] | string;
  query: string | null; fragment: string | null;
};

const C0_CONTROL = (c: number) => c >= 0 && c <= 0x1f;
const isASCIIDigit = (c: string) => c >= "0" && c <= "9";
const isASCIIHex = (c: string) => (c >= "0" && c <= "9") || (c >= "A" && c <= "F") || (c >= "a" && c <= "f");
const isASCIIAlpha = (c: string) => (c >= "A" && c <= "Z") || (c >= "a" && c <= "z");
const isASCIIAlnum = (c: string) => (c >= "0" && c <= "9") || isASCIIAlpha(c);

// the percent-encode sets, by code point
function inC0ControlSet(c: number) {
  return C0_CONTROL(c) || c > 0x7e;
}
function inFragmentSet(c: number) {
  return inC0ControlSet(c) || c === 0x20 || c === 0x22 || c === 0x3c || c === 0x3e || c === 0x60;
}
function inQuerySet(c: number) {
  return inC0ControlSet(c) || c === 0x20 || c === 0x22 || c === 0x23 || c === 0x3c || c === 0x3e;
}
function inSpecialQuerySet(c: number) {
  return inQuerySet(c) || c === 0x27;
}
function inPathSet(c: number) {
  return inQuerySet(c) || c === 0x3f || c === 0x5e || c === 0x60 || c === 0x7b || c === 0x7d;
}
function inUserinfoSet(c: number) {
  return inPathSet(c) || c === 0x2f || c === 0x3a || c === 0x3b || c === 0x3d || c === 0x40 || (c >= 0x5b && c <= 0x5d) || c === 0x7c;
}
function inComponentSet(c: number) {
  return inUserinfoSet(c) || (c >= 0x24 && c <= 0x26) || c === 0x2b || c === 0x2c;
}
function inFormSet(c: number) {
  return inComponentSet(c) || c === 0x21 || (c >= 0x27 && c <= 0x29) || c === 0x7e;
}

function percentEncodeCodePoint(cp: string, inSet: (c: number) => boolean, spaceAsPlus = false): string {
  const c = cp.codePointAt(0) as number;
  if (spaceAsPlus && c === 0x20) return "+";
  if (!inSet(c)) return cp;
  let out = "";
  for (const b of utf8Encode(cp)) out += "%" + (b < 16 ? "0" : "") + b.toString(16).toUpperCase();
  return out;
}

// setRuns: a percent-encode set's runs as a pattern, made from the set's own function once (each set holds every code point past
// U+007E), so that what needs no encoding, most of a long URL, is passed over by the matcher and not a code point at a time
const setRuns = new Map<(c: number) => boolean, RegExp>();
function runsIn(inSet: (c: number) => boolean): RegExp {
  let r = setRuns.get(inSet);
  if (!r) {
    let keep = "";
    for (let c = 0; c < 0x7f; c++) if (!inSet(c)) keep += "\\u{" + c.toString(16) + "}";
    r = new RegExp("[^" + keep + "]+", "gu");
    setRuns.set(inSet, r);
  }
  return r;
}

function percentEncodeString(s: string, inSet: (c: number) => boolean, spaceAsPlus = false): string {
  return s.toWellFormed().replace(runsIn(inSet), (run) => {
    let out = "";
    for (const cp of run) out += percentEncodeCodePoint(cp, inSet, spaceAsPlus);
    return out;
  });
}

function percentDecodeBytes(b: Uint8Array): Uint8Array {
  const out: number[] = [];
  const hex = (x: number) => (x >= 0x30 && x <= 0x39) || (x >= 0x41 && x <= 0x46) || (x >= 0x61 && x <= 0x66);
  for (let i = 0; i < b.length; i++) {
    if (b[i] === 0x25 && i + 2 < b.length + 0 && i + 2 <= b.length - 1 && hex(b[i + 1]) && hex(b[i + 2])) {
      out.push(parseInt($String.fromCharCode(b[i + 1], b[i + 2]), 16));
      i += 2;
    } else {
      out.push(b[i]);
    }
  }
  return new $Uint8Array(out);
}

const $decodeURIComponent = decodeURIComponent;
function percentDecodeString(s: string): Uint8Array {
  if (!s.includes("%")) return utf8Encode(s);
  // escapes that are UTF-8 throughout, as nearly all are, by the engine's decoder; a malformed one (kept as it is written) or a byte
  // that is not UTF-8's, one at a time
  try {
    return utf8Encode($decodeURIComponent(s));
  } catch {
    return percentDecodeBytes(utf8Encode(s));
  }
}

// ---- hosts

function parseIPv4Number(s: string): [number, boolean] | null {
  if (s === "") return null;
  let validationError = false;
  let R = 10;
  if (s.length >= 2 && (s.startsWith("0x") || s.startsWith("0X"))) {
    validationError = true;
    s = s.slice(2);
    R = 16;
  } else if (s.length >= 2 && s[0] === "0") {
    validationError = true;
    s = s.slice(1);
    R = 8;
  }
  if (s === "") return [0, true];
  const re = R === 10 ? /^[0-9]+$/ : R === 16 ? /^[0-9A-Fa-f]+$/ : /^[0-7]+$/;
  if (!re.test(s)) return null;
  return [R === 10 ? Number(s) : parseInt(s, R), validationError];
}

function endsInANumber(input: string): boolean {
  const parts = input.split(".");
  if (parts[parts.length - 1] === "") {
    if (parts.length === 1) return false;
    parts.pop();
  }
  const last = parts[parts.length - 1];
  if (last !== "" && /^[0-9]+$/.test(last)) return true;
  return parseIPv4Number(last) !== null;
}

function parseIPv4(input: string): number | null {
  const parts = input.split(".");
  if (parts[parts.length - 1] === "" && parts.length > 1) parts.pop();
  if (parts.length > 4) return null;
  const nums: number[] = [];
  for (const p of parts) {
    const r = parseIPv4Number(p);
    if (r === null) return null;
    nums.push(r[0]);
  }
  for (let i = 0; i < nums.length - 1; i++) if (nums[i] > 255) return null;
  if (nums[nums.length - 1] >= 256 ** (5 - nums.length)) return null;
  let ipv4 = nums[nums.length - 1];
  for (let i = 0; i < nums.length - 1; i++) ipv4 += nums[i] * 256 ** (3 - i);
  return ipv4;
}

function parseIPv6(input: string): number[] | null {
  const address = [0, 0, 0, 0, 0, 0, 0, 0];
  let pieceIndex = 0;
  let compress: number | null = null;
  let p = 0;
  const cps = [...input];
  const c = () => cps[p];
  if (c() === ":") {
    if (cps[p + 1] !== ":") return null;
    p += 2;
    pieceIndex++;
    compress = pieceIndex;
  }
  while (c() !== undefined) {
    if (pieceIndex === 8) return null;
    if (c() === ":") {
      if (compress !== null) return null;
      p++;
      pieceIndex++;
      compress = pieceIndex;
      continue;
    }
    let value = 0, length = 0;
    while (length < 4 && c() !== undefined && isASCIIHex(c())) {
      value = value * 0x10 + parseInt(c(), 16);
      p++;
      length++;
    }
    if (c() === ".") {
      if (length === 0) return null;
      p -= length;
      if (pieceIndex > 6) return null;
      let numbersSeen = 0;
      while (c() !== undefined) {
        let ipv4Piece: number | null = null;
        if (numbersSeen > 0) {
          if (c() === "." && numbersSeen < 4) p++;
          else return null;
        }
        if (c() === undefined || !isASCIIDigit(c())) return null;
        while (c() !== undefined && isASCIIDigit(c())) {
          const n = parseInt(c(), 10);
          if (ipv4Piece === null) ipv4Piece = n;
          else if (ipv4Piece === 0) return null;
          else ipv4Piece = ipv4Piece * 10 + n;
          if (ipv4Piece > 255) return null;
          p++;
        }
        address[pieceIndex] = address[pieceIndex] * 0x100 + (ipv4Piece as number);
        numbersSeen++;
        if (numbersSeen === 2 || numbersSeen === 4) pieceIndex++;
      }
      if (numbersSeen !== 4) return null;
      break;
    } else if (c() === ":") {
      p++;
      if (c() === undefined) return null;
    } else if (c() !== undefined) {
      return null;
    }
    address[pieceIndex] = value;
    pieceIndex++;
  }
  if (compress !== null) {
    let swaps = pieceIndex - compress;
    pieceIndex = 7;
    while (pieceIndex !== 0 && swaps > 0) {
      const t = address[compress + swaps - 1];
      address[compress + swaps - 1] = address[pieceIndex];
      address[pieceIndex] = t;
      pieceIndex--;
      swaps--;
    }
  } else if (pieceIndex !== 8) {
    return null;
  }
  return address;
}

function serializeIPv6(a: number[]): string {
  let best = -1, bestLen = 1;
  for (let i = 0; i < 8; ) {
    if (a[i] !== 0) {
      i++;
      continue;
    }
    let j = i;
    while (j < 8 && a[j] === 0) j++;
    if (j - i > bestLen) {
      best = i;
      bestLen = j - i;
    }
    i = j;
  }
  let out = "";
  let ignore0 = false;
  for (let i = 0; i < 8; i++) {
    if (ignore0 && a[i] === 0) continue;
    ignore0 = false;
    if (best === i) {
      out += i === 0 ? "::" : ":";
      ignore0 = true;
      continue;
    }
    out += a[i].toString(16);
    if (i !== 7) out += ":";
  }
  return out;
}

function serializeHost(h: any): string {
  if (typeof h === "number") {
    const out: number[] = [];
    let n = h;
    for (let i = 0; i < 4; i++) {
      out.unshift(n % 256);
      n = Math.floor(n / 256);
    }
    return out.join(".");
  }
  if (Array.isArray(h)) return "[" + serializeIPv6(h) + "]";
  return h;
}

const forbiddenHost = /[\u0000\t\n\r #/:<>?@[\\\]^|]/;
const forbiddenDomain = /[\u0000-\u001f\t\n\r #/:<>?@[\\\]^|%\u007f]/;

// Punycode (RFC 3492) encode of one label
function punycodeEncode(input: string): string {
  const base = 36, tMin = 1, tMax = 26, skew = 38, damp = 700;
  const cps = [...input].map((c) => c.codePointAt(0) as number);
  let n = 128, delta = 0, bias = 72;
  let out = cps.filter((c) => c < 128).map((c) => $String.fromCharCode(c)).join("");
  const b = out.length;
  let h = b;
  if (b > 0) out += "-";
  const digit = (d: number) => $String.fromCharCode(d + 22 + 75 * (d < 26 ? 1 : 0));
  const adapt = (d: number, numPoints: number, first: boolean) => {
    d = first ? Math.floor(d / damp) : d >> 1;
    d += Math.floor(d / numPoints);
    let k = 0;
    while (d > ((base - tMin) * tMax) >> 1) {
      d = Math.floor(d / (base - tMin));
      k += base;
    }
    return k + Math.floor(((base - tMin + 1) * d) / (d + skew));
  };
  while (h < cps.length) {
    let m = Infinity;
    for (const c of cps) if (c >= n && c < m) m = c;
    delta += (m - n) * (h + 1);
    n = m;
    for (const c of cps) {
      if (c < n) delta++;
      if (c === n) {
        let q = delta;
        for (let k = base; ; k += base) {
          const t = k <= bias ? tMin : k >= bias + tMax ? tMax : k - bias;
          if (q < t) break;
          out += digit(t + ((q - t) % (base - t)));
          q = Math.floor((q - t) / (base - t));
        }
        out += digit(q);
        bias = adapt(delta, h + 1, h === b);
        delta = 0;
        h++;
      }
    }
    delta++;
    n++;
  }
  return out;
}

// UTS #46's mapping, as far as the code points it ignores, folds (NFKC and case) and refuses outright: the full
// status table is not carried (a gap, recorded in the notes); labels of the ACE form are decoded and judged.
const idnaIgnored = /[\u00ad\u034f\u180b-\u180f\u200b\u2060\ufe00-\ufe0f\ufeff]/g;
const idnaDisallowed = /[\u0080-\u009f\u200c\u200d\u2028\u2029\ufdd0-\ufdef\ufff9-\uffff\ud800-\udfff]|[\u{1fffe}\u{1ffff}\u{2fffe}\u{2ffff}\u{3fffe}\u{3ffff}\u{4fffe}\u{4ffff}\u{5fffe}\u{5ffff}\u{6fffe}\u{6ffff}\u{7fffe}\u{7ffff}\u{8fffe}\u{8ffff}\u{9fffe}\u{9ffff}\u{afffe}\u{affff}\u{bfffe}\u{bffff}\u{cfffe}\u{cffff}\u{dfffe}\u{dffff}\u{efffe}\u{effff}\u{ffffe}\u{fffff}\u{10fffe}\u{10ffff}]/u;

function punycodeDecode(input: string): string | null {
  const base = 36, tMin = 1, tMax = 26, skew = 38, damp = 700;
  const out: number[] = [];
  let b = input.lastIndexOf("-");
  if (b < 0) b = 0;
  for (let j = 0; j < b; j++) {
    if (input.charCodeAt(j) >= 0x80) return null;
    out.push(input.charCodeAt(j));
  }
  let n = 128, i = 0, bias = 72;
  for (let idx = b > 0 ? b + 1 : 0; idx < input.length; ) {
    const oldi = i;
    for (let w = 1, k = base; ; k += base) {
      if (idx >= input.length) return null;
      const c = input.charCodeAt(idx++);
      const digit = c - 48 < 10 && c >= 48 ? c - 22 : c - 65 < 26 && c >= 65 ? c - 65 : c - 97 < 26 && c >= 97 ? c - 97 : base;
      if (digit >= base) return null;
      i += digit * w;
      if (i > 0x7fffffff) return null;
      const t = k <= bias ? tMin : k >= bias + tMax ? tMax : k - bias;
      if (digit < t) break;
      w *= base - t;
      if (w > 0x7fffffff) return null;
    }
    const len = out.length + 1;
    let delta = Math.floor((i - oldi) / (oldi === 0 ? damp : 2));
    delta += Math.floor(delta / len);
    let k = 0;
    while (delta > ((base - tMin) * tMax) / 2) {
      delta = Math.floor(delta / (base - tMin));
      k += base;
    }
    bias = Math.floor(k + ((base - tMin + 1) * delta) / (delta + skew));
    n += Math.floor(i / len);
    i %= len;
    if (n > 0x10ffff) return null;
    out.splice(i++, 0, n);
  }
  return String.fromCodePoint(...out);
}

function validAceLabel(label: string): boolean {
  const dec = punycodeDecode(label.slice(4));
  if (dec === null || dec === "" || !/[^\x00-\x7f]/.test(dec)) return false;
  if (idnaDisallowed.test(dec) || /^\p{M}/u.test(dec)) return false;
  if (dec !== dec.normalize("NFKC").toLowerCase().replace(idnaIgnored, "")) return false;
  return true;
}

// the conversion's buffer is half of Bun's synthetic allocation limit in code units (bun:internal-for-testing's
// setSyntheticAllocationLimitForTesting; none set: no host is too long)
function idnaBufferTooSmall(d: string): boolean {
  const v = (host.global as any)[$Symbol.for("arbace.syntheticAllocationLimit")];
  return typeof v === "number" && d.length > v / 2 && (/[^\x00-\x7f]/.test(d) || /(^|\.)xn--/i.test(d));
}

function domainToASCII(domain: string): string | null {
  let d = domain;
  if (idnaBufferTooSmall(d)) return null;
  if (/[^\x00-\x7f]/.test(d)) {
    d = d.normalize("NFKC").toLowerCase().replace(idnaIgnored, "").replace(/[\u3002\uff0e\uff61]/g, ".");
    if (idnaDisallowed.test(d)) return null;
    d = d.split(".").map((l) => (/[^\x00-\x7f]/.test(l) ? "xn--" + punycodeEncode(l) : l)).join(".");
  } else {
    d = d.toLowerCase();
  }
  if (d === "" || forbiddenDomain.test(d)) return null;
  for (const l of d.split(".")) if (l.startsWith("xn--") && !validAceLabel(l)) return null;
  return d;
}

function parseOpaqueHost(input: string): string | null {
  if (forbiddenHost.test(input)) return null;
  return percentEncodeString(input, inC0ControlSet);
}

function parseHost(input: string, isOpaque: boolean): any {
  if (input.startsWith("[")) {
    if (!input.endsWith("]")) return null;
    return parseIPv6(input.slice(1, -1));
  }
  if (isOpaque) return parseOpaqueHost(input);
  // an ASCII host without an escape is its own percent-decoding and UTF-8 decoding (queue 683)
  const domain = !input.includes("%") && !/[^\x00-\x7f]/.test(input) ? input : utf8Decode(percentDecodeString(input));
  const ascii = domainToASCII(domain);
  if (ascii === null) return null;
  if (endsInANumber(ascii)) return parseIPv4(ascii);
  return ascii;
}

// ---- the basic URL parser

function shortenPath(url: URLRecord) {
  const path = url.path as string[];
  if (url.scheme === "file" && path.length === 1 && /^[A-Za-z]:$/.test(path[0])) return;
  path.pop();
}

function isWindowsDriveLetter(s: string, normalized = false): boolean {
  return s.length === 2 && isASCIIAlpha(s[0]) && (s[1] === ":" || (!normalized && s[1] === "|"));
}

function startsWithWindowsDriveLetter(cps: string[], p: number): boolean {
  if (cps.length - p < 2) return false;
  if (!isWindowsDriveLetter(cps[p] + cps[p + 1])) return false;
  if (cps.length - p === 2) return true;
  return "/\\?#".includes(cps[p + 2]);
}

function isSingleDot(s: string) {
  return s === "." || s.toLowerCase() === "%2e";
}

function isDoubleDot(s: string) {
  const l = s.toLowerCase();
  return l === ".." || l === ".%2e" || l === "%2e." || l === "%2e%2e";
}

// the parser's runs, in an ASCII input: code points its state only appends, taken at once (what ends a run goes through the state; the
// deliberate fault url-run-past-query, a control's: an opaque path's run over its ?); the authority's and the host's (queue 683) stop
// also at what their states look at (a backslash, which only a special scheme's ends them, and a host's brackets)
const pathRun = /[^/\\?#]+/y, opaqueRun = faults.has("url-run-past-query") ? /[^# ]+/y : /[^?# ]+/y;
const authorityRun = /[^@/\\?#]+/y, hostRun = /[^:/\\?#[\]]+/y;
function runAt(re: RegExp, s: string, p: number): string {
  re.lastIndex = p;
  const m = re.exec(s);
  return m === null ? "" : m[0];
}

function basicURLParse(input: string, base: URLRecord | null, url?: URLRecord, stateOverride?: string): URLRecord | null | "unchanged" {
  if (!url) {
    url = { scheme: "", username: "", password: "", host: null, port: null, path: [], query: null, fragment: null };
    input = input.replace(/^[\u0000- ]+|[\u0000- ]+$/g, "");
  }
  input = input.replace(/[\t\n\r]/g, "");
  let state = stateOverride || "scheme start";
  let buffer = "";
  let atSignSeen = false, insideBrackets = false, passwordTokenSeen = false;
  // the input's code points: an ASCII string's are its own characters
  const ascii = !/[^\x00-\x7f]/.test(input);
  const cps: any = ascii ? input : [...input];
  for (let p = 0; ; p++) {
    const c = cps[p];
    const EOF = c === undefined;
    switch (state) {
      case "scheme start":
        if (!EOF && isASCIIAlpha(c)) {
          buffer += c.toLowerCase();
          state = "scheme";
        } else if (!stateOverride) {
          state = "no scheme";
          p--;
        } else return null;
        break;
      case "scheme":
        if (!EOF && (isASCIIAlnum(c) || c === "+" || c === "-" || c === ".")) {
          buffer += c.toLowerCase();
        } else if (c === ":") {
          if (stateOverride) {
            if (isSpecialScheme(url.scheme) !== isSpecialScheme(buffer)) return "unchanged";
            if ((url.username !== "" || url.password !== "" || url.port !== null) && buffer === "file") return "unchanged";
            if (url.scheme === "file" && (url.host === "" || url.host === null)) return "unchanged";
          }
          url.scheme = buffer;
          if (stateOverride) {
            if (url.port === specialSchemes[url.scheme]) url.port = null;
            return url;
          }
          buffer = "";
          if (url.scheme === "file") {
            state = "file";
          } else if (isSpecialScheme(url.scheme) && base !== null && base.scheme === url.scheme) {
            state = "special relative or authority";
          } else if (isSpecialScheme(url.scheme)) {
            state = "special authority slashes";
          } else if (cps[p + 1] === "/") {
            state = "path or authority";
            p++;
          } else {
            url.path = "";
            state = "opaque path";
          }
        } else if (!stateOverride) {
          buffer = "";
          state = "no scheme";
          p = -1;
        } else return null;
        break;
      case "no scheme":
        if (base === null || (typeof base.path === "string" && c !== "#")) return null;
        if (typeof base.path === "string" && c === "#") {
          url.scheme = base.scheme;
          url.path = base.path;
          url.query = base.query;
          url.fragment = "";
          state = "fragment";
        } else if (base.scheme !== "file") {
          state = "relative";
          p--;
        } else {
          state = "file";
          p--;
        }
        break;
      case "special relative or authority":
        if (c === "/" && cps[p + 1] === "/") {
          state = "special authority ignore slashes";
          p++;
        } else {
          state = "relative";
          p--;
        }
        break;
      case "path or authority":
        if (c === "/") state = "authority";
        else {
          state = "path";
          p--;
        }
        break;
      case "relative":
        url.scheme = (base as URLRecord).scheme;
        if (c === "/") state = "relative slash";
        else if (isSpecialScheme(url.scheme) && c === "\\") state = "relative slash";
        else {
          const b = base as URLRecord;
          url.username = b.username;
          url.password = b.password;
          url.host = b.host;
          url.port = b.port;
          url.path = (b.path as string[]).slice();
          url.query = b.query;
          if (c === "?") {
            url.query = "";
            state = "query";
          } else if (c === "#") {
            url.fragment = "";
            state = "fragment";
          } else if (!EOF) {
            url.query = null;
            shortenPath(url);
            state = "path";
            p--;
          }
        }
        break;
      case "relative slash":
        if (isSpecialScheme(url.scheme) && (c === "/" || c === "\\")) {
          state = "special authority ignore slashes";
        } else if (c === "/") {
          state = "authority";
        } else {
          const b = base as URLRecord;
          url.username = b.username;
          url.password = b.password;
          url.host = b.host;
          url.port = b.port;
          state = "path";
          p--;
        }
        break;
      case "special authority slashes":
        if (c === "/" && cps[p + 1] === "/") {
          state = "special authority ignore slashes";
          p++;
        } else {
          state = "special authority ignore slashes";
          p--;
        }
        break;
      case "special authority ignore slashes":
        if (c !== "/" && c !== "\\") {
          state = "authority";
          p--;
        }
        break;
      case "authority":
        if (c === "@") {
          if (atSignSeen) buffer = "%40" + buffer;
          atSignSeen = true;
          for (const cp of buffer) {
            if (cp === ":" && !passwordTokenSeen) {
              passwordTokenSeen = true;
              continue;
            }
            const enc = percentEncodeCodePoint(cp, inUserinfoSet);
            if (passwordTokenSeen) url.password += enc;
            else url.username += enc;
          }
          buffer = "";
        } else if (EOF || c === "/" || c === "?" || c === "#" || (isSpecialScheme(url.scheme) && c === "\\")) {
          if (atSignSeen && buffer === "") return null;
          p -= [...buffer].length + 1;
          buffer = "";
          state = "host";
        } else {
          const run = ascii ? runAt(authorityRun, input, p) : "";
          if (run !== "") {
            buffer += run;
            p += run.length - 1;
          } else buffer += c;
        }
        break;
      case "host":
      case "hostname":
        if (stateOverride && url.scheme === "file") {
          p--;
          state = "file host";
        } else if (c === ":" && !insideBrackets) {
          if (buffer === "") return null;
          if (stateOverride === "hostname") return null;
          const host = parseHost(buffer, !isSpecialScheme(url.scheme));
          if (host === null) return null;
          url.host = host;
          buffer = "";
          state = "port";
        } else if (EOF || c === "/" || c === "?" || c === "#" || (isSpecialScheme(url.scheme) && c === "\\")) {
          p--;
          if (isSpecialScheme(url.scheme) && buffer === "") return null;
          if (stateOverride && buffer === "" && (url.username !== "" || url.password !== "" || url.port !== null)) return "unchanged";
          const host = parseHost(buffer, !isSpecialScheme(url.scheme));
          if (host === null) return null;
          url.host = host;
          buffer = "";
          state = "path start";
          if (stateOverride) return url;
        } else {
          if (c === "[") insideBrackets = true;
          if (c === "]") insideBrackets = false;
          const run = ascii ? runAt(hostRun, input, p) : "";
          if (run !== "") {
            buffer += run;
            p += run.length - 1;
          } else buffer += c;
        }
        break;
      case "port":
        if (!EOF && isASCIIDigit(c)) {
          buffer += c;
        } else if (EOF || c === "/" || c === "?" || c === "#" || (isSpecialScheme(url.scheme) && c === "\\") || stateOverride) {
          if (buffer !== "") {
            const port = parseInt(buffer, 10);
            if (port > 65535) return null;
            url.port = specialSchemes[url.scheme] === port ? null : port;
            buffer = "";
            if (stateOverride) return url;
          }
          if (stateOverride) return "unchanged";
          state = "path start";
          p--;
        } else return null;
        break;
      case "file":
        url.scheme = "file";
        url.host = "";
        if (c === "/" || c === "\\") {
          state = "file slash";
        } else if (base !== null && base.scheme === "file") {
          url.host = base.host;
          url.path = (base.path as string[]).slice();
          url.query = base.query;
          if (c === "?") {
            url.query = "";
            state = "query";
          } else if (c === "#") {
            url.fragment = "";
            state = "fragment";
          } else if (!EOF) {
            url.query = null;
            if (!startsWithWindowsDriveLetter(cps, p)) shortenPath(url);
            else url.path = [];
            state = "path";
            p--;
          }
        } else {
          state = "path";
          p--;
        }
        break;
      case "file slash":
        if (c === "/" || c === "\\") {
          state = "file host";
        } else {
          if (base !== null && base.scheme === "file") {
            url.host = base.host;
            const bp = base.path as string[];
            if (!startsWithWindowsDriveLetter(cps, p) && bp.length > 0 && isWindowsDriveLetter(bp[0], true)) (url.path as string[]).push(bp[0]);
          }
          state = "path";
          p--;
        }
        break;
      case "file host":
        if (EOF || c === "/" || c === "\\" || c === "?" || c === "#") {
          p--;
          if (!stateOverride && isWindowsDriveLetter(buffer)) {
            state = "path";
          } else if (buffer === "") {
            url.host = "";
            if (stateOverride) return url;
            state = "path start";
          } else {
            let host = parseHost(buffer, false);
            if (host === null) return null;
            if (host === "localhost") host = "";
            url.host = host;
            if (stateOverride) return url;
            buffer = "";
            state = "path start";
          }
        } else {
          buffer += c;
        }
        break;
      case "path start":
        if (isSpecialScheme(url.scheme)) {
          state = "path";
          if (c !== "/" && c !== "\\") p--;
        } else if (!stateOverride && c === "?") {
          url.query = "";
          state = "query";
        } else if (!stateOverride && c === "#") {
          url.fragment = "";
          state = "fragment";
        } else if (!EOF) {
          state = "path";
          if (c !== "/") p--;
        } else if (stateOverride && url.host === null) {
          (url.path as string[]).push("");
        }
        break;
      case "path":
        if (EOF || c === "/" || (isSpecialScheme(url.scheme) && c === "\\") || (!stateOverride && (c === "?" || c === "#"))) {
          const path = url.path as string[];
          if (isDoubleDot(buffer)) {
            shortenPath(url);
            if (c !== "/" && !(isSpecialScheme(url.scheme) && c === "\\")) path.push("");
          } else if (isSingleDot(buffer) && c !== "/" && !(isSpecialScheme(url.scheme) && c === "\\")) {
            path.push("");
          } else if (!isSingleDot(buffer)) {
            if (url.scheme === "file" && path.length === 0 && isWindowsDriveLetter(buffer)) buffer = buffer[0] + ":";
            path.push(buffer);
          }
          buffer = "";
          if (c === "?") {
            url.query = "";
            state = "query";
          }
          if (c === "#") {
            url.fragment = "";
            state = "fragment";
          }
        } else {
          const run = ascii ? runAt(pathRun, input, p) : "";
          if (run !== "") {
            buffer += percentEncodeString(run, inPathSet);
            p += run.length - 1;
          } else buffer += percentEncodeCodePoint(c, inPathSet);
        }
        break;
      case "opaque path":
        if (c === "?") {
          url.query = "";
          state = "query";
        } else if (c === "#") {
          url.fragment = "";
          state = "fragment";
        } else if (c === " ") {
          const n = cps[p + 1];
          if (n === "?" || n === "#") url.path += "%20";
          else url.path += " ";
        } else if (!EOF) {
          const run = ascii ? runAt(opaqueRun, input, p) : "";
          if (run !== "") {
            url.path += percentEncodeString(run, inC0ControlSet);
            p += run.length - 1;
          } else url.path += percentEncodeCodePoint(c, inC0ControlSet);
        }
        break;
      case "query":
        if ((!stateOverride && c === "#") || EOF) {
          const set = isSpecialScheme(url.scheme) ? inSpecialQuerySet : inQuerySet;
          url.query = (url.query || "") + percentEncodeString(buffer, set);
          buffer = "";
          if (c === "#") {
            url.fragment = "";
            state = "fragment";
          }
        } else if (!EOF) {
          const end = ascii ? (stateOverride ? -1 : input.indexOf("#", p)) : p + 1;
          const run = ascii ? input.slice(p, end < 0 ? input.length : end) : c;
          buffer += run;
          if (ascii) p += run.length - 1;
        }
        break;
      case "fragment":
        if (!EOF && ascii) {
          url.fragment = (url.fragment || "") + percentEncodeString(input.slice(p), inFragmentSet);
          p = input.length - 1;
        } else if (!EOF) url.fragment = (url.fragment || "") + percentEncodeCodePoint(c, inFragmentSet);
        break;
    }
    if (EOF && p >= cps.length) break;
  }
  return url;
}

function serializePath(url: URLRecord): string {
  if (typeof url.path === "string") return url.path;
  let out = "";
  for (const seg of url.path) out += "/" + seg;
  return out;
}

function serializeURL(url: URLRecord, excludeFragment = false): string {
  let out = url.scheme + ":";
  if (url.host !== null) {
    out += "//";
    if (url.username !== "" || url.password !== "") {
      out += url.username;
      if (url.password !== "") out += ":" + url.password;
      out += "@";
    }
    out += serializeHost(url.host);
    if (url.port !== null) out += ":" + url.port;
  }
  if (url.host === null && typeof url.path !== "string" && url.path.length > 1 && url.path[0] === "") out += "/.";
  out += serializePath(url);
  if (url.query !== null) out += "?" + url.query;
  if (!excludeFragment && url.fragment !== null) out += "#" + url.fragment;
  return out;
}

function serializeOrigin(url: URLRecord): string {
  switch (url.scheme) {
    case "blob": {
      const inner = parseURL(serializePath(url));
      if (inner) {
        if (inner.scheme === "file") return "file://" + (inner.host === null ? "" : serializeHost(inner.host));
        if (inner.scheme !== "blob") return serializeOrigin(inner);
      }
      return "null";
    }
    case "ftps":
      // the engine Bun follows keeps ftps: as a scheme-only origin when no authority follows
      return url.host === null ? "ftps:" : "null";
    case "ftp":
    case "http":
    case "https":
    case "ws":
    case "wss":
      return url.scheme + "://" + serializeHost(url.host) + (url.port !== null ? ":" + url.port : "");
  }
  return "null";
}

function parseURL(input: string, base?: string | URLRecord | null): URLRecord | null {
  let b: URLRecord | null = null;
  if (typeof base === "string") {
    b = basicURLParse(base, null) as URLRecord | null;
    if (b === null) return null;
  } else if (base) {
    b = base;
  }
  const r = basicURLParse(input, b);
  return r === "unchanged" ? null : (r as URLRecord | null);
}

// ---- application/x-www-form-urlencoded

function formURLEncodedParse(input: string): [string, string][] {
  const out: [string, string][] = [];
  for (const seq of input.split("&")) {
    if (seq === "") continue;
    const i = seq.indexOf("=");
    let name = i >= 0 ? seq.slice(0, i) : seq;
    let value = i >= 0 ? seq.slice(i + 1) : "";
    name = name.replace(/\+/g, " ");
    value = value.replace(/\+/g, " ");
    out.push([utf8Decode(percentDecodeString(name)), utf8Decode(percentDecodeString(value))]);
  }
  return out;
}

function formURLEncodedSerialize(list: [string, string][]): string {
  return list.map(([n, v]) => percentEncodeString(n, inFormSet, true) + "=" + percentEncodeString(v, inFormSet, true)).join("&");
}

// ---- URLSearchParams

const paramsSlot = new WeakMap<object, any>();

function paramsOf(o: any): any {
  const p = paramsSlot.get(o);
  if (!p) illegal("URLSearchParams");
  return p;
}

// the URL's query follows the list lazily: a mutation marks it, the next read of the URL serializes once (N appends cost O(N))
function paramsUpdate(p: any) {
  if (p.url === null) return;
  p.dirty = true;
}

function paramsFlush(u: any) {
  const p = paramsSlot.get(u.params);
  if (!p || !p.dirty) return;
  p.dirty = false;
  const s = formURLEncodedSerialize(p.list);
  u.url.query = s === "" ? null : s;
  if (s === "") stripTrailingSpacesFromOpaquePath(u);
}

class URLSearchParams {
  constructor(init: any = "") {
    const p = { list: [] as [string, string][], url: null as any };
    paramsSlot.set(this, p);
    if (isObject(init)) {
      const it = init[$Symbol.iterator];
      if (it !== undefined && it !== null) {
        if (typeof it !== "function") throw new $TypeError("Failed to construct 'URLSearchParams': The provided value is not iterable");
        for (const pair of init) {
          if (!isObject(pair) || typeof pair[$Symbol.iterator] !== "function") throw new $TypeError("Failed to construct 'URLSearchParams': The provided value cannot be converted to a sequence.");
          const xs = [...pair];
          if (xs.length !== 2) throw new $TypeError("Failed to construct 'URLSearchParams': Sequence initializer must only contain pair elements");
          p.list.push([toUSVString(xs[0]), toUSVString(xs[1])]);
        }
      } else {
        for (const k of Reflect.ownKeys(init)) {
          const d = Reflect.getOwnPropertyDescriptor(init, k);
          if (d && d.enumerable && typeof k === "string") p.list.push([toUSVString(k), toUSVString(init[k])]);
        }
      }
    } else {
      let s = toUSVString(init);
      if (s.startsWith("?")) s = s.slice(1);
      p.list = formURLEncodedParse(s);
    }
  }
  get size() {
    return paramsOf(this).list.length;
  }
  append(name: any, value: any) {
    if (arguments.length < 2) throw new $TypeError("Failed to execute 'append' on 'URLSearchParams': 2 arguments required, but only " + arguments.length + " present.");
    const p = paramsOf(this);
    p.list.push([toUSVString(name), toUSVString(value)]);
    paramsUpdate(p);
  }
  delete(name: any, value: any = undefined) {
    if (arguments.length < 1) throw new $TypeError("Failed to execute 'delete' on 'URLSearchParams': 1 argument required, but only 0 present.");
    const p = paramsOf(this);
    const n = toUSVString(name);
    if (value !== undefined) {
      const v = toUSVString(value);
      p.list = p.list.filter(([a, b]: [string, string]) => !(a === n && b === v));
    } else {
      p.list = p.list.filter(([a]: [string, string]) => a !== n);
    }
    paramsUpdate(p);
  }
  get(name: any) {
    if (arguments.length < 1) throw new $TypeError("Failed to execute 'get' on 'URLSearchParams': 1 argument required, but only 0 present.");
    const n = toUSVString(name);
    const e = paramsOf(this).list.find(([a]: [string, string]) => a === n);
    return e ? e[1] : null;
  }
  getAll(name: any) {
    if (arguments.length < 1) throw new $TypeError("Failed to execute 'getAll' on 'URLSearchParams': 1 argument required, but only 0 present.");
    const n = toUSVString(name);
    return paramsOf(this).list.filter(([a]: [string, string]) => a === n).map(([, b]: [string, string]) => b);
  }
  has(name: any, value: any = undefined) {
    if (arguments.length < 1) throw new $TypeError("Failed to execute 'has' on 'URLSearchParams': 1 argument required, but only 0 present.");
    const n = toUSVString(name);
    const v = value === undefined ? undefined : toUSVString(value);
    return paramsOf(this).list.some(([a, b]: [string, string]) => a === n && (v === undefined || b === v));
  }
  set(name: any, value: any) {
    if (arguments.length < 2) throw new $TypeError("Failed to execute 'set' on 'URLSearchParams': 2 arguments required, but only " + arguments.length + " present.");
    const p = paramsOf(this);
    const n = toUSVString(name), v = toUSVString(value);
    const i = p.list.findIndex(([a]: [string, string]) => a === n);
    if (i < 0) p.list.push([n, v]);
    else {
      p.list[i] = [n, v];
      p.list = p.list.filter(([a]: [string, string], j: number) => j <= i || a !== n);
    }
    paramsUpdate(p);
  }
  sort() {
    const p = paramsOf(this);
    const cmp = (a: string, b: string) => {
      for (let i = 0; i < Math.min(a.length, b.length); i++) {
        if (a.charCodeAt(i) !== b.charCodeAt(i)) return a.charCodeAt(i) - b.charCodeAt(i);
      }
      return a.length - b.length;
    };
    p.list = p.list.map((x: any, i: number) => [x, i]).sort((x: any, y: any) => cmp(x[0][0], y[0][0]) || x[1] - y[1]).map((x: any) => x[0]);
    paramsUpdate(p);
  }
  forEach(callback: any, thisArg: any = undefined) {
    const p = paramsOf(this);
    if (typeof callback !== "function") throw new $TypeError("Failed to execute 'forEach' on 'URLSearchParams': The callback provided as parameter 1 is not a function.");
    for (let i = 0; i < p.list.length; i++) {
      const [k, v] = p.list[i];
      $apply(callback, thisArg, [v, k, this]);
    }
  }
  entries() {
    return pairIterator(this, paramsOf(this), "entries", "URLSearchParams Iterator");
  }
  keys() {
    return pairIterator(this, paramsOf(this), "keys", "URLSearchParams Iterator");
  }
  values() {
    return pairIterator(this, paramsOf(this), "values", "URLSearchParams Iterator");
  }
  toString() {
    return formURLEncodedSerialize(paramsOf(this).list);
  }
}
$defineProperty(URLSearchParams.prototype, $Symbol.iterator, { value: URLSearchParams.prototype.entries, writable: true, configurable: true });
idlEnumerable(URLSearchParams);
setToStringTag(URLSearchParams, "URLSearchParams");

// Web IDL's pair iterators: over a record's list (live: the index into the current list), one prototype per tag
const IteratorPrototype = Object.getPrototypeOf(Object.getPrototypeOf([][$Symbol.iterator]()));
const pairIteratorProtos = new Map<string, any>();
const pairIterSlot = new WeakMap<object, any>();

function pairIterator(target: any, rec: any, kind: string, tag: string, listOf?: (r: any) => any[]): any {
  let proto = pairIteratorProtos.get(tag);
  if (!proto) {
    proto = Object.create(IteratorPrototype);
    $defineProperty(proto, "next", {
      value: function next(this: any) {
        const st = pairIterSlot.get(this);
        if (!st || st.tag !== tag) throw new $TypeError("Illegal invocation: not a " + tag);
        const list = st.listOf(st.rec);
        if (st.index >= list.length) return { value: undefined, done: true };
        const [k, v] = list[st.index++];
        return { value: st.kind === "keys" ? k : st.kind === "values" ? v : [k, v], done: false };
      },
      writable: true, enumerable: true, configurable: true,
    });
    $defineProperty(proto, $Symbol.toStringTag, { value: tag, configurable: true });
    pairIteratorProtos.set(tag, proto);
  }
  const it = Object.create(proto);
  pairIterSlot.set(it, { rec, kind, index: 0, tag, listOf: listOf || ((r: any) => r.list) });
  return it;
}

// ---- URL

const urlSlot = new WeakMap<object, any>();

function urlOf(o: any): any {
  const u = urlSlot.get(o);
  if (!u) illegal("URL");
  if (u.params) paramsFlush(u);
  return u;
}

function stripTrailingSpacesFromOpaquePath(u: any) {
  const url = u.url;
  if (typeof url.path !== "string") return;
  if (url.fragment !== null) return;
  if (url.query !== null) return;
  url.path = url.path.replace(/ +$/, "");
}

function initURL(self: any, rec: URLRecord) {
  const u = { url: rec, params: null as any };
  urlSlot.set(self, u);
  const params = Object.create(URLSearchParams.prototype);
  const p = { list: rec.query ? formURLEncodedParse(rec.query) : [], url: u };
  paramsSlot.set(params, p);
  u.params = params;
}

function setQueryList(u: any) {
  paramsSlot.get(u.params).list = u.url.query ? formURLEncodedParse(u.url.query) : [];
}

function cannotHaveUsernamePasswordPort(url: URLRecord) {
  return url.host === null || url.host === "" || url.scheme === "file";
}

function invalidURL(input: string, base?: string): any {
  const e = new $TypeError("Invalid URL");
  $defineProperty(e, "code", { value: "ERR_INVALID_URL", writable: true, configurable: true, enumerable: true });
  $defineProperty(e, "input", { value: input, writable: true, configurable: true, enumerable: true });
  if (base !== undefined) $defineProperty(e, "base", { value: base, writable: true, configurable: true, enumerable: true });
  return e;
}

function missingURLArg(): any {
  const m = new $TypeError("The \"url\" argument must be specified");
  $defineProperty(m, "code", { value: "ERR_MISSING_ARGS", writable: true, configurable: true, enumerable: true });
  return m;
}

class URL {
  constructor(url: any, base: any = undefined) {
    if (arguments.length === 0) throw missingURLArg();
    const s = toUSVString(url);
    const b = base === undefined ? undefined : toUSVString(base);
    const rec = parseURL(s, b === undefined ? null : b);
    if (rec === null) throw invalidURL(s, b);
    initURL(this, rec);
  }
  static parse(url: any, base: any = undefined) {
    if (arguments.length === 0) throw missingURLArg();
    const rec = parseURL(toUSVString(url), base === undefined ? null : toUSVString(base));
    if (rec === null) return null;
    const o = Object.create(URL.prototype);
    initURL(o, rec);
    return o;
  }
  static canParse(url: any, base: any = undefined) {
    if (arguments.length === 0) throw missingURLArg();
    return parseURL(toUSVString(url), base === undefined ? null : toUSVString(base)) !== null;
  }
  static createObjectURL(obj: any) {
    if (!isBlob(obj)) throw new $TypeError("Failed to execute 'createObjectURL' on 'URL': Overload resolution failed.");
    const id = "blob:nodedata:" + randomUUIDString();
    blobURLStore.set(id, obj);
    return id;
  }
  static revokeObjectURL(url: any) {
    // an id is always "blob:..."; the prefix is judged first so a huge string is not walked
    if (typeof url === "string" && !url.startsWith("blob:")) return;
    blobURLStore.delete(toUSVString(url));
  }
  get href() {
    return serializeURL(urlOf(this).url);
  }
  set href(v: any) {
    const u = urlOf(this);
    const rec = parseURL(toUSVString(v));
    if (rec === null) throw invalidURL(toUSVString(v));
    u.url = rec;
    setQueryList(u);
  }
  toString() {
    return serializeURL(urlOf(this).url);
  }
  toJSON() {
    return serializeURL(urlOf(this).url);
  }
  get origin() {
    return serializeOrigin(urlOf(this).url);
  }
  get protocol() {
    return urlOf(this).url.scheme + ":";
  }
  set protocol(v: any) {
    const u = urlOf(this);
    basicURLParse(toUSVString(v) + ":", null, u.url, "scheme start");
  }
  get username() {
    return urlOf(this).url.username;
  }
  set username(v: any) {
    const u = urlOf(this);
    if (cannotHaveUsernamePasswordPort(u.url)) return;
    u.url.username = percentEncodeString(toUSVString(v), inUserinfoSet);
  }
  get password() {
    return urlOf(this).url.password;
  }
  set password(v: any) {
    const u = urlOf(this);
    if (cannotHaveUsernamePasswordPort(u.url)) return;
    u.url.password = percentEncodeString(toUSVString(v), inUserinfoSet);
  }
  get host() {
    const url = urlOf(this).url;
    if (url.host === null) return "";
    return serializeHost(url.host) + (url.port === null ? "" : ":" + url.port);
  }
  set host(v: any) {
    const u = urlOf(this);
    if (typeof u.url.path === "string") return;
    const copy = { ...u.url, path: (u.url.path as string[]).slice() };
    const r = basicURLParse(toUSVString(v), null, copy, "host");
    if (r && r !== "unchanged") u.url = r;
  }
  get hostname() {
    const url = urlOf(this).url;
    return url.host === null ? "" : serializeHost(url.host);
  }
  set hostname(v: any) {
    const u = urlOf(this);
    if (typeof u.url.path === "string") return;
    const copy = { ...u.url, path: (u.url.path as string[]).slice() };
    const r = basicURLParse(toUSVString(v), null, copy, "hostname");
    if (r && r !== "unchanged") u.url = r;
  }
  get port() {
    const p = urlOf(this).url.port;
    return p === null ? "" : $String(p);
  }
  set port(v: any) {
    const u = urlOf(this);
    if (cannotHaveUsernamePasswordPort(u.url)) return;
    const s = toUSVString(v);
    if (s === "") {
      u.url.port = null;
      return;
    }
    const copy = { ...u.url };
    const r = basicURLParse(s, null, copy, "port");
    if (r && r !== "unchanged") u.url = r;
  }
  get pathname() {
    return serializePath(urlOf(this).url);
  }
  set pathname(v: any) {
    const u = urlOf(this);
    if (typeof u.url.path === "string") return;
    const copy = { ...u.url, path: [] as string[] };
    const r = basicURLParse(toUSVString(v), null, copy, "path start");
    if (r && r !== "unchanged") u.url = r;
  }
  get search() {
    const q = urlOf(this).url.query;
    return q === null || q === "" ? "" : "?" + q;
  }
  set search(v: any) {
    const u = urlOf(this);
    let s = toUSVString(v);
    if (s === "") {
      u.url.query = null;
      paramsSlot.get(u.params).list = [];
      stripTrailingSpacesFromOpaquePath(u);
      return;
    }
    if (s.startsWith("?")) s = s.slice(1);
    u.url.query = "";
    basicURLParse(s, null, u.url, "query");
    setQueryList(u);
  }
  get searchParams() {
    const u = urlSlot.get(this);
    if (!u) illegal("URL");
    return u.params;
  }
  get hash() {
    const f = urlOf(this).url.fragment;
    return f === null || f === "" ? "" : "#" + f;
  }
  set hash(v: any) {
    const u = urlOf(this);
    let s = toUSVString(v);
    if (s === "") {
      u.url.fragment = null;
      stripTrailingSpacesFromOpaquePath(u);
      return;
    }
    if (s.startsWith("#")) s = s.slice(1);
    u.url.fragment = "";
    basicURLParse(s, null, u.url, "fragment");
  }
}
idlEnumerable(URL);
setToStringTag(URL, "URL");

const kInspect = $Symbol.for("nodejs.util.inspect.custom");

// URLContext: ada's component offsets of the serialized href (what util.inspect shows with showHidden)
class URLContext {
  href = "";
  protocol_end = 0;
  username_end = 0;
  host_start = 0;
  host_end = 0;
  pathname_start = 0;
  search_start = 0;
  hash_start = 0;
  port = 0;
  scheme_type = 1;
}

function urlContext(rec: URLRecord): URLContext {
  const c = new URLContext();
  for (const [name, field] of [["hasPort", "port"], ["hasSearch", "search_start"], ["hasHash", "hash_start"]] as const) {
    $defineProperty(c, name, { get() { return (c as any)[field] !== 0xffffffff; }, configurable: true, enumerable: false });
  }
  c.href = serializeURL(rec);
  const pe = rec.scheme.length + 1;
  c.protocol_end = pe;
  let at = pe;
  if (rec.host !== null) {
    at = pe + 2;
    c.username_end = at + rec.username.length;
    let hs = c.username_end;
    if (rec.password !== "") hs += 1 + rec.password.length;
    c.host_start = hs;
    const hasCred = rec.username !== "" || rec.password !== "";
    c.host_end = hs + (hasCred ? 1 : 0) + serializeHost(rec.host).length;
    at = c.host_end;
    if (rec.port !== null) at += 1 + String(rec.port).length;
  } else {
    c.username_end = c.host_start = c.host_end = pe;
  }
  c.port = rec.port === null ? 0xffffffff : rec.port;
  if (rec.host === null && typeof rec.path !== "string" && rec.path.length > 1 && rec.path[0] === "") at += 2;
  c.pathname_start = at;
  at += serializePath(rec).length;
  c.search_start = rec.query !== null ? at : 0xffffffff;
  if (rec.query !== null) at += 1 + rec.query.length;
  c.hash_start = rec.fragment !== null ? at : 0xffffffff;
  const t: any = { http: 0, https: 2, ws: 3, ftp: 4, wss: 5, file: 6 };
  c.scheme_type = t[rec.scheme] === undefined ? 1 : t[rec.scheme];
  return c;
}

// the strings as util.inspect quotes them: single quotes, else double, else backtick; the usual escapes
function inspectString(v: string): string {
  let q = "'";
  if (v.includes("'")) {
    if (!v.includes('"')) q = '"';
    else if (!v.includes("`") && !v.includes("${")) q = "`";
  }
  let out = q;
  for (const ch of v) {
    const c = ch.codePointAt(0)!;
    if (ch === q || ch === "\\") out += "\\" + ch;
    else if (ch === "\n") out += "\\n";
    else if (ch === "\t") out += "\\t";
    else if (ch === "\r") out += "\\r";
    else if (ch === "\b") out += "\\b";
    else if (ch === "\f") out += "\\f";
    else if (ch === "\v") out += "\\v";
    else if (c < 0x20 || c === 0x7f) out += "\\x" + (c < 16 ? "0" : "") + c.toString(16).toUpperCase();
    else out += ch;
  }
  return out + q;
}

function inspectURLSearchParams(p: any, depth: any, breakLength: number): string {
  if (typeof depth === "number" && depth < 0) return "[Object]";
  const output = p.list.map(([k, v]: [string, string]) => inspectString(k) + " => " + inspectString(v));
  const length = output.reduce((prev: number, cur: string) => prev + cur.length + 2, -2);
  if (length > breakLength) return "URLSearchParams {\n  " + output.join(",\n  ") + " }";
  if (output.length) return "URLSearchParams { " + output.join(", ") + " }";
  return "URLSearchParams {}";
}

$defineProperty(URL.prototype, kInspect, {
  value: function (this: any, depth: any, opts: any) {
    // a receiver that is not a URL (its prototype, another object, none) gets itself back (Bun's inspect.test.js, "native
    // inspect.custom functions return undefined when called without a receiver")
    if (!isObject(this) || !urlSlot.has(this)) return this;
    const u = urlOf(this);
    if (typeof depth === "number" && depth < 0) return this;
    const bl = opts && typeof opts.breakLength === "number" ? opts.breakLength : 80;
    const rows: string[] = [];
    for (const k of ["href", "origin", "protocol", "username", "password", "host", "hostname", "port", "pathname", "search"]) {
      rows.push(k + ": " + inspectString(this[k]));
    }
    rows.push("searchParams: " + inspectURLSearchParams(u.params && paramsSlot.get(u.params), typeof depth === "number" ? depth - 1 : depth, bl));
    rows.push("hash: " + inspectString(this.hash));
    if (opts && opts.showHidden) {
      const c: any = urlContext(u.url);
      const inner = ["href", "protocol_end", "username_end", "host_start", "host_end", "pathname_start", "search_start", "hash_start", "port", "scheme_type"]
        .map((k) => k + ": " + (k === "href" ? inspectString(c[k]) : String(c[k])));
      inner.push("[hasPort]: [Getter]", "[hasSearch]: [Getter]", "[hasHash]: [Getter]");
      rows.push("Symbol(context): URLContext {\n    " + inner.join(",\n    ") + "\n  }");
    }
    return "URL {\n  " + rows.join(",\n  ") + "\n}";
  },
  writable: true, configurable: true, enumerable: false,
});

$defineProperty(URLSearchParams.prototype, kInspect, {
  value: function (this: any, depth: any, opts: any) {
    if (!isObject(this) || !paramsSlot.has(this)) return this;
    return inspectURLSearchParams(paramsOf(this), depth, opts && typeof opts.breakLength === "number" ? opts.breakLength : 80);
  },
  writable: true, configurable: true, enumerable: false,
});

function randomUUIDString(): string {
  const b = native.random(16);
  b[6] = (b[6] & 0x0f) | 0x40;
  b[8] = (b[8] & 0x3f) | 0x80;
  const h = Array.from(b, (x: number) => (x < 16 ? "0" : "") + x.toString(16)).join("");
  return h.slice(0, 8) + "-" + h.slice(8, 12) + "-" + h.slice(12, 16) + "-" + h.slice(16, 20) + "-" + h.slice(20);
}

exported("URL", URL);
exported("URLSearchParams", URLSearchParams);
