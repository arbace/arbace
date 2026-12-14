// An unhandled rejection is reported once the queues are empty (Bun's and Node's processTicksAndRejections): a rejection
// handled in the same turn is not, one handled later by a then is not, and one left unhandled is printed (Bun's default
// mode, VirtualMachine.rs's unhandled_rejection_owned) and ends the run with status 1: no timer runs after it (Bun at
// a7733435cf40: src/jsc/VirtualMachine.rs:1821, the loop is over once unhandled_error_counter is not 0).
const handledLate = Promise.reject(new Error("handled late"));
Promise.resolve().then(() => handledLate.catch(() => console.log("handled late: caught")));
Promise.reject(new Error("handled at once")).catch(e => console.log("handled at once:", e.message));
console.log("main done");
Bun.resolve("./nope.js", import.meta.dir);
setTimeout(() => console.log("a timer after the report (must not run)"), 0);
