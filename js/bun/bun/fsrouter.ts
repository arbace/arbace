// Bun.FileSystemRouter (doc/js/SPEC.md §17.2, JS11.4; Bun's documentation, docs/runtime/file-system-router.mdx): the Next.js
// style's routes read from a directory: pages as files, their names from their paths ("posts/[id].tsx" is "/posts/[id]", an
// index file its directory's), the dynamic segments [id], [...id] and [[...id]], match() of a path, a URL, a Request or a
// Response to the best route (the exact before the dynamic before the catch-all before the optional catch-all), its params
// and query. Arbace's own, from the documentation and the tests' statements.
import fs from "node:fs";
import path from "node:path";
import * as errors from "arbace:layer/internal/errors";

const objectProto = Object.prototype;

function option(o: any, name: string): any {
  for (let p = o; p !== null && p !== objectProto; p = Object.getPrototypeOf(p)) {
    if (Object.prototype.hasOwnProperty.call(p, name)) return Reflect.get(p, name, o);
  }
  return undefined;
}

const hex = (c: number) => (c >= 48 && c <= 57) || (c >= 65 && c <= 70) || (c >= 97 && c <= 102);

// decodePercent(s, strict): s with its %XX sequences decoded (their bytes as UTF-8); an escape that is not two hex digits stays
// as it is, or (strict) makes the result null
function decodePercent(s: string, strict: boolean): string | null {
  if (s.indexOf("%") < 0) return s;
  let out = "";
  let bytes: number[] = [];
  const flush = () => {
    if (bytes.length) {
      out += new TextDecoder().decode(new Uint8Array(bytes));
      bytes = [];
    }
  };
  for (let i = 0; i < s.length; i++) {
    const c = s.charCodeAt(i);
    if (c === 37) {
      if (i + 2 < s.length + 0 && hex(s.charCodeAt(i + 1)) && hex(s.charCodeAt(i + 2))) {
        bytes.push(parseInt(s.slice(i + 1, i + 3), 16));
        i += 2;
        continue;
      }
      if (strict) return null;
    }
    flush();
    out += s[i];
  }
  flush();
  return out;
}

type Seg = { t: 0 | 1 | 2 | 3; v: string };
type Route = { name: string; filePath: string; rel: string; segs: Seg[]; kind: number };
const kinds = ["exact", "dynamic", "catch-all", "optional-catch-all"];

const defaultExtensions = [".tsx", ".jsx", ".ts", ".js", ".mjs", ".cjs", ".mts", ".cts"];

function parseSegment(seg: string): Seg {
  if (seg.startsWith("[")) {
    if (!seg.endsWith("]")) throw new Error("Route is missing a closing bracket]");
    if (seg.startsWith("[[...")) {
      if (!seg.endsWith("]]")) throw new Error("Route is missing a closing bracket]");
      return { t: 3, v: seg.slice(5, -2) };
    }
    if (seg.startsWith("[...")) return { t: 2, v: seg.slice(4, -1) };
    return { t: 1, v: seg.slice(1, -1) };
  }
  return { t: 0, v: seg };
}

