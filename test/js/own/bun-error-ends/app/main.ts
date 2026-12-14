// The run's end after an error nothing handles (JS11.4, timers.go's failed): a throw from a timer's callback is reported and the
// run ends with status 1 once the immediates are over, without its other timers and its server; "beforeExit" is not emitted. A
// server's handler's error is no such error (the server goes on), nor one an "uncaughtException" listener takes.
process.on("exit", (code) => console.log("exit", code));
process.on("beforeExit", () => console.log("beforeExit"));
const server = Bun.serve({ port: 0, development: false, fetch() { throw new Error("a handler's"); } });
console.log((await fetch(server.url)).status, (await fetch(server.url)).status);
const take = (e: Error) => console.log("taken", e.message);
process.on("uncaughtException", take);
setTimeout(() => { throw new Error("one a listener takes"); }, 1);
await Bun.sleep(20);
process.off("uncaughtException", take);
setTimeout(() => { // a run that goes on says so, and ends
  console.log("a timer after the error");
  process.exit(1);
}, 500);
setTimeout(() => {
  setImmediate(() => console.log("an immediate after the error"));
  throw new Error("the run's last");
}, 1);
