// checkServerIdentity and its check below are ported from Node's lib/tls.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// node:tls (doc/js/SPEC.md §17.2's JS10.15) as Node's documentation states it (tls.md): TLSSocket (a node:net Socket whose
// bytes are TLS's: 'secureConnect', authorized and authorizationError, alpnProtocol, servername, getPeerCertificate with its
// issuer chain, getProtocol, getCipher, encrypted), connect (to a port, or over a socket or any Duplex given as socket),
// Server and createServer (node:net's Server whose connections are TLS sockets: 'secureConnection', 'tlsClientError',
// addContext, setSecureContext, SNICallback), createSecureContext and SecureContext, checkServerIdentity (RFC 6125's
// matching: the subjectAltName's names, else the subject's CN; a wildcard in the leftmost label), rootCertificates (Mozilla's
// roots as Go's x509roots bundle carries them, frozen), getCACertificates, getCiphers, convertALPNProtocols and the defaults.
// Over the natives of node_tls.go (arbace:native/nodetls): Go's crypto/tls on node:net's sockets, the loopback alone
// (JSS75 (a)); a client trusts its ca alone (no system store). The rest is Arbace's own, from the documentation.
import net from "node:net";
import { Buffer } from "node:buffer";
import nt from "arbace:native/nodetls";
import nn from "arbace:native/nodenet";
import { legacyObject, X509Certificate } from "arbace:layer/internal/x509";
import { argType, nodeError, nextTick } from "arbace:layer/internal/errors";

const I: any = (net.Socket as any)[Symbol.for("arbace.net.internal")];
const { kId, kOnEvent } = I;
const g: any = globalThis;

export const CLIENT_RENEG_LIMIT = 3;
export const CLIENT_RENEG_WINDOW = 600;
export const DEFAULT_ECDH_CURVE = "auto";
export const DEFAULT_MIN_VERSION = "TLSv1.2";
export const DEFAULT_MAX_VERSION = "TLSv1.3";
export const DEFAULT_CIPHERS =
  "TLS_AES_256_GCM_SHA384:TLS_CHACHA20_POLY1305_SHA256:TLS_AES_128_GCM_SHA256:ECDHE-RSA-AES128-GCM-SHA256:" +
  "ECDHE-ECDSA-AES128-GCM-SHA256:ECDHE-RSA-AES256-GCM-SHA384:ECDHE-ECDSA-AES256-GCM-SHA384:ECDHE-RSA-CHACHA20-POLY1305:" +
  "ECDHE-ECDSA-CHACHA20-POLY1305:ECDHE-RSA-AES128-SHA:ECDHE-ECDSA-AES128-SHA:ECDHE-RSA-AES256-SHA:ECDHE-ECDSA-AES256-SHA:" +
  "AES128-GCM-SHA256:AES256-GCM-SHA384:AES128-SHA:AES256-SHA";

export const rootCertificates: string[] = nt.rootCertificates();

let defaultCA: string[] | null = null;

export function getCACertificates(type: any = "default"): string[] {
  if (typeof type !== "string") throw argType("type", "of type string", type);
  switch (type) {
    case "default":
      return defaultCA ? [...defaultCA] : [...rootCertificates];
    case "bundled":
      return [...rootCertificates];
    case "system":
    case "extra":
      return [];
  }
  throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'type' must be one of: 'default', 'system', 'bundled', 'extra'. Received '" + type + "'");
}

export function setDefaultCACertificates(certs: any): void {
  if (!Array.isArray(certs)) throw argType("certs", "an instance of Array", certs);
  defaultCA = certs.map(c => (typeof c === "string" ? c : Buffer.from(c).toString()));
}

// getCiphers: the suites Go's crypto/tls offers, by OpenSSL's names, lowercased
export function getCiphers(): string[] {
  return [
    "aes128-gcm-sha256", "aes128-sha", "aes256-gcm-sha384", "aes256-sha", "ecdhe-ecdsa-aes128-gcm-sha256",
    "ecdhe-ecdsa-aes128-sha", "ecdhe-ecdsa-aes256-gcm-sha384", "ecdhe-ecdsa-aes256-sha", "ecdhe-ecdsa-chacha20-poly1305",
    "ecdhe-rsa-aes128-gcm-sha256", "ecdhe-rsa-aes128-sha", "ecdhe-rsa-aes256-gcm-sha384", "ecdhe-rsa-aes256-sha",
    "ecdhe-rsa-chacha20-poly1305", "tls_aes_128_gcm_sha256", "tls_aes_256_gcm_sha384", "tls_chacha20_poly1305_sha256",
  ];
}

