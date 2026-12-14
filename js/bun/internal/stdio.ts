// process.stdin, process.stdout and process.stderr as Node streams (JS11.4 STREAM; process.md's "process.stdin", "process.stdout"),
// loaded by the process prelude when a script first asks for them (stdin) or for more of them than write (stdout, stderr).
// stdin is a Readable over the standard input's reads, one at a time as it is asked for data: it holds the event loop while such
// a read is out, but not when it was paused or unref'd, and ends at the input's end. stdout and stderr are Writables whose writes
// go out before write returns, as Node's are for files and pipes: what was written is never lost at the exit, and keeps its order
// with console's; they cannot be closed (end() finishes, the stream stays). A write to a reader that left fails the stream with
// EPIPE, once. Arbace's own, from Node's documentation.
import { Buffer } from "node:buffer";
import { Readable, Writable } from "node:stream";

// NATIVE: next(F) one read (F(BYTES), or F() at the end), hold(BOOL) whether a read that is out holds the loop
export function makeStdin(native: { next: (f: (bytes?: Uint8Array) => void) => void; hold: (on: boolean) => void }): any {
  let out = false, referenced = true;
  const hold = () => native.hold(out && referenced && (!s.isPaused() || s.listenerCount("readable") > 0));
  const s = new (Readable as any)({
    highWaterMark: 64 * 1024,
    read() {
      if (!out) {
        out = true;
        native.next((bytes) => {
          out = false;
          hold();
          if (!s.destroyed) s.push(bytes === undefined ? null : Buffer.from(bytes.buffer, bytes.byteOffset, bytes.byteLength));
        });
      }
      hold();
    },
    destroy(err: any, cb: any) {
      referenced = false;
      hold();
      cb(err);
    },
  });
  s.on("pause", hold);
  s.on("resume", hold);
  s.fd = 0;
  s.isTTY = false;
  s.ref = function () {
    referenced = true;
    hold();
    return this;
  };
  s.unref = function () {
    referenced = false;
    hold();
    return this;
  };
  return s;
}

function StdStream(this: any): any {}
Object.setPrototypeOf(StdStream.prototype, Writable.prototype);
Object.defineProperty(StdStream, "name", { value: "WriteStream" });

// makeWritable(S, WRITE): S, the prelude's light object, made a Writable in place (its identity is the one scripts hold)
export function makeWritable(s: any, write: (chunk: any) => void): void {
  Object.setPrototypeOf(s, StdStream.prototype);
  (Writable as any).call(s, {
    write(chunk: any, _encoding: any, cb: any) {
      try {
        write(chunk);
      } catch (e) {
        cb(e);
        return;
      }
      cb();
    },
    // the standard streams are not closed: one that ended goes on; one that failed is told of once, and stays failed
    destroy(this: any, err: any, cb: any) {
      cb(err);
      if (!err) this._undestroy();
    },
  });
  // a pipe into it does not end it
  s._isStdio = true;
}

export default { makeStdin, makeWritable };
