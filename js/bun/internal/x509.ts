// X509Certificate (doc/js/SPEC.md §17.2's JS10.15) as Node's documentation states it (crypto.md's class X509Certificate) and
// the legacy certificate object of node:tls (tls.md's "Certificate object"): over the natives of node_x509.go
// (arbace:native/x509), which read the certificate with Go's crypto/x509 and print its names, extensions, dates and
// fingerprints as Node does. checkHost, checkEmail and checkIP match as OpenSSL's X509_check_host, X509_check_email and
// X509_check_ip do (the subjectAltName's names first, the subject's only without them; wildcards in the leftmost label).
// publicKey is a KeyObject-shaped object (node:crypto's asymmetric keys are not provided: its type, its key type and its
// export as SPKI). Arbace's own, from the documentation.
import { Buffer } from "node:buffer";
import xn from "arbace:native/x509";
import { argType, nodeError } from "arbace:layer/internal/errors";

const kDer = Symbol("arbace.x509.der");
const kInfo = Symbol("arbace.x509.info");

function infoOf(c: any): any {
  if (!c || !c[kDer]) throw nodeError(TypeError, "ERR_INVALID_THIS", "Value of \"this\" must be of type X509Certificate");
  return (c[kInfo] ??= xn.info(c[kDer]));
}

function pem(label: string, der: Uint8Array): string {
  const b = Buffer.from(der.buffer, der.byteOffset, der.byteLength).toString("base64");
  let out = "-----BEGIN " + label + "-----\n";
  for (let i = 0; i < b.length; i += 64) out += b.slice(i, i + 64) + "\n";
  return out + "-----END " + label + "-----\n";
}

const buf = (u: Uint8Array) => Buffer.from(u.buffer, u.byteOffset, u.byteLength);

// legacyObject is tls.md's certificate object of a DER certificate (getPeerCertificate's, toLegacyObject's).
export function legacyObject(der: Uint8Array): any {
  const info = xn.info(der);
  return legacyOf(info);
}

function legacyOf(info: any): any {
  const o = Object.assign({}, info.legacy);
  if ("pubkey" in o) o.pubkey = buf(info.spki);
  o.raw = buf(info.raw);
  for (const k of Object.keys(o)) if (o[k] === undefined) delete o[k];
  return o;
}

// hostMatch is X509_check_host's match of a host against a certificate's name, OpenSSL's rules as Node applies them
// (fetch.tls.wildcard.test.ts's "checkHost options"): a pattern whose bytes are not LDH, "*" and "." in labels without a
// boundary hyphen is compared literally (case folded, no trailing dot stripped); else a "*" in its leftmost label (whole, or
// at an edge of the label when partial wildcards are allowed, never in a label starting "xn--", the pattern keeping at least
// two labels after it) stands for a non-empty run of letters, digits and "-" (and "." with multi-label wildcards for a whole
// "*"), a partial one never in a host label starting "xn--". A host starting with "." (OpenSSL's subdomain form) matches a
// name ending with it, its stripped part one label with singleLabelSubdomains.
const eqNoCase = (a: string, b: string) => a.length === b.length && a.replace(/[A-Z]+/g, c => c.toLowerCase()) === b.replace(/[A-Z]+/g, c => c.toLowerCase());

function validStarPattern(p: string): boolean {
  let atStart = true, hyphen = false;
  for (const c of p) {
    if (c === ".") {
      if (atStart || hyphen) return false;
      atStart = true;
    } else if (c === "-") {
      if (atStart) return false;
      hyphen = true;
    } else if (c === "*") atStart = false;
    else if (/^[A-Za-z0-9]$/.test(c)) (atStart = false), (hyphen = false);
    else return false;
  }
  return !atStart && !hyphen;
}