// alpnList is ALPNProtocols as names: an array of strings or buffers, or the wire form (length-prefixed names)
function alpnList(v: any): string[] | null {
  if (v == null) return null;
  if (Array.isArray(v)) return v.map(p => (typeof p === "string" ? p : Buffer.from(p).toString("latin1")));
  if (ArrayBuffer.isView(v) || v instanceof ArrayBuffer) {
    const b = Buffer.from(v as any);
    const out: string[] = [];
    for (let i = 0; i < b.length; ) {
      const n = b[i];
      out.push(b.subarray(i + 1, i + 1 + n).toString("latin1"));
      i += n + 1;
    }
    return out;
  }
  throw argType("options.ALPNProtocols", "an Array, Buffer, TypedArray, or DataView", v);
}

export function convertALPNProtocols(protocols: any, out: any): void {
  if (Array.isArray(protocols)) {
    const parts: Buffer[] = [];
    for (const p of protocols) {
      const b = Buffer.from(p);
      if (b.length > 255) throw nodeError(RangeError, "ERR_OUT_OF_RANGE", "The byte length of the protocol at index 0 exceeds the maximum length. It must be <= 255. Received " + b.length);
      parts.push(Buffer.from([b.length]), b);
    }
    out.ALPNProtocols = Buffer.concat(parts);
  } else if (ArrayBuffer.isView(protocols)) {
    out.ALPNProtocols = Buffer.from(protocols as any);
  }
}

// ---- contexts ----------------------------------------------------------------------------------------------------------

export function SecureContext(this: any, options?: any): any {
  if (!(this instanceof SecureContext)) return new (SecureContext as any)(options);
  this._opts = options || {};
  // the handle Bun's upgradeTLS takes as its secureContext (JS11.4 last-S): it leads back to this context
  this.context = { [Symbol.for("arbace.tls.secureContext")]: this };
  this._serverIds = new Map();
}

function serverIdOf(ctx: any, base?: any): number {
  const key = base ?? null;
  let id = ctx._serverIds.get(key);
  if (id === undefined) {
    const b = base || {};
    id = nt.serverContext({ ALPNProtocols: b.ALPNProtocols, requestCert: b.requestCert, rejectUnauthorized: b.rejectUnauthorized, ...ctx._opts }, undefined);
    ctx._serverIds.set(key, id);
  }
  return id;
}

export function createSecureContext(options?: any): any {
  const o = options == null ? {} : options;
  if (typeof o !== "object") throw argType("options", "of type object", o);
  const ctx = new (SecureContext as any)(o);
  ctx._serverIds.set(null, nt.serverContext(o, undefined));
  nt.clientContext(sniOptions(o), true);
  return ctx;
}

// sniName: SNI is a C string, so as in Node.js it ends at a NUL (the native configuration refuses a NUL in its server name);
// checkServerIdentity still gets the whole servername. This and checkServerIdentity's host name guard follow Bun's
// src/js/node/tls.ts (oven-sh/bun at a7733435cf40; MIT: LICENSE.md, "Bun")
function sniName(n: any): any {
  if (typeof n !== "string") return n;
  const i = n.indexOf("\0");
  return i < 0 ? n : n.slice(0, i);
}

function sniOptions(o: any): any {
  return sniName(o.servername) === o.servername ? o : { ...o, servername: sniName(o.servername) };
}

function rejectDefault(o: any): boolean {
  if (o.rejectUnauthorized !== undefined) return o.rejectUnauthorized !== false;
  const v = g.process?.env?.NODE_TLS_REJECT_UNAUTHORIZED;
  return v !== "0";
}

function clientOptions(o: any): any {
  if (o.secureContext && o.secureContext._opts) return sniOptions({ ...o.secureContext._opts, ...o });
  return sniOptions(o);
}

// ---- checkServerIdentity -----------------------------------------------------------------------------------------------

