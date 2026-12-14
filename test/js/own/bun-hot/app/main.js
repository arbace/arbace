// JS11.4: bun --hot. The program runs again in its process when a file it imports changes: its modules afresh, ES modules and
// CommonJS ones, globalThis and the timers kept; a change waits for the entry's top-level await; an error is printed and the next
// change runs the program again, without the failed run's timers; Bun.serve and node:http servers go on at their port with the
// new run's handlers; the program ends by process.exit alone.
import { mkdirSync, renameSync, writeFileSync } from "node:fs";
import net from "node:net";

const dir = process.env.DIR || "/tmp/hot";
mkdirSync(dir + "/node_modules/pkg", { recursive: true });
const put = (f, text) => writeFileSync(`${dir}/${f}`, text);
// as an editor saves: a new file put in the old one's place
const save = (f, text) => { put("." + f, text); renameSync(`${dir}/.${f}`, `${dir}/${f}`); };

async function freePort() {
  const s = net.createServer();
  await new Promise(r => s.listen(0, "127.0.0.1", r));
  const { port } = s.address();
  await new Promise(r => s.close(r));
  return port;
}
const [bunPort, nodePort] = [await freePort(), await freePort()];

const entry = (text = "") => `
  import { word } from "./esm.mjs";
  import { createRequire } from "node:module";
  import http from "node:http";
  import pkg from "pkg";
  const { number } = createRequire(import.meta.url)("./cjs.cjs");
  globalThis.run = (globalThis.run ?? 0) + 1;
  const run = globalThis.run;
  globalThis.server ??= [];
  const server = Bun.serve({ port: ${bunPort}, hostname: "127.0.0.1", fetch: () => new Response("bun " + run) });
  globalThis.server.push(server);
  const node = http.createServer((req, res) => res.end("node " + run)).listen(${nodePort}, "127.0.0.1");
  await new Promise(r => node.on("listening", r));
  ${text}
  console.log("run", run, word, number, pkg, "same server", globalThis.server.every(s => s === server));
`;
put("node_modules/pkg/package.json", `{ "name": "pkg", "main": "index.js" }`);
put("node_modules/pkg/index.js", `module.exports = "pkg 1";`);
put("esm.mjs", `export const word = "one";`);
put("cjs.cjs", `exports.number = 1;`);
put("main.mjs", entry());

const child = Bun.spawn({ cmd: [process.execPath, "--hot", "main.mjs"], cwd: dir, env: process.env, stdout: "pipe", stderr: "pipe" });
// a run that does not come (the control's) ends the program, its child with it
setTimeout(() => { child.kill(); console.log("stopped: no such run"); process.exit(1); }, 25000).unref();
const lines = stream => {
  const reader = stream.getReader(), dec = new TextDecoder();
  // the first line that has the words, taken alone: what comes in another order under load is not lost
  let held = [""];
  return async want => {
    for (;;) {
      const i = held.findIndex((l, i) => i < held.length - 1 && l.includes(want));
      if (i >= 0) return held.splice(i, 1)[0];
      const { done, value } = await reader.read();
      if (done) return "ended before: " + want;
      held = (held.join("\n") + dec.decode(value, { stream: true })).split("\n");
    }
  };
};
const out = lines(child.stdout), err = lines(child.stderr);
const get = async port => fetch(`http://127.0.0.1:${port}/`).then(r => r.text());

console.log(await out("run 1"));
console.log(await get(bunPort), "|", await get(nodePort));

save("esm.mjs", `export const word = "two";`);
console.log(await out("run 2"));
console.log(await get(bunPort), "|", await get(nodePort));

put("cjs.cjs", `exports.number = 2;`);
console.log(await out("run 3"));

// a package's file is not watched: read afresh by the next run, which the entry's change makes
put("node_modules/pkg/index.js", `module.exports = "pkg 2";`);
await Bun.sleep(100);
put("main.mjs", entry(`if (run === 4) setTimeout(() => console.log("a timer of the fourth run"), 300);`));
console.log(await out("run 4"));

// a syntax error: printed, the servers of the run before still answer; then the repair
put("esm.mjs", `export const word = ;`);
console.log("printed:", (await err("SyntaxError")).split(":")[0]);
console.log(await get(bunPort), "|", await get(nodePort));
put("esm.mjs", `export const word = "three";`);
console.log(await out("run 5"));
console.log(await out("a timer of the fourth run"));

// an error in the run: its timers go with it
put("main.mjs", entry(`setTimeout(() => console.log("never"), 50); if (run === 6) throw new Error("run 6 fails");`));
console.log(await err("run 6 fails"));
await Bun.sleep(100);
put("main.mjs", entry(`await new Promise(r => setTimeout(r, 100)); console.log("waited", run);`));
console.log(await out("waited"));
console.log(await out("run 7"));

// a change while the entry awaits is taken once it has ended
put("main.mjs", entry(`console.log("awaits", run); await new Promise(r => setTimeout(r, 150));`));
console.log(await out("awaits"));
put("main.mjs", entry(`process.exit(3);`));
console.log(await out("run 8"));
console.log("exit", await child.exited, "|", JSON.stringify((await out("never"))));
