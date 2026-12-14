// Bun.file as a route of Bun.serve and as a handler's body (JS11.4 QB1): Last-Modified, RFC 9110's preconditions (§13) in their
// order, single byte ranges (§14) with If-Range, a file that is not there, a slice, and every answer followed by another request
// on the same connection
import { unlinkSync, utimesSync, writeFileSync } from "node:fs";
import { show, wire } from "./wire";

const at = new Date("2020-01-02T03:04:05.700Z");
const put = (name: string, text: string) => { writeFileSync("/tmp/" + name, text); utimesSync("/tmp/" + name, at, at); return "/tmp/" + name; };
const ten = put("ten.txt", "0123456789");
const big = put("big.bin", Buffer.alloc(3 * 1024 * 1024 + 5, "arbace!").toString());
const gone = put("gone.txt", "here");
put("empty.txt", "");

const calls: string[] = [];
const server = Bun.serve({
  port: 0,
  development: false,
  routes: {
    "/ten": new Response(Bun.file(ten)),
    "/bare": Bun.file(ten),
    "/tag": new Response(Bun.file(ten), { headers: { ETag: '"v1"', "X-Own": "yes" } }),
    "/weak": new Response(Bun.file(ten), { headers: { ETag: 'W/"v1"' } }),
    "/dated": new Response(Bun.file(ten), { headers: { "Last-Modified": "Wed, 21 Oct 2015 07:28:00 GMT" } }),
    "/made": new Response(Bun.file(ten), { status: 201, statusText: "Made" }),
    "/slice": new Response(Bun.file(ten).slice(2, 8)),
    "/slice-stream": new Response(Bun.file(ten).slice(2, 8).stream()),
    "/past": new Response(Bun.file(ten).slice(8, 99)),
    "/empty": new Response(Bun.file("/tmp/empty.txt")),
    "/big": new Response(Bun.file(big)),
    "/own-range": new Response(Bun.file(ten), { headers: { "Content-Range": "bytes 0-9/99" } }),
    "/z": () => new Response("z"),
    "/none": new Response(Bun.file("/tmp/none.txt")),
    "/gone": new Response(Bun.file(gone)),
    "/gone/*": new Response("the wildcard"),
    "/gets": { GET: new Response(Bun.file(ten)), POST: new Response("posted") },
    "/h": () => new Response(Bun.file(ten)),
    "/h-tag": () => new Response(Bun.file(ten), { headers: { ETag: '"v1"' } }),
    "/h-slice": () => new Response(Bun.file(ten).slice(2, 8)),
    "/h-slice-headers": () => new Response(Bun.file(ten).slice(2, 8), { headers: { "X-Own": "yes" } }),
    "/h-404": () => new Response(Bun.file(ten), { status: 404 }),
    "/h-none": () => new Response(Bun.file("/tmp/none.txt")),
    "/h-dir": () => new Response(Bun.file("/tmp")),
  },
  fetch(req) {
    calls.push(req.method + " " + new URL(req.url).pathname);
    return new Response("fallback");
  },
  error: (e: any) => new Response("error " + e.code + "\n", { status: 500 }),
});
const { port } = server;