function splitAltNames(s: string): string[] {
  const out: string[] = [];
  let i = 0;
  while (i < s.length) {
    let j = i, cur = "";
    while (j < s.length && s[j] !== ",") {
      if (s[j] === '"') {
        let k = j + 1, q = "";
        for (; k < s.length && s[k] !== '"'; k++) {
          if (s[k] === "\\" && k + 1 < s.length) k++;
          q += s[k];
        }
        cur += q;
        j = k + 1;
      } else cur += s[j++];
    }
    out.push(cur.trim());
    i = j + 1;
  }
  return out.filter(x => x !== "");
}

// idnaToASCII is a host's UTS #46 ASCII form as WHATWG's domain to ASCII maps it, without a URL host parse (CVE-2026-48618:
// U+3002 is a full stop there; "/" is not a host's end): NFKC, lowercase, the ignored code points removed, the three full
// stops made ".", each label with a non-ASCII code point its Punycode A-label; "" for a disallowed code point
const idnaIgnored = /[\u00ad\u034f\u180b-\u180f\u200b\u2060\ufe00-\ufe0f\ufeff]/g;
const idnaDisallowed = /[\u0080-\u009f\u200c\u200d\u2028\u2029\ufdd0-\ufdef\ufff9-\uffff\ud800-\udfff]/;

function idnaToASCII(h: string): string {
  const m = h.normalize("NFKC").toLowerCase().replace(idnaIgnored, "").replace(/[。．｡]/g, ".");
  if (idnaDisallowed.test(m)) return "";
  for (const c of m) if ((c.codePointAt(0)! & 0xfffe) === 0xfffe) return "";
  return m.split(".").map(l => (/[^\x00-\x7f]/.test(l) ? "xn--" + punycode(l) : l)).join(".");
}

