// node:dns/promises: dns.promises (dns.ts).
import dns from "node:dns";
const p: any = dns.promises;
export const Resolver = p.Resolver, getServers = p.getServers, setServers = p.setServers, lookup = p.lookup, lookupService = p.lookupService,
  resolve = p.resolve, resolve4 = p.resolve4, resolve6 = p.resolve6, resolveAny = p.resolveAny, resolveCaa = p.resolveCaa,
  resolveCname = p.resolveCname, resolveMx = p.resolveMx, resolveNaptr = p.resolveNaptr, resolveNs = p.resolveNs,
  resolvePtr = p.resolvePtr, resolveSoa = p.resolveSoa, resolveSrv = p.resolveSrv, resolveTlsa = p.resolveTlsa,
  resolveTxt = p.resolveTxt, reverse = p.reverse, getDefaultResultOrder = p.getDefaultResultOrder,
  setDefaultResultOrder = p.setDefaultResultOrder;
export default p;
