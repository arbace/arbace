// node:async_hooks, node:stream/consumers, node:worker_threads and node:http2 (doc/js/SPEC.md §17.2's JS10.13):
// AsyncLocalStorage's store through timers, promise reactions and nextTick (callbacks; not an await's continuation), run's nesting and exit, AsyncResource's scope;
// the consumers over a ReadableStream, a Node Readable and an async generator; node:worker_threads as the main thread with
// no worker (Worker refused, parked); node:http2's functions refused (parked), its constants read; Node's global.
import { AsyncLocalStorage, AsyncResource } from "node:async_hooks";
import { text, json, bytes, buffer, arrayBuffer } from "node:stream/consumers";
import { Readable } from "node:stream";
import { isMainThread, parentPort, Worker } from "node:worker_threads";
import http2 from "node:http2";
const als = new AsyncLocalStorage();
const seen = [];
await new Promise(done => als.run({ id: 1 }, () => {
  setTimeout(() => {
    seen.push("timer " + als.getStore().id);
    Promise.resolve().then(() => {
      seen.push("then " + als.getStore().id);
      process.nextTick(() => {
        seen.push("tick " + als.getStore().id);
        als.run({ id: 2 }, () => seen.push("nested " + als.getStore().id));
        seen.push("after " + als.getStore().id);
        als.exit(() => seen.push("exit " + als.getStore()));
        done();
      });
    });
  }, 1);
}));
console.log(seen.join(", "), als.getStore());
const res = als.run("r", () => new AsyncResource("X"));
console.log(res.runInAsyncScope(() => als.getStore()), typeof res.asyncId());
console.log(await text(new Response("héllo").body), (await json(Readable.from(['{"a":', "1}"]))).a);
async function* gen() { yield new Uint8Array([1, 2]); yield "3"; }
console.log([...(await bytes(gen()))].join(), (await buffer(Readable.from([Buffer.from("ab")]))).toString("hex"), (await arrayBuffer(new Response("xyz").body)).byteLength);
console.log(isMainThread, parentPort);
try { new Worker("./w.js"); } catch (e) { console.log(e.code, /parked/.test(e.message)); }
try { http2.createServer(); } catch (e) { console.log(e.code, /parked/.test(e.message)); }
console.log(http2.constants.HTTP2_HEADER_STATUS, global === globalThis);
