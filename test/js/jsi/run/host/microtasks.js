// jsi run's queueMicrotask (doc/js/SPEC.md §11.7.1, "jsi run's host"; HTML's queueMicrotask): its callback a job of the agent's
// job queue, the promise jobs' own (ECMA-262 §9.5.5 HostEnqueuePromiseJob, HTML's microtask queue), so microtasks and promise
// reactions run in the order queued (FIFO), every one before the next timer; a callback that is not callable a TypeError.
var log = [];
setTimeout(function () { log.push("t1"); queueMicrotask(function () { log.push("m4"); }); }, 0);
Promise.resolve().then(function () { log.push("p1"); queueMicrotask(function () { log.push("m3"); }); });
queueMicrotask(function () { log.push("m1"); Promise.resolve().then(function () { log.push("p3"); }); });
Promise.resolve().then(function () { log.push("p2"); });
queueMicrotask(function () { log.push("m2"); });
setTimeout(function () { log.push("t2"); print(log.join(" ")); }, 0);
log.push("sync");
print([typeof queueMicrotask, queueMicrotask.length, queueMicrotask.name].join(" "));
try {
  queueMicrotask(1);
} catch (e) {
  print(e instanceof TypeError);
}
print(Object.getOwnPropertyDescriptor(globalThis, "queueMicrotask").enumerable);
