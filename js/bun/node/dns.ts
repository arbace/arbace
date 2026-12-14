// node:dns (doc/js/SPEC.md §17.2, JS11.4's node/fs leftovers) as Node's documentation states it (dns.md) for a sandbox that has no
// resolver (JSS75: loopback alone, no network names): lookup and reverse answer from the loopback's own names (localhost, the
// address literals), every other name is ENOTFOUND as getaddrinfo or the resolver reports it, the resolve* family likewise; the
// servers list is empty. Callbacks run at the loop's next turn. Arbace's own, from the documentation.
import { isIP } from "node:net";
import { argType, argValue, nodeError, validateFunction } from "arbace:layer/internal/errors";

const g: any = globalThis;

export const NODATA = "ENODATA", FORMERR = "EFORMERR", SERVFAIL = "ESERVFAIL", NOTFOUND = "ENOTFOUND", NOTIMP = "ENOTIMP",
  REFUSED = "EREFUSED", BADQUERY = "EBADQUERY", BADNAME = "EBADNAME", BADFAMILY = "EBADFAMILY", BADRESP = "EBADRESP",
  CONNREFUSED = "ECONNREFUSED", TIMEOUT = "ETIMEOUT", EOF = "EOF", FILE = "EFILE", NOMEM = "ENOMEM", DESTRUCTION = "EDESTRUCTION",
  BADSTR = "EBADSTR", BADFLAGS = "EBADFLAGS", NONAME = "ENONAME", BADHINTS = "EBADHINTS", NOTINITIALIZED = "ENOTINITIALIZED",
  LOADIPHLPAPI = "ELOADIPHLPAPI", ADDRGETNETWORKPARAMS = "EADDRGETNETWORKPARAMS", CANCELLED = "ECANCELLED";

export const ADDRCONFIG = 1024, V4MAPPED = 2048, ALL = 256;

let order = "verbatim";
export function getDefaultResultOrder(): string {
  return order;
}
export function setDefaultResultOrder(o: any): void {
  if (o !== "verbatim" && o !== "ipv4first" && o !== "ipv6first") throw argValue("order", o, "must be one of: 'verbatim', 'ipv4first', 'ipv6first'");
  order = o;
}

function later(f: () => void): void {
  g.setImmediate(f);
}

function notFound(syscall: string, what: string, hostname?: string): any {
  const e: any = new Error(syscall + " ENOTFOUND " + what);
  e.errno = -3008;
  e.code = "ENOTFOUND";
  e.syscall = syscall;
  if (hostname !== undefined) e.hostname = hostname;
  return e;
}

function answers(host: string): { address: string; family: number }[] | null {
  const h = host.toLowerCase().replace(/\.$/, "");
  const v = isIP(h);
  if (v === 4) return [{ address: h, family: 4 }];
  if (v === 6) return [{ address: h, family: 6 }];
  if (h === "localhost" || h.endsWith(".localhost")) return [{ address: "127.0.0.1", family: 4 }, { address: "::1", family: 6 }];
  return null;
}

function lookupNow(hostname: any, options: any): any {
  let family = 0, all = false, hints = 0, ord = order;
  if (typeof options === "number") family = options;
  else if (options !== undefined && options !== null) {
    if (typeof options !== "object") throw argType("options", "of type number or an instance of Object", options);
    if (options.family !== undefined) {
      const f = options.family;
      family = f === "IPv4" ? 4 : f === "IPv6" ? 6 : f;
    }
    all = options.all === true;
    hints = options.hints ?? 0;
    if (options.order !== undefined) ord = options.order;
    else if (options.verbatim === true) ord = "verbatim";
    else if (options.verbatim === false) ord = "ipv4first";
  }
  if (family !== 0 && family !== 4 && family !== 6) throw argValue("family", options?.family ?? family, "must be one of: 0, 4, 6, 'IPv4', 'IPv6'");
  void hints;
  if (hostname !== undefined && hostname !== null && typeof hostname !== "string") throw argType("hostname", "of type string", hostname);
  if (!hostname) return all ? [] : { address: null, family: family === 6 ? 6 : 4 };
  let list = answers(hostname);
  if (list === null) throw notFound("getaddrinfo", hostname, hostname);
  if (family !== 0) list = list.filter(a => a.family === family);
  if (list.length === 0) throw notFound("getaddrinfo", hostname, hostname);
  if (ord === "ipv4first") list = list.slice().sort((a, b) => a.family - b.family);
  else if (ord === "ipv6first") list = list.slice().sort((a, b) => b.family - a.family);
  return all ? list : list[0];
}

