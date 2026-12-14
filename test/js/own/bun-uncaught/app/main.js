// An error thrown by a later task and taken by no listener ends the run, as Bun's loop ends: after an unhandled error only
// immediates keep it (Bun at a7733435cf40: src/jsc/VirtualMachine.rs:1821, unhandled_error_counter == 0, and 1831-1836; the loop
// and the exit, src/runtime/cli/run_command.rs:1652-1655 and 1714-1717). The immediates still run, a later timer does not,
// "beforeExit" is skipped, the "exit" listeners see code 1, and the run ends with status 1 after Bun's version note.
setTimeout(() => {
  throw new Error("from a timer");
});
setTimeout(() => console.log("later timer (must not run)"), 20);
setImmediate(() => console.log("immediate ran"));
process.on("beforeExit", () => console.log("beforeExit (must not run)"));
process.on("exit", code => console.log("exit", code));
