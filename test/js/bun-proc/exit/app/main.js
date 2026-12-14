// process.exitCode is the status of a process that ends by itself (JS10.3); the exit listeners see it.
process.on("exit", (code) => console.log("exit listener", code, process.exitCode));
setTimeout(() => console.log("the loop runs to its end"), 10);
process.exitCode=3;
console.log("exitCode set");
