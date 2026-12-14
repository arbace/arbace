// node:stream/consumers (doc/js/SPEC.md §17.2's JS10.13) as Node's documentation states it (webstreams.md, "Utility
// Consumers"): arrayBuffer, blob, buffer, bytes, json and text, each reading a stream (a Node Readable, a ReadableStream or
// any async iterable) to its end; a string chunk is its UTF-8. Arbace's own, from the documentation.
import { Buffer } from "node:buffer";

async function chunks(stream: any): Promise<Uint8Array[]> {
  const out: Uint8Array[] = [];
  const enc = new TextEncoder();
  for await (const c of stream) {
    if (typeof c === "string") out.push(enc.encode(c));
    // a detached buffer or view is no bytes (JS11.4o)
    else if (c instanceof ArrayBuffer) out.push(c.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(c));
    else if (ArrayBuffer.isView(c)) out.push(c.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(c.buffer, c.byteOffset, c.byteLength));
    else throw new TypeError("The stream yielded a chunk that is neither a string nor bytes");
  }
  return out;
}

function join(parts: Uint8Array[]): Uint8Array {
  let n = 0;
  for (const p of parts) n += p.byteLength;
  const out = new Uint8Array(n);
  let o = 0;
  for (const p of parts) {
    out.set(p, o);
    o += p.byteLength;
  }
  return out;
}

export async function bytes(stream: any): Promise<Uint8Array> {
  return join(await chunks(stream));
}

export async function arrayBuffer(stream: any): Promise<ArrayBuffer> {
  return (await bytes(stream)).buffer as ArrayBuffer;
}

export async function buffer(stream: any): Promise<any> {
  const b = await bytes(stream);
  return Buffer.from(b.buffer, b.byteOffset, b.byteLength);
}

export async function blob(stream: any): Promise<Blob> {
  return new Blob(await chunks(stream));
}

export async function text(stream: any): Promise<string> {
  const dec = new TextDecoder();
  let s = "";
  for await (const c of stream) s += typeof c === "string" ? c : dec.decode(c, { stream: true });
  return s + dec.decode();
}

export async function json(stream: any): Promise<any> {
  return JSON.parse(await text(stream));
}

const exportsObj: any = { arrayBuffer, blob, buffer, bytes, json, text };
export default exportsObj;
