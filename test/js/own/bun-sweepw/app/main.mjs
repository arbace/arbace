// own/bun-sweepw: the JS11.4 sweep-W slice's APIs, each line its statement (want.out): symbolic links and ELOOP, util.MIMEType,
// the global EventTarget, performance's EventTarget, structured detail and observer, readline, import.meta.resolve of the text of a
// specifier, util.inspect of an error with no prototype, callbackify's receiver, WebCrypto's AES-CTR counter and JWK padding,
// Bun.Glob's own options, a child's working directory "/", and Bun's synthetic allocation limit.
import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import util from "node:util";
import readline from "node:readline";
import { Readable } from "node:stream";
import { setSyntheticAllocationLimitForTesting } from "bun:internal-for-testing";

const out = (...a) => console.log(...a);
const code = fn => {
  try {
    fn();
    return "no error";
  } catch (e) {
    return e.code ?? e.name;
  }
};

// 1. a symbolic link loop is ELOOP, as Linux answers after 40 links; a recursive readdir opens the links it finds
const base = fs.mkdtempSync(path.join(os.tmpdir(), "sweepw-"));
fs.mkdirSync(path.join(base, "a"));
fs.writeFileSync(path.join(base, "a", "f.txt"), "x");
fs.symlinkSync("zz", path.join(base, "a", "zz"));
out("stat loop:", code(() => fs.statSync(path.join(base, "a", "zz"))));
out("realpath loop:", code(() => fs.realpathSync(path.join(base, "a", "zz"))));
out("readFile loop:", code(() => fs.readFileSync(path.join(base, "a", "zz"))));
out("exists loop:", fs.existsSync(path.join(base, "a", "zz")), "lstat link:", fs.lstatSync(path.join(base, "a", "zz")).isSymbolicLink());
out("readdir loop:", code(() => fs.readdirSync(path.join(base, "a", "zz"))));
out("readdir recursive:", code(() => fs.readdirSync(base, { recursive: true })));
fs.rmSync(path.join(base, "a", "zz"));
fs.symlinkSync("f.txt", path.join(base, "a", "ok"));
fs.symlinkSync("missing", path.join(base, "a", "broken"));
out("readdir recursive, no loop:", fs.readdirSync(base, { recursive: true }).sort().join(","));
let chain = path.join(base, "a", "f.txt");
for (let i = 0; i < 41; i++) {
  const next = path.join(base, "chain" + i);
  fs.symlinkSync(chain, next);
  chain = next;
}
out("41 links:", code(() => fs.statSync(chain)), "realpath:", code(() => fs.realpathSync(chain)));
out("39 links:", code(() => fs.statSync(path.join(base, "chain38"))));
fs.rmSync(base, { recursive: true, force: true });

// 2. util.MIMEType and MIMEParams
const mime = new util.MIMEType('Text/HTML ; Charset="UTF-8" ;a=b;;a=c');
out("mime:", String(mime), mime.essence, mime.type, mime.subtype, JSON.stringify([...mime.params]));
mime.params.set("q", "x y");
mime.subtype = "plain";
out("mime set:", `${mime}`, mime.params.get("nope"), mime.params.has("charset"));
for (const bad of ["text", "/x", "text/", "te xt/x", "text/x y"]) out("mime bad", JSON.stringify(bad), code(() => new util.MIMEType(bad)));
out("mime receiver:", code(() => Object.getOwnPropertyDescriptor(util.MIMEType.prototype, "type").get.call({})));

// 3. addEventListener is a global of the realm, EventTarget's methods refuse a foreign receiver
let hits = [];
addEventListener("ping", e => hits.push(e.type), { once: true });
dispatchEvent(new Event("ping"));
dispatchEvent(new Event("ping"));
out("global events:", hits.join(","), code(() => EventTarget.prototype.addEventListener.call({}, "x", () => {})), typeof removeEventListener);

// 4. performance: an EventTarget, the detail of a mark a structured clone, observers get their entries
const perf = [];
performance.addEventListener("tick", () => perf.push("tick"), { once: true });
performance.dispatchEvent(new Event("tick"));
const detail = { a: [1, 2], when: new Date(0) };
const mk = performance.mark("m1", { detail });
out("perf:", perf.join(), performance instanceof EventTarget, mk.detail !== detail, JSON.stringify(mk.detail), Object.keys(performance.toJSON()).sort().join());
const seen = await new Promise(resolve => {
  const obs = new PerformanceObserver(list => {
    resolve(list.getEntries().map(e => e.entryType + ":" + e.name));
    obs.disconnect();
  });
  obs.observe({ entryTypes: ["mark", "measure"] });
  performance.mark("m2");
  performance.measure("span", "m1", "m2");
});
out("observed:", seen.join(), PerformanceObserver.supportedEntryTypes.join());
const t0 = performance.mark("t0").startTime;
await Bun.sleep(50);
out("measure >= 50:", performance.measure("slept", "t0").duration >= 50, performance.now() >= t0 + 50);