function scan(dir: string, exts: string[]): Route[] {
  const routes: Route[] = [];
  const seen = new Set<string>();
  const walk = (abs: string, rel: string) => {
    let entries: any[];
    try {
      entries = fs.readdirSync(abs, { withFileTypes: true });
    } catch {
      return;
    }
    entries.sort((a, b) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
    for (const e of entries) {
      const full = abs + "/" + e.name;
      let isDir = e.isDirectory();
      let isFile = e.isFile();
      if (e.isSymbolicLink()) {
        try {
          const st = fs.statSync(full);
          isDir = st.isDirectory();
          isFile = st.isFile();
        } catch {}
      }
      const r = rel ? rel + "/" + e.name : e.name;
      if (isDir) {
        if (e.name === "node_modules" || e.name.startsWith(".")) continue;
        walk(full, r);
      } else if (isFile) {
        const ext = exts.find(x => e.name.endsWith(x) && e.name.length > x.length);
        if (!ext) continue;
        const stem = r.slice(0, r.length - ext.length);
        const parts = stem.split("/");
        if (parts[parts.length - 1] === "index") parts.pop();
        const segs = parts.map(parseSegment);
        for (let i = 0; i < segs.length - 1; i++) {
          if (segs[i].t >= 2) throw new Error("Catch-all routes must be the last segment");
        }
        const name = "/" + parts.join("/");
        if (seen.has(name)) continue;
        seen.add(name);
        routes.push({ name, filePath: full, rel: r, segs, kind: segs.reduce((m, s) => Math.max(m, s.t), 0) });
      }
    }
  };
  walk(dir, "");
  return routes;
}

function better(a: Route, b: Route): boolean {
  if (a.kind !== b.kind) return a.kind < b.kind;
  const n = Math.min(a.segs.length, b.segs.length);
  for (let i = 0; i < n; i++) if (a.segs[i].t !== b.segs[i].t) return a.segs[i].t < b.segs[i].t;
  if (a.segs.length !== b.segs.length) return a.segs.length > b.segs.length;
  return false;
}

function tryRoute(r: Route, u: string[]): Record<string, string> | null {
  const params: Record<string, string> = {};
  let i = 0;
  for (const s of r.segs) {
    if (s.t === 0) {
      if (i >= u.length || u[i] !== s.v) return null;
      i++;
    } else if (s.t === 1) {
      if (i >= u.length) return null;
      params[s.v] = u[i++];
    } else if (s.t === 2) {
      if (i >= u.length) return null;
      params[s.v] = u.slice(i).join("/");
      i = u.length;
    } else {
      if (i < u.length) params[s.v] = u.slice(i).join("/");
      i = u.length;
    }
  }
  return i === u.length ? params : null;
}

// the origin as src uses it: its host with its scheme, without a path; "a/" and a bare host are kept but for the slash
function originOf(o: string): string {
  let m = /^([A-Za-z][A-Za-z0-9+.\-]*:\/\/[^/]*)/.exec(o);
  if (m) return m[1];
  m = /^(\/\/[^/]*)/.exec(o);
  if (m) return m[1];
  return o.replace(/\/+$/, "");
}

const LIMIT = 64 * 1024;

function stringOption(options: any, name: string, what: string): string | null {
  const v = option(options, name);
  if (v === undefined || v === null) return null;
  if (typeof v !== "string" && !(v instanceof String)) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "FileSystemRouterOptions." + name + " must be a string");
  const s = String(v);
  if (s.length > LIMIT) throw errors.nodeError(RangeError, "ERR_STRING_TOO_LONG", "Cannot create a string longer than 0x" + LIMIT.toString(16) + " characters");
  return s === "" ? null : s;
}

export class FileSystemRouter {
  #dir: string;
  #exts: string[];
  #origin: string | null;
  #prefix: string | null;
  #routes: Route[] = [];
  #table: Record<string, string> = {};

