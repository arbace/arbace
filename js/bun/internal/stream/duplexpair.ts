// node:stream's duplexPair (stream.md's "stream.duplexPair([options])"; JS11.4 STREAM): two Duplex streams, what is written to
// one read from the other. A write is done when the other side has asked for more, so the writer sees the reader's backpressure;
// a side's end() is the other's 'end', and its 'finish' waits for the other side to have read to it; a side destroyed with an
// error destroys the other without it, one destroyed without an error ends the other's reading. It follows Node's
// lib/internal/streams/duplexpair.js (Copyright Joyent, Inc. and other Node
// contributors, MIT: LICENSE.md, "Node.js").
import { nextTick } from "arbace:layer/internal/errors";

export function makeDuplexPair(Duplex: any): (options?: any) => [any, any] {
  class DuplexSide extends Duplex {
    #peer: any = null;
    // the peer's write that waits for this side's reader
    #waiting: (() => void) | null = null;
    static pair(options: any): [any, any] {
      const a = new DuplexSide(options), b = new DuplexSide(options);
      a.#peer = b;
      b.#peer = a;
      return [a, b];
    }
    _read(): void {
      const done = this.#waiting;
      this.#waiting = null;
      done?.();
    }
    _write(chunk: any, _encoding: any, done: () => void): void {
      const peer = this.#peer;
      if (chunk.length === 0) {
        nextTick(done);
        return;
      }
      peer.push(chunk);
      peer.#waiting = done;
    }
    _final(done: () => void): void {
      this.#peer.on("end", done);
      this.#peer.push(null);
    }
    _destroy(err: any, done: (e: any) => void): void {
      const peer = this.#peer;
      nextTick(() => {
        if (peer.destroyed) return;
        if (err) peer.destroy();
        else peer.push(null);
      });
      done(err);
    }
  }
  return function duplexPair(options?: any): [any, any] {
    return DuplexSide.pair(options);
  };
}