// punycode is RFC 3492's encoding of a label's code points.
function punycode(label: string): string {
  const base = 36, tMin = 1, tMax = 26, skew = 38, damp = 700;
  const cps = Array.from(label, c => c.codePointAt(0)!);
  let out = cps.filter(c => c < 0x80).map(c => String.fromCharCode(c)).join("");
  const b = out.length;
  let h = b;
  if (b > 0) out += "-";
  const digit = (d: number) => String.fromCharCode(d < 26 ? 97 + d : 22 + d);
  const adapt = (delta: number, num: number, first: boolean) => {
    delta = first ? Math.floor(delta / damp) : delta >> 1;
    delta += Math.floor(delta / num);
    let k = 0;
    for (; delta > ((base - tMin) * tMax) >> 1; k += base) delta = Math.floor(delta / (base - tMin));
    return k + Math.floor(((base - tMin + 1) * delta) / (delta + skew));
  };
  let n = 0x80, delta = 0, bias = 72;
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

// canonicalizeIP is Node's: the canonical text (inet_ntop's) of the address libuv's uv_inet_pton reads in a text, which
// ends at a NUL (a C string), an IPv6 address's zone id dropped; undefined for any other text (127.1, 0x7f000001, 01.2.3.4,
// 1.2.3.4/32: no shorthand)
function canonicalizeIP(a: string): string | undefined {
  const nul = a.indexOf("\0");
  if (nul >= 0) a = a.slice(0, nul);
  if (!a.includes(":")) return net.isIPv4(a) ? a : undefined;
  const pct = a.indexOf("%");
  if (pct >= 0) a = a.slice(0, pct);
  const w = ipv6Words(a);
  return w && ntop6(w);
}

function ipv6Words(a: string): number[] | undefined {
  const words: number[] = [];
  const dbl = a.indexOf("::");
  if (dbl >= 0 && a.indexOf("::", dbl + 1) >= 0) return undefined;
  const side = (t: string, last: boolean): number[] | undefined => {
    if (t === "") return [];
    const out: number[] = [];
    const gs = t.split(":");
    for (let i = 0; i < gs.length; i++) {
      const g = gs[i];
      if (last && i === gs.length - 1 && g.includes(".")) {
        if (!net.isIPv4(g)) return undefined;
        const o = g.split(".").map(Number);
        out.push((o[0] << 8) | o[1], (o[2] << 8) | o[3]);
      } else if (/^[0-9a-fA-F]{1,4}$/.test(g)) out.push(parseInt(g, 16));
      else return undefined;
    }
    return out;
  };
  if (dbl < 0) {
    const all = side(a, true);
    return all && all.length === 8 ? all : undefined;
  }
  const head = side(a.slice(0, dbl), false), tail = side(a.slice(dbl + 2), true);
  if (!head || !tail || head.length + tail.length > 7) return undefined;
  words.push(...head, ...new Array(8 - head.length - tail.length).fill(0), ...tail);
  return words;
}

function ntop6(w: number[]): string {
  let best = -1, bestLen = 0;
  for (let i = 0; i < 8; ) {
    if (w[i] !== 0) {
      i++;
      continue;
    }
    let j = i;
    while (j < 8 && w[j] === 0) j++;
    if (j - i > bestLen) (best = i), (bestLen = j - i);
    i = j;
  }
  if (bestLen < 2) best = -1;
  let out = "";
  for (let i = 0; i < 8; i++) {
    if (best >= 0 && i >= best && i < best + bestLen) {
      if (i === best) out += ":";
      continue;
    }
    if (i !== 0) out += ":";
    if (i === 6 && best === 0 && (bestLen === 6 || (bestLen === 5 && w[5] === 0xffff))) {
      out += (w[6] >> 8) + "." + (w[6] & 255) + "." + (w[7] >> 8) + "." + (w[7] & 255);
      break;
    }
    out += w[i].toString(16);
  }
  if (best >= 0 && best + bestLen === 8) out += ":";
  return out;
}

// splitHost and check are Node's lib/tls.js matching of a host's labels (ASCII, case folded, no trailing dot) against a
// certificate's name: the same number of labels, the pattern's labels non-empty and of U+0021..U+007F, the labels after the
// first equal, the first equal or, for a pattern of three labels or more whose first label has one "*" and no "xn--", the
// prefix and suffix around the "*" covering the host's label; as in Bun, "*" never covers an empty label
const unfqdn = (h: string) => h.replace(/\.$/, "");
const splitHost = (h: string) => unfqdn(h).replace(/[A-Z]+/g, c => c.toLowerCase()).split(".");

function check(hostParts: string[], pattern: string, wildcards: boolean): boolean {
  if (!pattern) return false;
  const patternParts = splitHost(pattern);
  if (hostParts.length !== patternParts.length) return false;
  if (patternParts.includes("")) return false;
  if (patternParts.some(p => /[^!-\u007F]/u.test(p))) return false;
  for (let i = hostParts.length - 1; i > 0; i--) if (hostParts[i] !== patternParts[i]) return false;
  const hostSub = hostParts[0], patSub = patternParts[0];
  const subParts = patSub.split("*");
  if (subParts.length === 1 || patSub.includes("xn--")) return hostSub === patSub;
  if (!wildcards || subParts.length > 2 || patternParts.length <= 2 || hostSub === "") return false;
  const [prefix, suffix] = subParts;
  return prefix.length + suffix.length <= hostSub.length && hostSub.startsWith(prefix) && hostSub.endsWith(suffix);
}

export function checkServerIdentity(hostname: any, cert: any): any {
  if (cert == null || typeof cert !== "object") throw argType("cert", "of type object", cert);
  const subject = cert.subject;
  const altNames = cert.subjectaltname;
  const dns: string[] = [];
  const ips: (string | undefined)[] = [];
  let host = String(hostname);
  // a non-ASCII host is matched on its UTS #46 ASCII form (no URL host parse)
  const ascii = unfqdn(/[^\u0000-\u007f]/.test(host) ? idnaToASCII(host) : host);
  host = unfqdn(host);
  if (altNames) {
    for (const n of splitAltNames(String(altNames))) {
      if (n.startsWith("DNS:")) dns.push(n.slice(4));
      else if (n.startsWith("IP Address:")) ips.push(canonicalizeIP(n.slice(11)));
    }
  }
  let valid = false;
  let reason = "Unknown reason";
  // a host is an IP address only as typed
  if (net.isIP(host)) {
    const ip = canonicalizeIP(host);
    valid = ip !== undefined && ips.includes(ip);
    if (!valid) reason = "IP: " + host + " is not in the cert's list: " + ips.join(", ");
  } else if (dns.length > 0 || subject?.CN) {
    // beyond Node, as Bun: a host with a byte no hostname has matches nothing ("*" would cover "localhost/")
    const hostParts = /^[A-Za-z0-9._-]*$/.test(ascii) ? splitHost(ascii) : [];
    if (dns.length > 0) {
      valid = dns.some(d => check(hostParts, d, true));
      if (!valid) reason = "Host: " + host + ". is not in the cert's altnames: " + altNames;
    } else {
      const cn = subject.CN;
      valid = Array.isArray(cn) ? cn.some((c: string) => check(hostParts, c, true)) : check(hostParts, cn, true);
      if (!valid) reason = "Host: " + host + ". is not cert's CN: " + cn;
    }
  } else {
    reason = "Cert does not contain a DNS name";
  }
  if (valid) return undefined;
  const err: any = nodeError(Error, "ERR_TLS_CERT_ALTNAME_INVALID", "Hostname/IP does not match certificate's altnames: " + reason);
  err.reason = reason;
  err.host = host;
  err.cert = cert;
  return err;
}

// ---- TLSSocket ---------------------------------------------------------------------------------------------------------

export function TLSSocket(this: any, socket?: any, options?: any): any {
  if (!(this instanceof TLSSocket)) return new (TLSSocket as any)(socket, options);
  const o = options || {};
  (net.Socket as any).call(this, { allowHalfOpen: o.allowHalfOpen, signal: o.signal, highWaterMark: o.highWaterMark });
  this._tlsOptions = o;
  this.encrypted = true;
  this.authorized = false;
  this.authorizationError = null;
  this.alpnProtocol = null;
  this.servername = null;
  this._secure = null;
  this._parent = null;
  this._isServer = !!o.isServer;
  this._tlsServer = null;
  this[kOnEvent] = (kind: string, _id: number, a: any, b: any) => tlsEvent(this, kind, a, b);
  if (socket && typeof socket === "object" && typeof socket.on === "function") {
    const ctx = this._isServer ? serverCtxFor(o) : nt.clientContext(clientOptions(o), rejectDefault(o));
    if (!this._isServer) this._reject = rejectDefault(o);
    wrapParent(this, socket, ctx, sniName(o.servername) ?? "", alpnList(o.ALPNProtocols));
  }
}
Object.setPrototypeOf(TLSSocket.prototype, net.Socket.prototype);
Object.setPrototypeOf(TLSSocket, net.Socket);
const TP: any = TLSSocket.prototype;
const NP: any = net.Socket.prototype;

function serverCtxFor(o: any): number {
  if (o.secureContext) return serverIdOf(o.secureContext, o);
  return nt.serverContext(o, undefined);
}

function wrapParent(sock: any, parent: any, ctx: number, servername: string, alpn: string[] | null): void {
  sock._parent = parent;
  sock._pipe = true;
  // a client's session option: the session it offers to resume (the bytes a 'session' event gave)
  const session = sock._isServer ? undefined : sock._tlsOptions?.session;
  const id = nt.pipe(sock._isServer, ctx, servername, alpn, sock[kOnEvent], session);
  sock[kId] = id;
  parent.on("data", (d: any) => nt.feed(id, typeof d === "string" ? Buffer.from(d, "latin1") : d));
  parent.on("end", () => nt.feedEnd(id));
  parent.on("error", (e: any) => {
    if (!sock.destroyed) sock.destroy(e);
  });
  parent.on("close", () => {
    nt.feedEnd(id);
    if (!sock.destroyed && !sock._secure) sock.destroy();
  });
  if (typeof parent.resume === "function") parent.resume();
}

function onSecure(sock: any, info: any[]): void {
  const [authorized, code, msg, alpn, proto, cipher, servername, chain, reused] = info;
  sock._secure = { proto, cipher, chain, reused: reused === true };
  sock.alpnProtocol = alpn;
  const o = sock._tlsOptions;
  if (sock._isServer) {
    sock.servername = servername || false;
    sock.authorized = !!(o.requestCert && authorized);
    sock.authorizationError = sock.authorized || !o.requestCert ? null : code;
    if (o.requestCert && o.rejectUnauthorized !== false && !authorized) {
      const err: any = nodeError(Error, code || "UNABLE_TO_GET_ISSUER_CERT", msg || "unable to get issuer certificate");
      const srv = sock._tlsServer;
      sock.destroy();
      if (srv) srv.emit("tlsClientError", err, sock);
      return;
    }
    sock.emit("secure");
    const srv = sock._tlsServer;
    if (srv) srv.emit("secureConnection", sock);
    return;
  }
  sock.servername = sock._servername || false;
  sock.authorized = !!authorized;
  sock.authorizationError = authorized ? null : code;
  let err: any = null;
  if (authorized) {
    const check = typeof o.checkServerIdentity === "function" ? o.checkServerIdentity : checkServerIdentity;
    const host = sock._checkHost;
    try {
      err = check(host, sock.getPeerCertificate(true)) ?? null;
    } catch (e) {
      err = e;
    }
    if (err) {
      sock.authorized = false;
      sock.authorizationError = err.code || err.message;
    }
  } else if (sock._reject) {
    err = nodeError(Error, code, msg);
  }
  if (err && sock._reject) {
    sock.destroy(err);
    return;
  }
  sock.emit("secureConnect");
}

function tlsEvent(sock: any, kind: string, a: any, b: any): void {
  switch (kind) {
    case "secure":
      onSecure(sock, a);
      return;
    // a session the server gave the client (a TLS 1.3 ticket, a TLS 1.2 session), the bytes its session option takes back
    case "session": {
      const buf = Buffer.from(a.buffer, a.byteOffset, a.byteLength);
      sock._lastSession = buf;
      sock.emit("session", buf);
      return;
    }
    case "cipher": {
      const p = sock._parent;
      if (p && !p.destroyed && p.writable !== false) p.write(Buffer.from(a.buffer, a.byteOffset, a.byteLength));
      return;
    }
    case "error":
      if (!sock._secure && sock._isServer && sock._tlsServer) {
        const srv = sock._tlsServer;
        sock._hadError = true;
        sock.destroy();
        srv.emit("tlsClientError", a, sock);
        return;
      }
      break;
  }
  I.onEvent(sock, kind, a, b);
}

TP._final = function (this: any, cb: any) {
  if (!this._pipe) return NP._final.call(this, cb);
  return NP._final.call(this, (e: any) => {
    const p = this._parent;
    if (p && !p.destroyed && typeof p.end === "function") p.end();
    cb(e);
  });
};

TP._destroy = function (this: any, err: any, cb: any) {
  const id = this[kId];
  if (this._pipe) {
    if (id) nt.release(id);
    const p = this._parent;
    if (p && !p.destroyed) p.destroy();
  }
  return NP._destroy.call(this, err, cb);
};

TP.getPeerCertificate = function (this: any, detailed?: boolean) {
  const chain = this._secure?.chain;
  if (!chain) return this.destroyed ? null : {};
  if (chain.length === 0) return {};
  const objs = chain.map((der: Uint8Array) => legacyObject(der));
  if (detailed) {
    for (let i = 0; i < objs.length; i++) {
      const next = objs[i + 1];
      objs[i].issuerCertificate = next ?? objs[i];
    }
  }
  return objs[0];
};
TP.getPeerX509Certificate = function (this: any) {
  const chain = this._secure?.chain;
  return chain && chain.length ? new X509Certificate(chain[0]) : undefined;
};
TP.getCertificate = function (this: any) {
  return this._secure ? {} : null;
};
TP.getX509Certificate = function () {
  return undefined;
};
TP.getProtocol = function (this: any) {
  return this._secure ? this._secure.proto : null;
};
TP.getCipher = function (this: any) {
  if (!this._secure) return undefined;
  return { name: this._secure.cipher, standardName: this._secure.cipher, version: this._secure.proto };
};
TP.getSharedSigalgs = function () {
  return [];
};
TP.getEphemeralKeyInfo = function (this: any) {
  return this._isServer ? null : {};
};
// a client's last session as its 'session' event gave it (JS11.4 last-S), undefined before one
TP.getSession = function (this: any) {
  return this._lastSession;
};
TP.getTLSTicket = function () {
  return undefined;
};
TP.isSessionReused = function (this: any) {
  return this._secure?.reused === true;
};
TP.setSession = function () {};
TP.getFinished = function () {
  return undefined;
};
TP.getPeerFinished = function () {
  return undefined;
};
TP.setServername = function (this: any, name: any) {
  if (typeof name !== "string") throw argType("name", "of type string", name);
  if (this._isServer) throw nodeError(Error, "ERR_TLS_SNI_FROM_SERVER", "Cannot issue SNI from a TLS server-side socket");
  this._servername = name;
};
TP.setMaxSendFragment = function () {
  return true;
};
TP.disableRenegotiation = function () {};
TP.enableTrace = function () {};
TP.renegotiate = function (this: any, _options: any, cb?: any) {
  const err = nodeError(Error, "ERR_TLS_RENEGOTIATION_DISABLED", "TLS session renegotiation disabled for this socket");
  if (typeof cb === "function") nextTick(cb, err);
  return false;
};
TP.exportKeyingMaterial = function () {
  throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The exportKeyingMaterial method is not implemented (Arbace's Bun layer)");
};
for (const name of ["remoteAddress", "remotePort", "remoteFamily", "localAddress", "localPort", "localFamily"]) {
  const d = Object.getOwnPropertyDescriptor(NP, name)!;
  Object.defineProperty(TP, name, {
    get(this: any) {
      const p = this._parent;
      return p ? p[name] : d.get!.call(this);
    },
    configurable: true,
  });
}
TP.address = function (this: any) {
  const p = this._parent;
  return p && typeof p.address === "function" ? p.address() : NP.address.call(this);
};

// ---- connect -----------------------------------------------------------------------------------------------------------

export function connect(...args: any[]): any {
  let cb: any;
  if (args.length && typeof args[args.length - 1] === "function") cb = args.pop();
  let o: any = {};
  if (args[0] !== null && typeof args[0] === "object") o = { ...args[0] };
  else {
    if (args[0] !== undefined) o.port = args[0];
    if (typeof args[1] === "string") {
      o.host = args[1];
      if (args[2] && typeof args[2] === "object") o = { ...args[2], port: o.port, host: o.host };
    } else if (args[1] && typeof args[1] === "object") o = { ...args[1], port: o.port };
  }
  const reject = rejectDefault(o);
  const host = o.host ?? o.hostname ?? "localhost";
  const servername = sniName(o.servername) ?? (net.isIP(host) ? "" : host);
  const co = clientOptions(o);
  const ctx = nt.clientContext(co, reject);
  const sock = new (TLSSocket as any)(null, { ...o, isServer: false });
  sock._reject = reject;
  sock._host = host;
  sock._servername = servername;
  sock._checkHost = o.servername || host;
  if (cb) sock.once("secureConnect", cb);
  const alpn = alpnList(co.ALPNProtocols);
  if (o.socket) {
    wrapParent(sock, o.socket, ctx, servername, alpn);
    return sock;
  }
  if (o.path != null) {
    nextTick(() => sock.destroy(nodeError(Error, "ENOENT", "connect ENOENT " + o.path + " (Arbace's Bun layer: no IPC sockets, the sandbox's loopback alone)")));
    return sock;
  }
  const port = I.validPort(o.port ?? 443);
  if (o.timeout) sock.setTimeout(o.timeout);
  sock.connecting = true;
  let h = String(host);
  if (h === "::" || h === "0.0.0.0" || h === "") h = "localhost";
  if (!nn.isLoopback(h)) {
    sock.connecting = false;
    nextTick(() => sock.destroy(I.errAccess(h)));
    return sock;
  }
  sock[kId] = nt.connect(h, port, ctx, servername, alpn, sock[kOnEvent], o.session);
  return sock;
}

// ---- Server ------------------------------------------------------------------------------------------------------------

export function Server(this: any, options?: any, listener?: any): any {
  if (!(this instanceof Server)) return new (Server as any)(options, listener);
  if (typeof options === "function") {
    listener = options;
    options = {};
  }
  if (options == null) options = {};
  if (typeof options !== "object") throw argType("options", "of type object", options);
  (net.Server as any).call(this, options);
  this._tlsOpts = options;
  this._contexts = [];
  this._sniFn = (name: string, done: (id: number) => void) => sniLookup(this, name, done);
  this._ctxId = makeServerCtx(this);
  if (listener) this.on("secureConnection", listener);
  // a 'connection' that is not one of its own TLS sockets (a socket or any Duplex the program emits, as Node's tls.Server
  // wraps whatever its 'connection' gives it: tls-client-cert-policy-fixture.mjs) is served over that stream
  this.on("connection", (raw: any) => {
    if (raw instanceof TLSSocket || raw == null || typeof raw.on !== "function") return;
    const sock = new (TLSSocket as any)(null, {
      isServer: true, allowHalfOpen: !!options.allowHalfOpen, requestCert: !!this._tlsOpts.requestCert,
      rejectUnauthorized: this._tlsOpts.rejectUnauthorized,
    });
    sock.server = this;
    sock._server = this;
    sock._tlsServer = this;
    wrapParent(sock, raw, this._ctxId, "", alpnList(this._tlsOpts.ALPNProtocols));
  });
}
Object.setPrototypeOf(Server.prototype, net.Server.prototype);
Object.setPrototypeOf(Server, net.Server);
const SV: any = Server.prototype;

function makeServerCtx(srv: any): number {
  const o = srv._tlsOpts;
  const base = o.secureContext ? { ...o.secureContext._opts, ...o } : o;
  const sni = typeof o.SNICallback === "function" || srv._contexts.length ? srv._sniFn : undefined;
  return nt.serverContext(base, sni);
}

function sniLookup(srv: any, name: string, done: (id: number) => void): void {
  const o = srv._tlsOpts;
  const idOf = (ctx: any) => (ctx && ctx._serverIds ? serverIdOf(ctx, o) : 0);
  try {
    if (typeof o.SNICallback === "function") {
      o.SNICallback(name, (err: any, ctx: any) => done(err ? -1 : idOf(ctx)));
      return;
    }
    for (let i = srv._contexts.length - 1; i >= 0; i--) {
      const [re, ctx] = srv._contexts[i];
      if (re.test(name)) return done(idOf(ctx));
    }
    done(0);
  } catch {
    done(-1);
  }
}

SV._accept = function (this: any, id: number) {
  if (!this._ids.length || (this.maxConnections !== undefined && this._conns.size >= this.maxConnections)) {
    nn.destroy(id, false);
    if (this.maxConnections !== undefined) this.emit("drop", {});
    return;
  }
  const o = this._tlsOpts;
  const sock = new (TLSSocket as any)(null, {
    isServer: true, allowHalfOpen: !!o.allowHalfOpen, requestCert: !!o.requestCert, rejectUnauthorized: o.rejectUnauthorized,
  });
  sock.server = this;
  sock._server = this;
  sock._tlsServer = this;
  this._conns.add(sock);
  sock[kId] = id;
  sock._addrs = nn.addrs(id);
  nt.wrap(id, this._ctxId, sock[kOnEvent]);
  if (o.noDelay) sock.setNoDelay(true);
  if (o.pauseOnConnect) sock.pause();
  const t = o.handshakeTimeout ?? 120000;
  if (t > 0) {
    const timer = setTimeout(() => {
      if (!sock._secure && !sock.destroyed) {
        sock.destroy();
        this.emit("tlsClientError", nodeError(Error, "ERR_TLS_HANDSHAKE_TIMEOUT", "TLS handshake timeout"), sock);
      }
    }, t);
    timer.unref?.();
    sock.once("close", () => clearTimeout(timer));
  }
  this.emit("connection", sock);
};

SV.addContext = function (this: any, hostname: any, context: any) {
  if (typeof hostname !== "string") throw argType("hostname", "of type string", hostname);
  const ctx = context && context._serverIds ? context : createSecureContext(context);
  const re = new RegExp("^" + hostname.replace(/([.^$+?\-\\[\]{}|()])/g, "\\$1").replace(/\*/g, "[^.]*") + "$", "i");
  const had = this._contexts.length > 0;
  this._contexts.push([re, ctx]);
  if (!had && typeof this._tlsOpts.SNICallback !== "function") this._ctxId = makeServerCtx(this);
};

SV.setSecureContext = function (this: any, options: any) {
  if (options == null || typeof options !== "object") throw argType("options", "of type object", options);
  this._tlsOpts = { ...this._tlsOpts, ...options };
  this._ctxId = makeServerCtx(this);
};

SV.getTicketKeys = function () {
  return Buffer.alloc(48);
};
SV.setTicketKeys = function (keys: any) {
  if (!ArrayBuffer.isView(keys) || (keys as any).byteLength !== 48) {
    throw nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Session ticket keys must be a 48-byte buffer");
  }
};

export function createServer(options?: any, listener?: any): any {
  return new (Server as any)(options, listener);
}

export function createSecurePair(): never {
  throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "tls.createSecurePair is not implemented (deprecated in Node; Arbace's Bun layer)");
}

const exportsObj: any = {
  CLIENT_RENEG_LIMIT, CLIENT_RENEG_WINDOW, DEFAULT_CIPHERS, DEFAULT_ECDH_CURVE, DEFAULT_MAX_VERSION, DEFAULT_MIN_VERSION,
  SecureContext, Server, TLSSocket, checkServerIdentity, connect, convertALPNProtocols, createSecureContext,
  createSecurePair, createServer, getCACertificates, getCiphers, rootCertificates, setDefaultCACertificates,
};
export default exportsObj;