// 5. readline over a stream: \n, \r\n and \r end a line, the last line needs none
const lines = [];
const rl = readline.createInterface({ input: Readable.from(["ab\ncd\r", "\nef\r\ngh", "ij"]) });
for await (const l of rl) lines.push(l);
out("readline:", JSON.stringify(lines), rl.closed);
const rl2 = readline.createInterface({ input: Readable.from(["bob\n"]), output: { write: s => out("prompt:", JSON.stringify(s)) } });
await new Promise(r => rl2.question("name? ", a => (out("answer:", a), r())));
rl2.close();
out("cursor:", readline.cursorTo({ write: s => (out(JSON.stringify(s)), true) }, 2, 3), JSON.stringify(readline.promises.Readline.name));

// 6. import.meta.resolve reads the text of a path, whether the file exists; unknown node: and bun: names stay as they are
out("resolve:", import.meta.resolve("./nope.mjs").endsWith("/app/nope.mjs"), import.meta.resolve("/x/y z"), import.meta.resolve("node:doesnotexist"), import.meta.resolve("bun:doesnotexist"), code(() => import.meta.resolve("no-such-package")));

// 7. util.inspect of an error with no prototype, a detached buffer; callbackify's receiver
const err = new TypeError("boom");
Object.setPrototypeOf(err, null);
out("inspect:", util.inspect(err).split("\n")[0], "|", util.types.isNativeError(err));
const ab = new ArrayBuffer(8);
structuredClone(ab, { transfer: [ab] });
out("detached:", util.inspect(ab));
const holder = { fn(x) { return Promise.resolve(x); } };
holder.cb = util.callbackify(holder.fn);
await new Promise(r => holder.cb(7, function (e, v) { out("callbackify:", e, v, this === holder); r(); }));

// 8. WebCrypto: AES-CTR's counter wraps in its low bits, JWK keys take base64url padding and trailing bits
const key = await crypto.subtle.generateKey({ name: "AES-CTR", length: 128 }, true, ["encrypt"]);
const pt = crypto.getRandomValues(new Uint8Array(32));
const wrapped = [];
for (const length of [32, 64]) {
  const counter = new Uint8Array(16);
  const ct1 = new Uint8Array(await crypto.subtle.encrypt({ name: "AES-CTR", counter, length }, key, pt));
  counter.fill(0xff, 16 - length / 8);
  const pt2 = new Uint8Array(48);
  pt2.set(pt, 16);
  const ct2 = new Uint8Array(await crypto.subtle.encrypt({ name: "AES-CTR", counter, length }, key, pt2));
  wrapped.push(ct1.join() === ct2.slice(16).join());
}
out("ctr wraps:", wrapped.join());
const hm = await crypto.subtle.importKey("jwk", { kty: "oct", k: "xxx", alg: "HS512", key_ops: ["sign"], ext: true }, { name: "HMAC", hash: "SHA-512" }, true, ["sign"]);
out("jwk:", hm.algorithm.length, (await crypto.subtle.exportKey("jwk", hm)).k);
const hp = await crypto.subtle.importKey("jwk", { kty: "oct", k: "a-_AlFa-2-OmEGa_-z==", alg: "HS384", key_ops: ["sign"], ext: true }, { name: "HMAC", hash: "SHA-384" }, true, ["sign"]);
out("jwk padded:", hp.algorithm.length, await crypto.subtle.importKey("jwk", { kty: "oct", k: "x" }, { name: "HMAC", hash: "SHA-256" }, true, ["sign"]).then(() => "ok", e => e.name));

// 9. Bun.Glob reads its options from the options' own properties
Object.defineProperty(Object.prototype, "dot", { value: true, configurable: true, enumerable: true, writable: true });
out("glob own options:", [...new Bun.Glob("*").scanSync({ cwd: "/app/data" })].sort().join(), [...new Bun.Glob("*").scanSync({ cwd: "/app", dot: false })].length > 0);
delete Object.prototype.dot;

// 10. a child's working directory may be "/", the virtual root
const child = Bun.spawnSync({ cmd: [process.execPath, "-e", "console.log(process.cwd())"], cwd: "/" });
out("spawn cwd /:", child.exitCode, JSON.stringify(String(child.stdout).trim()));

// 11. Bun's synthetic allocation limit, as bun:internal-for-testing sets it
const long = new util.MIMEType("a".repeat(600000) + "/" + "b".repeat(600000));
const old = setSyntheticAllocationLimitForTesting(1024 * 1024);
out("allocation limit:", code(() => String(long)), code(() => long.essence), typeof old);
setSyntheticAllocationLimitForTesting(old);
out("allocation back:", String(long).length);
