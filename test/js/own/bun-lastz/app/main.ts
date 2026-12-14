// JS11.4 slice last-Z (Bun's tests: web-stream-state, serve-listen, fs-birthtime-linux, fetch-stream-cancel-leak, response):
// - a type: "direct" stream taken by Bun.serve's response sink ends disturbed (node:stream's isDisturbed), closed and locked;
// - a unix-socket server's url is one URL, the same object at every read;
// - a stat's times in milliseconds are seconds times 1000 plus nanoseconds over a million, one formula for all four, so a file
//   born and modified in one clock tick has birthtimeMs <= mtimeMs (the nanoseconds as one float64 rounded otherwise: about
//   one equal pair in eight came out with the birth after the change);
// - a fetch whose body is cancelled unread aborts the request: the server's pull stops and its request's signal aborts (a
//   write on the gone connection waits for the loop's next task);
// - a body read at the stack's limit throws its RangeError to the caller, and leaves no rejected promise unhandled.
// @ts-ignore isDisturbed
import { isDisturbed, isReadable } from "node:stream";
import { statSync, writeFileSync, mkdtempSync, utimesSync } from "node:fs";

let unhandled = 0;
process.on("unhandledRejection", () => { unhandled++; });

// a direct stream served
{
  let released: () => void = () => {};
  const gate = new Promise<void>(r => (released = r));
  const stream = new ReadableStream({
    type: "direct",
    async pull(controller: any) {
      controller.write("first ");
      await controller.flush();
      await gate;
      controller.write("last");
      controller.close();
    },
  } as any);
  const server = Bun.serve({ port: 0, fetch: () => new Response(stream) });
  const res = await fetch(server.url);
  released();
  const text = await res.text();
  console.log("direct stream served:", JSON.stringify(text), "disturbed", isDisturbed(stream), "readable", isReadable(stream), "locked", stream.locked);
  server.stop(true);
}

// a unix server's url
{
  const dir = mkdtempSync("/tmp/lastz-");
  const server = Bun.serve({ unix: dir + "/s.sock", fetch: () => new Response("ok") });
  const u = server.url;
  console.log("unix url:", u instanceof URL, u.protocol, u === server.url ? "the same URL" : "another URL");
  server.stop(true);
}

// a stat's milliseconds
{
  const dir = mkdtempSync("/tmp/lastz-");
  let bad = 0;
  for (let i = 0; i < 200; i++) {
    const p = dir + "/f" + i;
    writeFileSync(p, "x");
    const s = statSync(p);
    if (s.birthtimeMs > s.mtimeMs || s.birthtimeMs > s.atimeMs || s.birthtimeMs > s.ctimeMs) bad++;
  }
  // the same instant as atime and mtime (utimes): the same milliseconds
  let differ = 0;
  for (let i = 0; i < 200; i++) {
    const p = dir + "/f" + i;
    const t = 1797165984 + i * 0.123456789;
    utimesSync(p, t, t);
    const s = statSync(p);
    if (s.atimeMs !== s.mtimeMs) differ++;
  }
  console.log("stat milliseconds:", bad === 0 ? "birthtime first in 200 new files" : bad + " files born after a change", "|",
    differ === 0 ? "one instant, one number" : differ + " of 200 instants differ");
}

// a fetch body cancelled unread
{
  let pulls = 0, aborted = false;
  const server = Bun.serve({
    port: 0,
    fetch(req) {
      req.signal.addEventListener("abort", () => (aborted = true));
      return new Response(new ReadableStream({ pull(c) { pulls++; c.enqueue(new Uint8Array(65536)); } }, new CountQueuingStrategy({ highWaterMark: 1 })));
    },
  });
  const res = await fetch(`http://127.0.0.1:${server.port}/`);
  const deadline = performance.now() + 10000;
  while (pulls === 0 && performance.now() < deadline) await Bun.sleep(1);
  const before = pulls;
  await res.body!.cancel(new Error("nope"));
  while (!aborted && pulls - before < 2000 && performance.now() < deadline) await Bun.sleep(1);
  console.log("cancelled unread:", "aborted", aborted, "pulls bounded", pulls - before < 200);
  server.stop(true);
}

// a body read at the stack's limit
{
  let thrown = "";
  function f0(a1: any) {
    const v = new Response().text();
    a1(a1);
    return v;
  }
  try { f0(f0); } catch (e: any) { thrown = e.constructor.name + ": " + e.message; }
  await Bun.sleep(20);
  console.log("at the stack's limit:", thrown, "| unhandled rejections", unhandled);
}