export function lookup(hostname: any, options: any, callback?: any): any {
  if (typeof options === "function") {
    callback = options;
    options = 0;
  }
  validateFunction(callback, "callback");
  let r: any;
  let err: any = null;
  try {
    r = lookupNow(hostname, options);
  } catch (e: any) {
    if (e && e.code === "ENOTFOUND") err = e;
    else throw e;
  }
  later(() => (err ? callback(err) : Array.isArray(r) ? callback(null, r) : callback(null, r.address, r.family)));
  return {};
}

export function lookupService(address: any, port: any, callback: any): void {
  if (arguments.length !== 3) throw nodeError(TypeError, "ERR_MISSING_ARGS", 'The "address", "port", and "callback" arguments must be specified');
  if (isIP(address) === 0) throw argValue("address", address);
  validateFunction(callback, "callback");
  const loop = answers(String(address))?.length && (address === "127.0.0.1" || address === "::1");
  const e = loop ? null : notFound("getnameinfo", String(address));
  later(() => (e ? callback(e) : callback(null, "localhost", String(port))));
}

function reverseNow(ip: any): string[] {
  if (isIP(String(ip)) === 0) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'ip' is invalid. Received '" + ip + "'");
  if (ip === "127.0.0.1" || ip === "::1") return ["localhost"];
  throw notFound("getHostByAddr", String(ip));
}

const TYPES = ["A", "AAAA", "ANY", "CAA", "CNAME", "MX", "NAPTR", "NS", "PTR", "SOA", "SRV", "TLSA", "TXT"];

class Resolver {
  #servers: string[] = [];
  constructor(_options?: any) {}
  cancel(): void {}
  getServers(): string[] {
    return this.#servers.slice();
  }
  setServers(servers: any): void {
    if (!Array.isArray(servers)) throw argType("servers", "an instance of Array", servers);
    for (const s of servers) if (typeof s !== "string" || isIP(s.replace(/:\d+$/, "").replace(/^\[|\]$/g, "")) === 0) throw argValue("servers[0]", s);
    this.#servers = servers.slice();
  }
  setLocalAddress(_a?: any, _b?: any): void {}
  reverse(ip: any, callback: any): any {
    validateFunction(callback, "callback");
    let r: any, err: any = null;
    try {
      r = reverseNow(ip);
    } catch (e: any) {
      if (e && e.code === "ENOTFOUND") err = e;
      else throw e;
    }
    later(() => (err ? callback(err) : callback(null, r)));
    return {};
  }
  resolve(hostname: any, rrtype: any, callback?: any): any {
    if (typeof rrtype === "function") {
      callback = rrtype;
      rrtype = "A";
    }
    if (typeof hostname !== "string") throw argType("name", "of type string", hostname);
    if (!TYPES.includes(rrtype)) throw argValue("rrtype", rrtype);
    validateFunction(callback, "callback");
    const e = notFound("query" + rrtype[0] + rrtype.slice(1).toLowerCase(), hostname, hostname);
    later(() => callback(e));
    return {};
  }
}
for (const t of TYPES) {
  (Resolver.prototype as any)["resolve" + (t === "A" ? "4" : t === "AAAA" ? "6" : t[0] + t.slice(1).toLowerCase())] = function (this: any, hostname: any, options: any, callback?: any) {
    if (typeof options === "function") callback = options;
    return this.resolve(hostname, t, callback);
  };
}

