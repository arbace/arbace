// undici, the npm package Bun replaces with a module of its own (docs/runtime/module-resolution.mdx, "undici"): the realm's
// fetch, Headers, Request, Response, FormData, File, WebSocket and the events, and request() on fetch, written from undici's
// documented API (request resolves to {statusCode, headers, body, trailers, opaque}, the body a Response's reader with the mixin
// methods). The pools and dispatchers undici also has are not provided.
async function request(url: any, options: any = {}): Promise<any> {
  const { method = "GET", headers, body, signal, dispatcher: _d, ...rest } = options || {};
  const href = typeof url === "object" && url !== null && !(url instanceof URL) && "origin" in url ? String(url.origin) + String(url.path ?? url.pathname ?? "/") : url;
  const res = await globalThis.fetch(href, { method, headers, body, signal });
  const hs: Record<string, any> = {};
  res.headers.forEach((v, k) => {
    hs[k] = v;
  });
  const setCookie = typeof (res.headers as any).getSetCookie === "function" ? (res.headers as any).getSetCookie() : [];
  if (setCookie.length > 0) hs["set-cookie"] = setCookie;
  return {
    statusCode: res.status,
    headers: hs,
    body: res.body,
    trailers: {},
    opaque: rest.opaque ?? null,
    context: {},
    text: () => res.text(),
    json: () => res.json(),
    arrayBuffer: () => res.arrayBuffer(),
    blob: () => res.blob(),
    bytes: () => res.bytes(),
  };
}
export { request };
export const fetch = globalThis.fetch;
export const Headers = globalThis.Headers;
export const Request = globalThis.Request;
export const Response = globalThis.Response;
export const FormData = globalThis.FormData;
export const File = globalThis.File;
export const WebSocket = globalThis.WebSocket;
export const CloseEvent = (globalThis as any).CloseEvent;
export const MessageEvent = (globalThis as any).MessageEvent;
export const EventSource = (globalThis as any).EventSource;
export default { request, fetch, Headers, Request, Response, FormData, File, WebSocket, CloseEvent, MessageEvent, EventSource };
