// node-uncaught (crops-silent-1223): process.on's listeners of unhandledRejection and uncaughtException are called, and with
// them the run goes on (Node's documentation, "Process": 'unhandledRejection' with the reason and the promise, once the job
// queue is empty; 'uncaughtException' with the error and the origin "uncaughtException", the default of printing and exiting 1
// replaced); jsi took both listeners and never called them, ending at the first. The statement is written from that
// documentation (Node's own run is main's to record).
process.on("unhandledRejection", (reason, p) => console.log("unhandledRejection", reason.message, p instanceof Promise));
process.on("uncaughtException", (e, origin) => console.log("uncaughtException", e.message, origin));
Promise.reject(new Error("rejected"));
setTimeout(() => {
  console.log("a timer throws");
  throw new Error("thrown");
}, 0);
setTimeout(() => console.log("the run goes on"), 20);
console.log("the script ends");