function hostMatch(host: string, pattern: string, opts: any): boolean {
  if (host.length > 1 && host[0] === ".") {
    if (pattern.length < host.length || pattern.includes("\0")) return false;
    const skip = pattern.slice(0, pattern.length - host.length);
    if (opts.singleLabelSubdomains === true && skip.includes(".")) return false;
    return eqNoCase(pattern.slice(skip.length), host);
  }
  if (!pattern) return false;
  if (!validStarPattern(pattern)) return eqNoCase(pattern, host);
  const dot = pattern.indexOf(".");
  const first = dot < 0 ? pattern : pattern.slice(0, dot), rest = dot < 0 ? "" : pattern.slice(dot + 1);
  const star = first.indexOf("*");
  if (star < 0 || opts.wildcards === false) return eqNoCase(pattern, host);
  const prefix = first.slice(0, star), suffix = first.slice(star + 1);
  const full = prefix === "" && suffix === "";
  if (suffix.includes("*") || /^xn--/i.test(first) || !rest.includes(".") || (opts.partialWildcards === false && !full) || (prefix !== "" && suffix !== "")) {
    return eqNoCase(pattern, host);
  }
  const multi = opts.multiLabelWildcards === true && full;
  let hostFirst: string;
  if (multi) {
    const cut = host.length - rest.length - 1;
    if (cut < 0 || host[cut] !== "." || !eqNoCase(host.slice(cut + 1), rest)) return false;
    hostFirst = host.slice(0, cut);
  } else {
    const end = host.indexOf(".");
    if (!eqNoCase(end < 0 ? "" : host.slice(end + 1), rest)) return false;
    hostFirst = end < 0 ? host : host.slice(0, end);
  }
  if (hostFirst === "" || prefix.length + suffix.length > hostFirst.length) return false;
  if (!eqNoCase(prefix, hostFirst.slice(0, prefix.length)) || !eqNoCase(suffix, hostFirst.slice(hostFirst.length - suffix.length))) return false;
  const span = hostFirst.slice(prefix.length, hostFirst.length - suffix.length);
  if (!(multi ? /^[A-Za-z0-9.-]*$/ : /^[A-Za-z0-9-]*$/).test(span)) return false;
  return full || !/^xn--/i.test(hostFirst);
}

function checkOpts(options: any): any {
  if (options === undefined) return {};
  if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
  const subject = options.subject ?? "default";
  if (subject !== "default" && subject !== "always" && subject !== "never") {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.subject' must be one of: 'default', 'always', 'never'. Received '" + subject + "'");
  }
  return options;
}

function publicKeyOf(info: any): any {
  if (info.keyError) {
    throw nodeError(Error, info.keyError, "error:0B000074:X509 certificate routines:OPENSSL_internal:PUBLIC_KEY_DECODE_ERROR");
  }
  const spki = buf(info.spki);
  const key: any = Object.create(null);
  Object.defineProperties(key, {
    type: { value: "public", enumerable: true },
    asymmetricKeyType: { value: info.keyType, enumerable: true },
    export: {
      value(options: any = {}) {
        if (options.format === "pem") return pem("PUBLIC KEY", spki);
        return Buffer.from(spki);
      },
    },
    equals: { value(other: any) { return !!other && typeof other.export === "function" && Buffer.from(other.export({ type: "spki", format: "der" })).equals(spki); } },
    [Symbol.toStringTag]: { value: "KeyObject" },
  });
  return key;
}

export class X509Certificate {
  constructor(buffer: any) {
    if (typeof buffer !== "string" && !ArrayBuffer.isView(buffer) && !(buffer instanceof ArrayBuffer)) {
      throw argType("buffer", "an instance of ArrayBuffer, Buffer, TypedArray, or DataView", buffer);
    }
    Object.defineProperty(this, kDer, { value: xn.parse(buffer) });
  }
  get ca(): boolean { return infoOf(this).ca; }
  get fingerprint(): string { return infoOf(this).fingerprint; }
  get fingerprint256(): string { return infoOf(this).fingerprint256; }
  get fingerprint512(): string { return infoOf(this).fingerprint512; }
  get infoAccess(): string | undefined { return infoOf(this).infoAccess; }
  get issuer(): string | undefined { return infoOf(this).issuer; }
  get issuerCertificate(): any { infoOf(this); return undefined; }
  get keyUsage(): string[] | undefined { const k = infoOf(this).keyUsage; return k ? [...k] : undefined; }
  get publicKey(): any { return publicKeyOf(infoOf(this)); }
  get raw(): any { return Buffer.from(infoOf(this).raw); }
  get serialNumber(): string { return infoOf(this).serialNumber; }
  get subject(): string | undefined { return infoOf(this).subject; }
  get subjectAltName(): string | undefined { return infoOf(this).subjectAltName; }
  get validFrom(): string { return infoOf(this).validFrom; }
  get validTo(): string { return infoOf(this).validTo; }
  get validFromDate(): Date { return new Date(infoOf(this).validFromMs); }
  get validToDate(): Date { return new Date(infoOf(this).validToMs); }

