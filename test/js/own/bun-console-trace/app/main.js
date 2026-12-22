// console.trace as Bun prints it (queue 689; JavaScriptCore's ConsoleClient::trace, a log-level message, and Bun's write_trace,
// src/jsc/ConsoleObject.rs at bun-v1.4.5): on standard output, the arguments as console.log formats them when there are any,
// then the stack where it is called, a line a frame as an error's report prints them; no "Trace:" header, nothing on standard
// error, the layer's own frames hidden, Error.stackTraceLimit's frames, a group's indentation on the arguments alone.
function inner() { console.trace("hello %s", "world", 42); }
function outer() { inner(); }
outer();
console.trace();
console.group("a group");
console.trace({ a: 1 });
console.groupEnd();
Error.stackTraceLimit = 1;
(function f() { (function g() { console.trace("one frame"); })(); })();
Error.stackTraceLimit = 0;
console.trace("no frame");
Error.stackTraceLimit = 10;
async function later() { await null; console.trace("after an await"); }
await later();
console.log("end");
