// JS11.4: a FileHandle collected without close() has its descriptor closed and the program is told (an uncaught
// ERR_INVALID_STATE naming the descriptor and the file); one that is closed, or still used by a stream, a writer, an iterable
// or a writeFile under way, is left alone.
import * as fs from "node:fs";
import { open } from "node:fs/promises";

const told: string[] = [];
process.on("uncaughtException", (e: any) => told.push(e.code + " " + /File descriptor: \d+ \(([^)]*)\)/.exec(e.message)?.[1]));
const fds = () => fs.readdirSync("/proc/self/fd").length;
const collect = async (until: () => boolean) => {
  for (let i = 0; i < 40 && !until(); i++) {
    Bun.gc(true);
    await new Promise(r => setTimeout(r, 5));
  }
};
const before = fds();

await (async () => {
  for (let i = 0; i < 5; i++) await open("/tmp/dropped" + i, "w");
})();
await collect(() => told.length >= 5 && fds() === before);
console.log("dropped:", told.sort().join(", "), "| descriptors left:", fds() - before);

told.length = 0;
await (async () => {
  for (let i = 0; i < 5; i++) await (await open("/tmp/closed" + i, "w")).close();
})();
await collect(() => false);
console.log("closed:", told.length, "| descriptors left:", fds() - before);

// the handle is dropped by the program, and used by what it gave
fs.writeFileSync("/tmp/in", "abcdefgh".repeat(40000));
const stream = await (async () => (await open("/tmp/in", "r")).createReadStream({ highWaterMark: 50000 }))();
let n = 0;
for await (const chunk of stream) {
  n += chunk.length;
  Bun.gc(true);
  await new Promise(r => setTimeout(r, 1));
}
console.log("a read stream:", n);

async function* parts() {
  for (let i = 0; i < 6; i++) {
    Bun.gc(true);
    await new Promise(r => setTimeout(r, 5));
    yield "part" + i + " ";
  }
}
const writing = (async () => (await open("/tmp/out", "w")).writeFile(parts()))();
await writing;
console.log("writeFile of an iterable:", JSON.stringify(fs.readFileSync("/tmp/out", "utf8")));

const pulled = await (async () => (await open("/tmp/in", "r")).pull({ chunkSize: 100000 }))();
n = 0;
for await (const b of pulled) {
  n += b.length;
  Bun.gc(true);
  await new Promise(r => setTimeout(r, 1));
}
console.log("pull:", n);
console.log("told before their end:", told.filter(t => !/\/tmp\/(in|out)$/.test(t)).length);