  checkHost(name: any, options?: any): string | undefined {
    if (typeof name !== "string") throw argType("name", "of type string", name);
    const info = infoOf(this);
    const o = checkOpts(options);
    const dns = info.names.filter((n: string[]) => n[0] === "dns").map((n: string[]) => n[1]);
    for (const d of dns) if (hostMatch(name, d, o)) return d;
    if (o.subject === "never" || (dns.length > 0 && o.subject !== "always")) return undefined;
    for (const cn of info.subjectCN) if (hostMatch(name, cn, o)) return cn;
    return undefined;
  }

  checkEmail(email: any, options?: any): string | undefined {
    if (typeof email !== "string") throw argType("email", "of type string", email);
    const info = infoOf(this);
    const o = checkOpts(options);
    const same = (a: string, b: string) => {
      const i = a.lastIndexOf("@"), j = b.lastIndexOf("@");
      return i >= 0 && j >= 0 && a.slice(0, i) === b.slice(0, j) && a.slice(i + 1).toLowerCase() === b.slice(j + 1).toLowerCase();
    };
    const emails = info.names.filter((n: string[]) => n[0] === "email").map((n: string[]) => n[1]);
    for (const e of emails) if (same(email, e)) return email;
    if (o.subject === "never" || (emails.length > 0 && o.subject !== "always")) return undefined;
    for (const e of info.subjectEmail) if (same(email, e)) return email;
    return undefined;
  }

  checkIP(ip: any): string | undefined {
    if (typeof ip !== "string") throw argType("ip", "of type string", ip);
    const info = infoOf(this);
    const norm = (a: string) => {
      if (!a.includes(":")) return a;
      try {
        return new URL("http://[" + a + "]/").hostname;
      } catch {
        return a;
      }
    };
    for (const n of info.names) if (n[0] === "ip" && norm(n[1]) === norm(ip)) return ip;
    return undefined;
  }

  checkIssued(other: any): boolean {
    if (!(other instanceof X509Certificate)) throw argType("otherCert", "an instance of X509Certificate", other);
    return xn.issued((this as any)[kDer], (other as any)[kDer]);
  }

  checkPrivateKey(_key: any): boolean {
    throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The X509Certificate.checkPrivateKey method is not implemented (Arbace's Bun layer: node:crypto's private keys are not provided)");
  }

  verify(publicKey: any): boolean {
    if (!publicKey || typeof publicKey.export !== "function" || publicKey.type !== "public") {
      throw argType("pkey", "an instance of KeyObject", publicKey);
    }
    return xn.verify((this as any)[kDer], publicKey.export({ type: "spki", format: "der" }));
  }

  toJSON(): string { return this.toString(); }
  toLegacyObject(): any { return legacyOf(infoOf(this)); }
  toString(): string { return pem("CERTIFICATE", infoOf(this).raw); }
  get [Symbol.toStringTag]() { return "X509Certificate"; }
}

// the getters as Bun has them: enumerable and configurable accessors of the prototype
for (const name of Object.getOwnPropertyNames(X509Certificate.prototype)) {
  const d = Object.getOwnPropertyDescriptor(X509Certificate.prototype, name)!;
  if (d.get) Object.defineProperty(X509Certificate.prototype, name, { get: d.get, set: undefined, enumerable: true, configurable: true });
}

export default { X509Certificate, legacyObject };
