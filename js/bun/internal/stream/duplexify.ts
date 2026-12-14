// node:stream's Duplex.from and compose (stream.md's "stream.Duplex.from(src)", "stream.compose(...streams)"; JS11.4 STREAM):
// one Duplex over a readable part and a writable part that other streams own. It follows Node's lib/internal/streams/duplexify.js
// and compose.js (Copyright Joyent, Inc. and other Node
// contributors, MIT: LICENSE.md, "Node.js").
import { AbortError, argType, argValue, nextTick, nodeError } from "arbace:layer/internal/errors";

export interface Kit {
  Duplex: any;
  Readable: any;
  Writable: any;
  eos: any; // node:stream's finished
  pipeline: (streams: any[], callback: any) => any;
  giveUp: (stream: any, err: any) => void; // destroys a stream, with an AbortError when it was not over
  fromIterable: (Ctor: any, iterable: any, opts: any) => any;
  isReadableNode: (s: any) => boolean;
  isWritableNode: (s: any) => boolean;
  webKind: (s: any) => "readable" | "writable" | "pair" | undefined;
}

// face: the Duplex over R (read when canRead) and W (written when canWrite); GIVEUP destroys the parts when the Duplex is. The
// parts' owner tells it of their end by done(ERR), and when the written data is through by written()
function face(kit: Kit, r: any, w: any, canRead: boolean, canWrite: boolean, giveUp: (err: any) => void) {
  let waitReadable = false;
  let drained: any, finished: any, closing: any;
  let settled = !canRead && !canWrite;
  const take = (f: any) => f?.();
  const d = new kit.Duplex({
    readableObjectMode: !!r?.readableObjectMode, writableObjectMode: !!w?.writableObjectMode,
    readable: canRead, writable: canWrite,
    read() {
      for (;;) {
        const chunk = r.read();
        if (chunk === null) {
          waitReadable = true;
          return;
        }
        if (!d.push(chunk)) return;
      }
    },
    write(chunk: any, encoding: any, cb: any) {
      if (w.write(chunk, encoding)) cb();
      else drained = cb;
    },
    final(cb: any) {
      finished = cb;
      w.end();
    },
    destroy(err: any, cb: any) {
      if (!err && !settled) err = new AbortError();
      waitReadable = false;
      drained = finished = undefined;
      if (settled) {
        cb(err);
        return;
      }
      closing = cb;
      giveUp(err);
    },
  });
  if (canWrite) {
    w.on("drain", () => {
      const f = drained;
      drained = undefined;
      take(f);
    });
  }
  if (canRead) {
    r.on("readable", () => {
      if (!waitReadable) return;
      waitReadable = false;
      d._read();
    });
    r.on("end", () => d.push(null));
  }
  return {
    stream: d,
    written() {
      const f = finished;
      finished = undefined;
      take(f);
    },
    done(err: any) {
      settled = true;
      const f = closing;
      closing = undefined;
      if (f) f(err);
      else if (err) d.destroy(err);
    },
  };
}