const defaultResolver = new Resolver();
export { Resolver };
export const getServers = () => defaultResolver.getServers();
export const setServers = (s: any) => defaultResolver.setServers(s);
export const reverse = (ip: any, cb: any) => defaultResolver.reverse(ip, cb);
export const resolve = (h: any, t: any, cb?: any) => defaultResolver.resolve(h, t, cb);
export const resolve4 = (h: any, o: any, cb?: any) => (defaultResolver as any).resolve4(h, o, cb);
export const resolve6 = (h: any, o: any, cb?: any) => (defaultResolver as any).resolve6(h, o, cb);
export const resolveAny = (h: any, cb: any) => (defaultResolver as any).resolveAny(h, cb);
export const resolveCaa = (h: any, cb: any) => (defaultResolver as any).resolveCaa(h, cb);
export const resolveCname = (h: any, cb: any) => (defaultResolver as any).resolveCname(h, cb);
export const resolveMx = (h: any, cb: any) => (defaultResolver as any).resolveMx(h, cb);
export const resolveNaptr = (h: any, cb: any) => (defaultResolver as any).resolveNaptr(h, cb);
export const resolveNs = (h: any, cb: any) => (defaultResolver as any).resolveNs(h, cb);
export const resolvePtr = (h: any, cb: any) => (defaultResolver as any).resolvePtr(h, cb);
export const resolveSoa = (h: any, cb: any) => (defaultResolver as any).resolveSoa(h, cb);
export const resolveSrv = (h: any, cb: any) => (defaultResolver as any).resolveSrv(h, cb);
export const resolveTlsa = (h: any, cb: any) => (defaultResolver as any).resolveTlsa(h, cb);
export const resolveTxt = (h: any, cb: any) => (defaultResolver as any).resolveTxt(h, cb);

// dns.promises: the same answers as promises
class PromisesResolver {
  #r = new Resolver();
  cancel(): void {}
  getServers(): string[] {
    return this.#r.getServers();
  }
  setServers(s: any): void {
    this.#r.setServers(s);
  }
  setLocalAddress(a?: any, b?: any): void {
    this.#r.setLocalAddress(a, b);
  }
  reverse(ip: any): Promise<string[]> {
    return new Promise((res, rej) => this.#r.reverse(ip, (e: any, r: any) => (e ? rej(e) : res(r))));
  }
  resolve(h: any, t: any = "A"): Promise<any> {
    return new Promise((res, rej) => this.#r.resolve(h, t, (e: any, r: any) => (e ? rej(e) : res(r))));
  }
}
for (const t of TYPES) {
  (PromisesResolver.prototype as any)["resolve" + (t === "A" ? "4" : t === "AAAA" ? "6" : t[0] + t.slice(1).toLowerCase())] = function (this: any, h: any) {
    return this.resolve(h, t);
  };
}
const promisesDefault = new PromisesResolver() as any;
export const promises: any = {
  Resolver: PromisesResolver,
  getServers: () => promisesDefault.getServers(),
  setServers: (s: any) => promisesDefault.setServers(s),
  getDefaultResultOrder,
  setDefaultResultOrder,
  reverse: (ip: any) => promisesDefault.reverse(ip),
  resolve: (h: any, t?: any) => promisesDefault.resolve(h, t),
  lookup(hostname: any, options?: any): Promise<any> {
    return new Promise((res, rej) => {
      try {
        res(lookupNow(hostname, options));
      } catch (e) {
        rej(e);
      }
    });
  },
  lookupService(address: any, port: any): Promise<any> {
    return new Promise((res, rej) =>
      lookupService(address, port, (e: any, hostname: any, service: any) => (e ? rej(e) : res({ hostname, service }))));
  },
  NODATA, FORMERR, SERVFAIL, NOTFOUND, NOTIMP, REFUSED, BADQUERY, BADNAME, BADFAMILY, BADRESP, CONNREFUSED, TIMEOUT, EOF, FILE,
  NOMEM, DESTRUCTION, BADSTR, BADFLAGS, NONAME, BADHINTS, NOTINITIALIZED, LOADIPHLPAPI, ADDRGETNETWORKPARAMS, CANCELLED,
};
for (const t of TYPES) {
  const n = "resolve" + (t === "A" ? "4" : t === "AAAA" ? "6" : t[0] + t.slice(1).toLowerCase());
  promises[n] = (h: any) => promisesDefault[n](h);
}

export default {
  lookup, lookupService, Resolver, getServers, setServers, reverse, resolve, resolve4, resolve6, resolveAny, resolveCaa,
  resolveCname, resolveMx, resolveNaptr, resolveNs, resolvePtr, resolveSoa, resolveSrv, resolveTlsa, resolveTxt,
  getDefaultResultOrder, setDefaultResultOrder, promises, ADDRCONFIG, V4MAPPED, ALL,
  NODATA, FORMERR, SERVFAIL, NOTFOUND, NOTIMP, REFUSED, BADQUERY, BADNAME, BADFAMILY, BADRESP, CONNREFUSED, TIMEOUT, EOF, FILE,
  NOMEM, DESTRUCTION, BADSTR, BADFLAGS, NONAME, BADHINTS, NOTINITIALIZED, LOADIPHLPAPI, ADDRGETNETWORKPARAMS, CANCELLED,
};
