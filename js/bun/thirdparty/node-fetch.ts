// node-fetch, the npm package Bun replaces with a module of its own (docs/runtime/module-resolution.mdx, "node-fetch"): the
// realm's fetch behind node-fetch's names, written from node-fetch's documented API (v2/v3: the default export is fetch, with
// Headers, Request, Response, FetchError, AbortError, isRedirect and the Blob and FormData classes beside it).
const fetchFn: any = function fetch(this: any, url: any, init?: any) {
  return globalThis.fetch(url, init);
};
Object.defineProperty(fetchFn, "name", { value: "fetch", configurable: true });

export class FetchError extends Error {
  type: string;
  code: any;
  constructor(message: string, type: string, systemError?: any) {
    super(message);
    this.name = "FetchError";
    this.type = type;
    if (systemError) this.code = systemError.code;
  }
}
export class AbortError extends Error {
  type = "aborted";
  constructor(message: string) {
    super(message);
    this.name = "AbortError";
  }
}
export function isRedirect(code: number): boolean {
  return code === 301 || code === 302 || code === 303 || code === 307 || code === 308;
}
export const fetch = fetchFn;
export const Headers = globalThis.Headers;
export const Request = globalThis.Request;
export const Response = globalThis.Response;
export const Blob = globalThis.Blob;
export const File = globalThis.File;
export const FormData = globalThis.FormData;

const all: any = Object.assign(fetchFn, { fetch: fetchFn, Headers, Request, Response, Blob, File, FormData, FetchError, AbortError, isRedirect, default: fetchFn });
export default all;