  constructor(options?: any) {
    if (options === undefined || options === null || (typeof options !== "object" && typeof options !== "function")) {
      throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Expected object");
    }
    const style = option(options, "style");
    if (style === undefined) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Expected style to be a string");
    if (String(style) !== "nextjs") throw new Error("Only Next.js-style routes are supported");
    const dirOpt = option(options, "dir");
    if (dirOpt === undefined || dirOpt === null) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "FileSystemRouterOptions.dir is required");
    if (typeof dirOpt !== "string" && !(dirOpt instanceof String)) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "FileSystemRouterOptions.dir must be a string");
    const dirText = String(dirOpt);
    if (dirText.includes("\0")) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'dir' must be a string without null bytes. Received " + JSON.stringify(dirText));
    this.#origin = stringOption(options, "origin", "origin");
    this.#prefix = stringOption(options, "assetPrefix", "assetPrefix");
    const fe = option(options, "fileExtensions");
    const exts: string[] = [];
    if (fe !== undefined && fe !== null) {
      if (!Array.isArray(fe)) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Expected fileExtensions to be an Array");
      for (const x of fe) {
        if (typeof x !== "string" && !(x instanceof String)) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Expected fileExtensions to be an Array of strings");
        const t = String(x);
        if (t !== "") exts.push(t);
      }
    }
    this.#exts = exts.length ? exts : defaultExtensions;
    let abs = path.resolve(dirText);
    if (abs.length > 1) abs = abs.replace(/\/+$/, "");
    try {
      if (!fs.statSync(abs).isDirectory()) throw 0;
    } catch {
      const e = new Error("Unable to find directory: " + dirText);
      throw e;
    }
    this.#dir = abs;
    this.reload();
  }

  reload(): void {
    this.#routes = scan(this.#dir, this.#exts);
    const t: Record<string, string> = {};
    for (const r of this.#routes) t[r.name] = r.filePath;
    this.#table = t;
  }

  get routes(): Record<string, string> {
    return { ...this.#table };
  }
  get style(): string {
    return "nextjs";
  }
  get assetPrefix(): string | null {
    return this.#prefix;
  }
  get origin(): string | null {
    return this.#origin;
  }

  match(input?: any): any {
    let target: string;
    if (typeof input === "string" || input instanceof String) target = String(input);
    else if (typeof Request !== "undefined" && input instanceof Request) target = input.url;
    else if (typeof Response !== "undefined" && input instanceof Response) target = input.url;
    else throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Expected string, Request or Response");
    if (/^[A-Za-z][A-Za-z0-9+.\-]*:\/\//.test(target)) {
      try {
        const u = new URL(target);
        target = u.pathname + u.search;
      } catch {
        return null;
      }
    }
    if (target === "") target = "/";
    if (target.charCodeAt(0) !== 47) return null;
    const hashAt = target.indexOf("#");
    if (hashAt >= 0) target = target.slice(0, hashAt);
    const q = target.indexOf("?");
    const rawPath = q < 0 ? target : target.slice(0, q);
    const rawQuery = q < 0 ? "" : target.slice(q + 1);
    const pathname = decodePercent(rawPath, false)!;
    let u = rawPath.split("/").filter(s => s !== "").map(s => decodePercent(s, false)!);
    if (u.length && u[u.length - 1] === "index") u = u.slice(0, -1);
    let best: Route | null = null;
    let params: Record<string, string> = {};
    for (const r of this.#routes) {
      const p = tryRoute(r, u);
      if (p && (!best || better(r, best))) {
        best = r;
        params = p;
      }
    }
    if (!best) return null;
    const query: Record<string, any> = { ...params };
    const fromRoute = new Set(Object.keys(params));
    if (rawQuery !== "") {
      for (const pair of rawQuery.split("&")) {
        if (pair === "") continue;
        const eq = pair.indexOf("=");
        const k1 = decodePercent(eq < 0 ? pair : pair.slice(0, eq), false)!;
        const v1 = eq < 0 ? "" : decodePercent(pair.slice(eq + 1), false)!;
        const k = decodePercent(k1, true);
        const v = decodePercent(v1, true);
        if (k === null || v === null || k === "") continue;
        if (fromRoute.has(k)) continue;
        if (Object.prototype.hasOwnProperty.call(query, k)) {
          const prev = query[k];
          if (Array.isArray(prev)) prev.push(v);
          else query[k] = [prev, v];
        } else query[k] = v;
      }
    }
    let src = best.rel;
    if (this.#origin !== null) {
      let pre = this.#prefix === null ? "" : this.#prefix.replace(/^\/+/, "");
      if (pre !== "" && !pre.endsWith("/")) pre += "/";
      src = originOf(this.#origin) + "/" + pre + best.rel;
    }
    return {
      filePath: best.filePath,
      kind: kinds[best.kind],
      name: best.name,
      pathname,
      params,
      query,
      scriptSrc: src,
      src,
    };
  }
}

export default { FileSystemRouter };