// each request followed by a second one on its connection, so that a wrong length shows
const then = "GET /z\n";
const both = async (name: string, ...requests: string[]) => show(name, await wire(port!, ...requests, then));
await both("a file, its Last-Modified the file's", "GET /ten\n", "HEAD /ten\n");
await both("a Bun.file itself", "GET /bare\n");
await both("a route's status and text", "GET /made\nIf-None-Match: *\nRange: bytes=0-1\n");
await both("304 by *, without an ETag", "GET /ten\nIf-None-Match: *\n", "HEAD /ten\nIf-None-Match: *\n");
await both("304 by a list, weakly, the route's headers kept", 'GET /tag\nIf-None-Match: "a,b", W/"v1"\n');
await both("If-None-Match fails, so If-Modified-Since is not asked", 'GET /tag\nIf-None-Match: "v2"\nIf-Modified-Since: Thu, 01 Jan 2099 00:00:00 GMT\n');
await both("304 by the very second, in two of the three forms", "GET /ten\nIf-Modified-Since: Thu, 02 Jan 2020 03:04:05 GMT\n", "GET /ten\nIf-Modified-Since: Thu Jan  2 03:04:05 2020\n");
await both("200 a second earlier", "GET /ten\nIf-Modified-Since: Thu, 02 Jan 2020 03:04:04 GMT\n");
await both("412 comes first", 'GET /tag\nIf-Match: "v2"\nIf-None-Match: "v1"\nRange: bytes=0-1\n', 'HEAD /weak\nIf-Match: W/"v1"\n', 'GET /ten\nIf-Match: "v1"\n');
await both("If-Match: * and the right tag", 'GET /ten\nIf-Match: *\n', 'GET /tag\nIf-Match: "x", "v1"\n');
await both("412 by If-Unmodified-Since, 200 by If-Match beside it", "GET /ten\nIf-Unmodified-Since: Thu, 02 Jan 2020 03:04:04 GMT\n", "GET /ten\nIf-Match: *\nIf-Unmodified-Since: Thu, 02 Jan 2020 03:04:04 GMT\n");
await both("a POST asks no precondition and no range", "POST /ten\nContent-Length: 0\nIf-None-Match: *\nRange: bytes=0-1\n");
await both("ranges", "GET /ten\nRange: bytes=2-4\n", "HEAD /ten\nRange: bytes=-3\n", "GET /ten\nRange: bytes=7-\n", "GET /slice\nRange: bytes=1-2\n");
await both("no range satisfied", "GET /ten\nRange: bytes=10-\n", "HEAD /ten\nRange: bytes=-0\n");
await both("ranges passed over", "GET /ten\nRange: bytes=0-1,3-4\n", "GET /ten\nRange: lines=0-1\n", "GET /ten\nRange: bytes=+1-2\n", "GET /own-range\nRange: bytes=0-1\n");
await both("If-Range by a strong tag, by a weak one, by the date", 'GET /tag\nRange: bytes=0-1\nIf-Range: "v1"\n', 'GET /weak\nRange: bytes=0-1\nIf-Range: W/"v1"\n', "GET /dated\nRange: bytes=0-1\nIf-Range: Wednesday, 21-Oct-15 07:28:00 GMT\n", "GET /dated\nRange: bytes=0-1\nIf-Range: Wed, 21 Oct 2015 07:28:01 GMT\n");
await both("slices and an empty file", "GET /slice\n", "GET /slice-stream\n", "GET /past\n", "GET /empty\n", "GET /empty\nRange: bytes=-1\n");
await both("methods of a path", "HEAD /gets\n", "POST /gets\nContent-Length: 0\n", "PUT /gets\nContent-Length: 0\n");
await both("a handler's file: a range, no Last-Modified", "GET /h\nRange: bytes=3-5\n", "HEAD /h\n", "GET /h\nRange: bytes=99-\n", 'GET /h-tag\nRange: bytes=0-1\nIf-Range: "v2"\n', "GET /h-404\nRange: bytes=0-1\n");
await both("a handler's slice: its own range", "GET /h-slice\nRange: bytes=0-1\n", "GET /h-slice-headers\n");
await both("a handler's file that is not there, and a directory", "GET /h-none\n", "HEAD /h-dir\n");
await both("a route's file that is not there", "GET /none\n", "HEAD /none\n");
console.log("fallback:", calls.join(", "));
console.log("before:", await (await fetch(server.url + "gone")).text());
unlinkSync(gone);
console.log("after:", await (await fetch(server.url + "gone")).text());

// a file past the writer's chunk, twice on one connection and at once on four
const whole = await wire(port!, "GET /big\n", "GET /big\nRange: bytes=1048570-2097160\n", then);
const heads = whole.match(/HTTP\/1\.1 \d+|content-(length|range): .*/gi)!;
console.log(heads.map(x => x.replace(/\r/g, "")).join(" | "), whole.length);
const four = await Promise.all([1, 2, 3, 4].map(async () => Bun.hash(await (await fetch(server.url + "big")).bytes())));
console.log("four at once:", four.every(h => h === Bun.hash(Buffer.alloc(3 * 1024 * 1024 + 5, "arbace!"))));
// the file as it is when it is asked for
writeFileSync(ten, "changed");
console.log("changed:", await (await fetch(server.url + "ten")).text());
await server.stop(true);
