// The install: each class a global of the realm (writable, configurable, not enumerable, as Web IDL's interface objects),
// but those the host keeps its own (host.skip); the classes returned, for the host.
// URLSearchParams' inspection (the Bun host's alone): its pairs as "key => value", ported from Node's lib/internal/url.js
// (URLSearchParams' [inspect.custom]; nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
if (host.bun) {
  $defineProperty(URLSearchParams.prototype, $Symbol.for("nodejs.util.inspect.custom"), {
    value: function (this: any, depth: any, options: any, inspect: any) {
      const p = isObject(this) ? paramsSlot.get(this) : undefined;
      if (!p) return this;
      if (typeof inspect !== "function") return this;
      if (typeof depth === "number" && depth < 0) return options && options.stylize ? options.stylize("[Object]", "special") : "[Object]";
      const inner: any = { ...options };
      if (depth !== null) inner.depth = depth - 1;
      const output = p.list.map(([k, v]: [string, string]) => inspect(k, inner) + " => " + inspect(v, inner));
      const length = output.reduce((n: number, s: string) => n + s.length + 2, -2);
      const name = this.constructor.name;
      if (length > ((options && options.breakLength) || 80)) return name + " {\n  " + output.join(",\n  ") + " }";
      return output.length > 0 ? name + " { " + output.join(", ") + " }" : name + " {}";
    },
    writable: true, configurable: true,
  });
}
// Bun's inspection of a Response and a Blob (the Bun host's alone, JS11.4 slice G: Bun's test/js/web/fetch/response.test.ts, "print
// size", test/js/bun/util/inspect.test.js, "Blob inspect"): the size as bun.fmt.size writes it (a count under 512 in bytes, else
// the 1000-based unit of the integer log2 divided by 9, one decimal when the value is within 0.1 of a whole number, else two), a
// Blob as "Blob (SIZE)" (and its type), a file's as "FileRef (PATH)" with its type, a Response as its fields and its body.
// sizeText is ported from Bun's src/bun_core/fmt.rs (SizeFormatter's Display, bun-v1.4.5; MIT: LICENSE.md's Bun entry).
if (host.bun) {
  const sizeText = (n: number): string => {
    if (n === 0) return "0 KB";
    if (n < 512) return n + " bytes";
    let log2 = 0;
    for (let m = n; m >= 2; m = Math.floor(m / 2)) log2++;
    const mag = Math.min(Math.floor(log2 / 9), 8);
    const v = n / Math.pow(1000, mag);
    return v.toFixed(Math.abs(v - Math.trunc(v)) <= 0.1 ? 1 : 2) + " " + " KMGTPEZY"[mag] + "B";
  };
  // the file a body or a Blob stands for, as FileRef shows it: (PATH) or (fd: N); undefined for a Blob of bytes
  const fileRefOf = (b: any): string | undefined => {
    const rec = isObject(b) ? blobSlot.get(b) : undefined;
    if (!rec || !rec.file) return undefined;
    const name = b.name;
    return typeof name === "number" ? "(fd: " + name + ")" : "(" + JSON.stringify(String(name)) + ")";
  };
  const blobText = (b: any, ind: string): string => {
    const ref = fileRefOf(b);
    const type = String(b.type);
    if (ref !== undefined) return "FileRef " + ref + " {\n" + ind + "  type: " + JSON.stringify(type) + "\n" + ind + "}";
    // a File's name, type (when it has one) and lastModified; a Blob's name when one was set on it (inspect.test.js, "console.log
    // on a Blob shows name", "empty Blob and File inspect as zero-byte")
    const file = blobSlot.get(b).name !== undefined;
    const lines: string[] = [];
    if (typeof b.name === "string") lines.push("name: " + JSON.stringify(b.name));
    if (type !== "") lines.push("type: " + JSON.stringify(type));
    if (file) lines.push("lastModified: " + b.lastModified);
    return (file ? "File" : "Blob") + " (" + sizeText(blobSlot.get(b).bytes.length) + ")" +
      (lines.length === 0 ? "" : " {\n" + ind + "  " + lines.join(",\n" + ind + "  ") + "\n" + ind + "}");
  };
  // Bun's File takes a new name (a string; another value is ignored)
  const fileName = Object.getOwnPropertyDescriptor(File.prototype, "name")!;
  $defineProperty(File.prototype, "name", {
    get: fileName.get, set(this: any, v: any) { if (typeof v === "string" && blobOf(this).name !== undefined) blobSlot.get(this).name = v; },
    enumerable: true, configurable: true,
  });
  const custom = $Symbol.for("nodejs.util.inspect.custom");
  $defineProperty(Blob.prototype, custom, {
    value: function (this: any, depth: any, options: any, inspect: any) {
      if (!isBlob(this)) return this;
      return blobText(this, "");
    },
    writable: true, configurable: true,
  });
  const bodySize = (b: any): number | undefined => {
    if (b === null) return undefined;
    if (b.src !== undefined) {
      // a file that is not there, and a directory, has no size to print (Bun prints "Response {")
      const sized = b.src[$Symbol.for("arbace.bunfile.sized")];
      if (typeof sized === "function" && !Reflect.apply(sized, b.src, [])) return null as any;
      return Number(b.src.size);
    }
    if (b.stream === null) return b.bytes.length;
    return undefined;
  };
  $defineProperty(Response.prototype, custom, {
    value: function (this: any, depth: any, options: any, inspect: any) {
      const r = responseSlot.get(this);
      const bunInspect = (globalThis as any).Bun && (globalThis as any).Bun.inspect;
      if (!r || typeof bunInspect !== "function") return this;
      const body = r.body;
      let size = bodySize(body);
      if (size === null) size = undefined;
      else if (size === undefined && body !== null) {
        // a fetched body of no stated length is as long as what has come of it (Bun's; fetch.stream.test.ts, "response inspected
        // size should reflect stream state")
        const stated = headerListGet(r.headers.list, "content-length");
        const n = stated === null && body.stream !== null && wholeReaders.has(body.stream) ? body.stream.received : Number(stated);
        if (Number.isInteger(n) && n >= 0) size = n;
      }
      const used = bodyUsed(body);
      const indent = (text: string) => text.split("\n").join("\n  ");
      const lines: string[] = [
        "ok: " + (r.status >= 200 && r.status <= 299) + ",",
        "url: " + bunInspect(this.url) + ",",
        "status: " + r.status + ",",
        "statusText: " + bunInspect(r.statusText) + ",",
        "headers: " + indent(bunInspect(r.textType === null ? r.headersObj : newHeaders(r.headers.list.filter((x: any) => x !== r.textType), "none"))) + ",",
        "redirected: " + this.redirected + ",",
        "bodyUsed: " + used + (body === null || used ? "" : ","),
      ];
      if (body !== null && !used) {
        // a body over a stream lists the stream while it is pending, and no more once it holds an error (Bun's native stream
        // behind it: body-mixin-errors.test.ts waits on that); a file's lists the file
        if (body.src !== undefined) lines.push(indent(blobText(body.src, "")));
        else if (body.stream !== null) {
          if (body.stream.state !== "errored") lines.push(indent(bunInspect(body.stream.obj)));
        } else lines.push("Blob (" + sizeText(size === undefined ? 0 : size) + ")");
      }
      return "Response" + (size === undefined ? "" : " (" + sizeText(size) + ")") + " {\n  " + lines.join("\n  ") + "\n}";
    },
    writable: true, configurable: true,
  });
  // a Request as Bun's write_format prints it (JS11.4 last-S): its size when known (no body, bytes, a file), method, url and
  // headers, then its body: a stream while it is pending, and no more once it holds an error (a server's request whose client
  // went away: bun-server.test.ts waits on that), else its Blob or file
  $defineProperty(Request.prototype, custom, {
    value: function (this: any, depth: any, options: any, inspect: any) {
      const r = requestSlot.get(this);
      const bunInspect = (globalThis as any).Bun && (globalThis as any).Bun.inspect;
      if (!r || typeof bunInspect !== "function") return this;
      const body = r.body;
      let size = body === null ? 0 : bodySize(body);
      if (size === null) size = undefined;
      const indent = (text: string) => text.split("\n").join("\n  ");
      const lines: string[] = [
        "method: " + JSON.stringify(String(r.req.method)) + ",",
        "url: " + JSON.stringify(String(this.url)) + ",",
        "headers: " + indent(bunInspect(r.headersObj)),
      ];
      if (body !== null && !bodyUsed(body)) {
        if (body.src !== undefined) lines.push(indent(blobText(body.src, "")));
        else if (body.stream !== null) {
          if (body.stream.state !== "errored") lines.push(indent(bunInspect(body.stream.obj)));
        } else lines.push("Blob (" + sizeText(size === undefined ? 0 : size) + ")");
      }
      return "Request" + (size === undefined ? "" : " (" + sizeText(size) + ")") + " {\n  " + lines.join("\n  ") + "\n}";
    },
    writable: true, configurable: true,
  });
}
// Bun's globalThis is an EventTarget: addEventListener, removeEventListener and dispatchEvent as globals (the realm's global the
// target; EventTarget's methods take an undefined `this` as the global)
if (host.bun) {
  const et: any = EventTarget.prototype;
  for (const name of ["addEventListener", "removeEventListener", "dispatchEvent"]) {
    const f: any = et[name];
    const g: any = { [name](this: any, ...args: any[]) { return f.apply(host.global, args); } }[name];
    $defineProperty(g, "length", { value: f.length, configurable: true });
    exported(name, g);
  }
}
// Worker, parked (the survey's §10.2, "until agents are solid"): the Bun host's global refuses by name when constructed, as
// node:worker_threads' Worker does (JS11.4k)
if (host.bun) {
  class Worker {
    constructor() {
      const e: any = new Error("Arbace's Bun layer does not provide Worker (parked: survey §10.2, Worker)");
      e.code = "ERR_BUILTIN_NOT_PROVIDED";
      throw e;
    }
  }
  exported("Worker", Worker);
}
// whether an object is an interface's prototype, for the host's inspection: its attributes print their values
if (host.bun) exported("$isInterfacePrototype", (p: any) => interfacePrototypes.has(p));
{
  const skip = new Set(host.skip);
  for (const name of Object.keys(exportsObject)) {
    if (!skip.has(name) && !name.startsWith("$")) {
      $defineProperty(host.global, name, { value: exportsObject[name], writable: true, enumerable: false, configurable: true });
    }
  }
}
return exportsObject;
