// node-uncaught-exit (crops-silent-1223): process.exit in an unhandledRejection listener ends the run with its code, the exit
// listeners called with it, and the second rejection is not reported (Node's documentation, "Process": process.exit, 'exit').
// jsi's driver crashed here (a Go panic, status 2), the listeners' call outside the task's protection. Written from that
// documentation, as node-rejection's is: no Node is on main's host or among its pins.
process.on("exit", (code) => console.log("exit", code));
process.on("unhandledRejection", (r) => { console.log("unhandledRejection", r.message); process.exit(3); });
Promise.reject(new Error("first"));
Promise.reject(new Error("second"));
