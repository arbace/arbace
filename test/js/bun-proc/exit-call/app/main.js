// process.exit: the exit listeners once, with the code (a listener's exitCode the status), nothing after it runs; an
// uncaughtException listener takes an exception; beforeExit only when the loop empties by itself.
process.on("beforeExit", () => console.log("beforeExit, never"));
process.on("uncaughtException", (e, origin) => console.log("uncaughtException:", e.message, origin));
process.on("exit", (code) => {
  console.log("exit listener", code);
  process.exitCode = 7;
});
setTimeout(() => {
  throw new Error("from a timer");
}, 1);
setTimeout(() => {
  Promise.resolve().then(() => {
    console.log("in a job");
    process.exit(5);
    console.log("after exit, never");
  });
}, 2);
setTimeout(() => console.log("a later timer, never"), 50);
