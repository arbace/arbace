// node-uncaught (crops-silent-1223): process.on's listeners of unhandledRejection and uncaughtException are called, and with
// them the run goes on. Node's documentation ("Process"; "Events"; "Errors"; queueMicrotask in "Globals"; the CLI's
// --unhandled-rejections): 'unhandledRejection' with the reason and the promise, each promise once the job queue is empty;
// with no such listener the rejection is an uncaught exception of origin "unhandledRejection", a reason that is no Error given
// as an Error whose code is ERR_UNHANDLED_REJECTION; 'uncaughtException' with the error and its origin; a queueMicrotask
// callback's exception is an uncaught exception; a listener's this is process; off takes a listener away. jsi took both
// listeners and never called them, ending at the first. The statement is written from that documentation, as node-rejection's
// is: no Node is on main's host or among its pins.
const onRejection = function (reason, p) { console.log("unhandledRejection", reason.message, p instanceof Promise, this === process); };
process.on("unhandledRejection", onRejection);
process.on("uncaughtException", function (e, origin) { console.log("uncaughtException", e.code || e.message, origin, this === process); });
Promise.reject(new Error("rejected"));
Promise.reject(new Error("rejected again"));
queueMicrotask(() => { throw new Error("from a microtask"); });
setTimeout(() => {
  console.log("a timer throws");
  process.off("unhandledRejection", onRejection);
  Promise.reject(7);
  throw new Error("thrown");
}, 0);
setTimeout(() => console.log("the run goes on"), 20);
console.log("the script ends");
