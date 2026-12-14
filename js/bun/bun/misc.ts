// Bun's small utilities (doc/js/SPEC.md §17.2's JS10.12), as Bun's documentation states them (docs/runtime/utils.mdx):
// Bun.peek (a settled promise's value, else the promise; peek.status), Bun.pathToFileURL and Bun.fileURLToPath (node:url's,
// JS10.4), Bun.stripANSI (ECMA-48's escape sequences removed: CSI, OSC, the other string controls and the two-byte escapes, in
// their 7-bit and C1 spellings). Arbace's own, from the documentation.
import util from "arbace:native/util";
import * as url from "node:url";
import { createHash } from "node:crypto";
import { stripANSI } from "arbace:layer/bun/ansi";

export function peek(p: any): any {
  const r = util.promiseState(p);
  if (r === undefined) return p;
  return r[0] === "pending" ? p : r[1];
}

peek.status = function status(p: any): string {
  const r = util.promiseState(p);
  return r === undefined ? "fulfilled" : r[0];
};

// pathToFileURL: the argument converted to a string first (BunObject.cpp's functionPathToFileURL: toWTFString, then
// resolved), so an object with a toString (harness's tempDir) or a number names a path; a Symbol throws as String() does
export function pathToFileURL(p: any): any {
  const u = url.pathToFileURL(`${p}`);
  // Bun's own escaping goes beyond the URL standard's path set: [ ] ^ | ~ are escaped too
  const q = u.pathname.replace(/[\[\]^|~]/g, (c: string) => "%" + c.charCodeAt(0).toString(16).toUpperCase());
  if (q !== u.pathname) u.pathname = q;
  return u;
}

export function fileURLToPath(u: any): string {
  if (typeof u !== "string" && !(u instanceof URL)) {
    const e: any = new TypeError('The "url" argument must be of type string or an instance of URL');
    e.code = "ERR_INVALID_ARG_TYPE";
    throw e;
  }
  return url.fileURLToPath(u);
}

// stripANSI: the escapes ECMA-48 defines removed (CSI, OSC, the control strings, the two-byte and nF escapes, 7-bit and C1),
// by the recognizer sliceAnsi and stringWidth share (JS10.14, ansi.ts)
export { stripANSI };

// absent(name, why): the error that refuses, by name, what the layer does not have
export function absent(name: string, why: string): Error {
  const e: any = new Error(`Arbace's Bun layer does not provide ${name} (${why})`);
  e.code = "ERR_BUILTIN_NOT_PROVIDED";
  return e;
}

// Bun's shell, $: parked (the survey's §10.2, doc/js/SPEC.md §17.3), refused by name when called
export function $(..._args: any[]): never {
  throw absent("Bun's shell, $", "parked: survey §10.2");
}

// the configuration calls return $ itself, as Bun's do (test/preload.ts calls $.env at load); running a command refuses
for (const k of ["cwd", "env", "nothrow", "throws"]) ($ as any)[k] = () => $;
for (const k of ["braces", "escape", "Shell"]) ($ as any)[k] = $;

// randomUUIDv5(name, namespace, encoding): RFC 9562's name-based UUID, SHA-1 over the namespace's 16 bytes and the name's
const namespaces: Record<string, number> = { __proto__: null as any, dns: 0x10, url: 0x11, oid: 0x12, x500: 0x14 };

function bytesOf(v: any): Buffer | null {
  if (ArrayBuffer.isView(v)) return Buffer.from(v.buffer as ArrayBuffer, v.byteOffset, v.byteLength);
  return v instanceof ArrayBuffer || v instanceof SharedArrayBuffer ? Buffer.from(v as ArrayBuffer) : null;
}

function invalidArg(message: string, code: string): TypeError {
  const e: any = new TypeError(message);
  e.code = code;
  return e;
}

const stringOf = (v: any) => (v instanceof String ? `${v}` : v);

export function randomUUIDv5(name?: any, namespace?: any, encoding?: any): any {
  // every argument converted before a buffer is read: an encoding that is no string is the default
  name = stringOf(name);
  namespace = stringOf(namespace);
  encoding = stringOf(encoding);
  if (typeof encoding !== "string") encoding = "hex";
  const text = typeof name === "string" ? Buffer.from(name) : bytesOf(name);
  if (text === null) throw invalidArg('The "name" argument must be of type string or BufferSource', "ERR_INVALID_ARG_TYPE");
  let space: Buffer | null;
  if (typeof namespace === "string") {
    const known = namespaces[namespace.toLowerCase()];
    const uuid = known === undefined ? namespace : `6ba7b8${known.toString(16)}-9dad-11d1-80b4-00c04fd430c8`;
    if (!/^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$/i.test(uuid)) throw invalidArg("Invalid UUID format for namespace", "ERR_INVALID_ARG_VALUE");
    space = Buffer.from(uuid.replaceAll("-", ""), "hex");
  } else space = bytesOf(namespace);
  if (space === null) throw invalidArg('The "namespace" argument must be of type string or BufferSource', "ERR_INVALID_ARG_TYPE");
  if (space.length !== 16) throw invalidArg("Namespace must be exactly 16 bytes", "ERR_INVALID_ARG_VALUE");
  if (encoding !== "hex" && encoding !== "base64" && encoding !== "base64url" && encoding !== "buffer") {
    throw invalidArg("Encoding must be one of base64, base64url, hex, or buffer", "ERR_UNKNOWN_ENCODING");
  }
  const id: Buffer = createHash("sha1").update(space).update(text).digest().subarray(0, 16);
  id[6] = (id[6] & 0x0f) | 0x50;
  id[8] = (id[8] & 0x3f) | 0x80;
  if (encoding === "buffer") return Buffer.from(id);
  return encoding === "hex" ? id.toString("hex").replace(/^(.{8})(.{4})(.{4})(.{4})/, "$1-$2-$3-$4-") : id.toString(encoding);
}

export default { peek, pathToFileURL, fileURLToPath, stripANSI, randomUUIDv5, absent, $ };
