// A generator and async functions: the generator's protocol (next's argument, return, delegation), then the order of the
// jobs an async function and promises queue, then a timer after them.
function* fib(limit) {
  let [a, b] = [0, 1];
  while (a <= limit) { const reset = yield a; if (reset) [a, b] = [0, 1]; else [a, b] = [b, a + b]; }
  return "done";
}
console.log([...fib(20)].join(" "));
const g = fib(100);
console.log(g.next().value, g.next().value, g.next().value, g.next(true).value, g.next().value);
console.log(JSON.stringify(g.return("early")), JSON.stringify(g.next()));
function* outer() { yield "a"; const r = yield* fib(1); yield r; }
console.log([...outer()].join(","));

const sleep = (ms, v) => new Promise(res => setTimeout(() => res(v), ms));
async function step(name, n) {
  for (let i = 0; i < n; i++) { await null; console.log(name, i); }
  return name + " finished";
}
async function main() {
  console.log("main start");
  const results = await Promise.all([step("x", 2), step("y", 1)]);
  console.log(results.join("; "));
  console.log(await sleep(1, "timer resolved"));
  try { await Promise.reject(new TypeError("nope")); } catch (e) { console.log("caught", e.message); }
  return "main done";
}
main().then(v => console.log(v));
console.log("sync end");