export function makeDuplexFrom(kit: Kit) {
  const { Duplex, Readable, Writable, eos, giveUp } = kit;

  // join: a Duplex over a Readable and a Writable, each failing with the other
  function join(r: any, w: any): any {
    if (r && typeof r.read !== "function") r = Readable.wrap(r);
    let canRead = !!(r && r.readable), canWrite = !!(w && w.writable);
    const f = face(kit, r, w, canRead, canWrite, (err) => {
      giveUp(w, err);
      giveUp(r, err);
    });
    if (canWrite) {
      w.on("finish", f.written);
      eos(w, (err: any) => {
        canWrite = false;
        if (err) giveUp(r, err);
        f.done(err);
      });
    }
    if (canRead) {
      eos(r, (err: any) => {
        canRead = false;
        if (err) giveUp(w, err);
        f.done(err);
      });
    }
    return f.stream;
  }

  // overFunction: FN called with an async iterable of what is written (and a signal); what it returns is read
  function overFunction(fn: any): any {
    let slot: any = Promise.withResolvers();
    const ac = new AbortController(), signal = ac.signal;
    const put = (item: any) => slot.resolve(item);
    const value = fn((async function* () {
      for (;;) {
        const { chunk, done, cb } = await slot.promise;
        slot = Promise.withResolvers();
        nextTick(cb);
        if (done) return;
        if (signal.aborted) throw new AbortError(undefined, { cause: signal.reason });
        yield chunk;
      }
    })(), { signal });
    const write = (chunk: any, _encoding: any, cb: any) => put({ chunk, done: false, cb });
    const final = (cb: any) => put({ done: true, cb });
    const destroy = (err: any, cb: any) => {
      ac.abort(err);
      put({ done: true, cb() {} });
      cb(err);
    };
    if (kit.isReadableNode(value) && kit.isWritableNode(value)) return value;
    if (value && (value[Symbol.asyncIterator] || value[Symbol.iterator])) {
      return kit.fromIterable(Duplex, value, { objectMode: true, write, final, destroy });
    }
    if (typeof value?.then === "function") {
      let d: any;
      const ran = value.then((v: any) => {
        if (v !== undefined && v !== null) throw nodeError(TypeError, "ERR_INVALID_RETURN_VALUE", 'Expected nully to be returned from the "body" function but got ' + typeof v + ".");
      });
      ran.catch((e: any) => giveUp(d, e));
      d = new Duplex({
        objectMode: true, readable: false, write, destroy,
        final(cb: any) {
          final(() => void ran.then(() => nextTick(cb, null), (e: any) => nextTick(cb, e)));
        },
      });
      return d;
    }
    throw nodeError(TypeError, "ERR_INVALID_RETURN_VALUE", 'Expected Iterable, AsyncIterable or AsyncFunction to be returned from the "body" function but got ' + typeof value + ".");
  }

  function duplexFrom(body: any, name = "body"): any {
    const readable = kit.isReadableNode(body), writable = kit.isWritableNode(body);
    if (readable && writable) return body;
    if (readable) return join(body, undefined);
    if (writable) return join(undefined, body);
    const kind = kit.webKind(body);
    if (kind === "readable") return join(Readable.fromWeb(body), undefined);
    if (kind === "writable") return join(undefined, Writable.fromWeb(body));
    if (typeof body === "function") return overFunction(body);
    if (body instanceof (globalThis as any).Blob) return duplexFrom(body.arrayBuffer());
    if (body && (typeof body === "string" || body[Symbol.asyncIterator] || body[Symbol.iterator])) {
      return kit.fromIterable(Duplex, body, { objectMode: true, writable: false });
    }
    if (kind === "pair") return Duplex.fromWeb(body);
    if (typeof body?.readable === "object" || typeof body?.writable === "object") {
      const part = (v: any, ok: (s: any) => boolean, n: string) => (v ? (ok(v) ? v : duplexFrom(v, name + "." + n)) : undefined);
      return join(part(body.readable, kit.isReadableNode, "readable"), part(body.writable, kit.isWritableNode, "writable"));
    }
    if (typeof body?.then === "function") {
      const d = new Duplex({ objectMode: true, writable: false, read() {} });
      body.then((v: any) => {
        if (v !== undefined && v !== null) d.push(v);
        d.push(null);
      }, (e: any) => giveUp(d, e));
      return d;
    }
    throw argType(name, "an instance of Blob, ReadableStream, WritableStream, Stream, Iterable, AsyncIterable, Function, { readable, writable } pair, or Promise", body);
  }
  return (body: any) => duplexFrom(body);
}

// compose: the streams piped one into the next, as one Duplex: written at the first, read at the last
export function makeCompose(kit: Kit) {
  const { Duplex, Readable, Writable, eos, pipeline } = kit;
  const node = (s: any) => {
    switch (kit.webKind(s)) {
      case "readable": return Readable.fromWeb(s);
      case "writable": return Writable.fromWeb(s);
      case "pair": return Duplex.fromWeb(s);
    }
    return s;
  };
  return function compose(...given: any[]): any {
    if (given.length === 0) throw nodeError(TypeError, "ERR_MISSING_ARGS", 'The "streams" argument must be specified');
    if (given.length === 1) return Duplex.from(given[0]);
    const last = given.length - 1;
    const streams = given.map((s, i) => (typeof s === "function" && (i === 0 || i === last) ? Duplex.from(s) : node(s)));
    streams.forEach((s, i) => {
      if (!kit.isReadableNode(s) && !kit.isWritableNode(s)) return;
      if (i < last && !s.readable) throw argValue("streams[" + i + "]", given[i], "must be readable");
      if (i > 0 && !s.writable) throw argValue("streams[" + i + "]", given[i], "must be writable");
    });
    let f: any;
    const head = streams[0];
    const tail = pipeline(streams, (err: any) => {
      f.done(err);
      if (!err && !canRead && !canWrite) f.stream.destroy();
    });
    const canWrite = kit.isWritableNode(head) && !!head.writable, canRead = kit.isReadableNode(tail) && !!tail.readable;
    f = face(kit, tail, head, canRead, canWrite, (err) => kit.giveUp(tail, err));
    if (canWrite) eos(tail, () => f.written());
    return f.stream;
  };
}
