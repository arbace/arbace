// WebAssembly.compileStreaming's and instantiateStreaming's source on the Bun host (doc/js/SPEC.md §17.2's JS11.4i): the
// WebAssembly Web API's "compile a potential WebAssembly response" up to the body's bytes, over the WHATWG layer's Response
// (go/arbace/js/whatwg/08-fetch.ts). The WebAssembly JavaScript API itself is go/arbace/js/page/wasm's, over wai; the host
// (go/arbace/js/bun/wasm.go) calls this module's default export with the source and compiles the bytes it resolves to.
// Arbace's own, written from the WebAssembly Web API and the Streams standard; no engine's or runtime's code.
import { argType } from "arbace:layer/internal/errors";

const detachedMsg = "Underlying ArrayBuffer has been detached from the view or out-of-bounds";

// chunkBytes is a body chunk's bytes, copied: an ArrayBuffer or an ArrayBufferView, neither detached nor out of bounds.
function chunkBytes(v: any): Uint8Array {
  if (v instanceof ArrayBuffer) {
    if (v.detached) throw new TypeError(detachedMsg);
    return new Uint8Array(v).slice();
  }
  if (ArrayBuffer.isView(v)) {
    const buf = v.buffer as ArrayBuffer;
    if (buf.detached || v.byteOffset + v.byteLength > buf.byteLength) throw new TypeError(detachedMsg);
    return new Uint8Array(buf, v.byteOffset, v.byteLength).slice();
  }
  throw new TypeError("chunk must be an ArrayBufferView or an ArrayBuffer");
}

// isWasmType: the Content-Type, HTTP tab and space bytes trimmed, a byte-case-insensitive match for application/wasm (no
// parameters).
function isWasmType(t: string | null): boolean {
  if (t === null) return false;
  return t.replace(/^[\t ]+|[\t ]+$/g, "").toLowerCase() === "application/wasm";
}

// wasmBytes is the source (a Response or a promise of one) checked as the Web API checks it (a Response, its MIME type
// application/wasm, its status ok, its body unused), then its body read to the end: a promise of its bytes.
export default async function wasmBytes(source: any): Promise<Uint8Array> {
  const response = await source;
  if (!(response instanceof Response)) {
    throw argType("source", "an instance of Response or an Promise resolving to Response", response);
  }
  const type = response.headers.get("content-type");
  if (!isWasmType(type)) {
    throw new TypeError("WebAssembly response has unsupported MIME type '" + (type === null || type === "" ? "null" : type) + "'");
  }
  if (!response.ok) throw new TypeError("WebAssembly response has status code " + response.status);
  if (response.bodyUsed) throw new TypeError("WebAssembly response body has already been used");
  const body = response.body;
  if (body === null) return new Uint8Array(0);
  const reader = body.getReader();
  const parts: Uint8Array[] = [];
  let n = 0;
  try {
    for (;;) {
      const { done, value } = await reader.read();
      if (done) break;
      const b = chunkBytes(value);
      parts.push(b);
      n += b.length;
    }
  } catch (e) {
    reader.cancel(e).catch(() => {});
    throw e;
  }
  const out = new Uint8Array(n);
  let at = 0;
  for (const p of parts) {
    out.set(p, at);
    at += p.length;
  }
  return out;
}
