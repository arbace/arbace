// jsi run's queueMicrotask: a callback's throw is uncaught, the run's outcome, as Bun's process ends on an uncaught exception
// (HTML reports it and goes on; jsi, as Bun, does not): the jobs after it do not run.
queueMicrotask(function () { print("first"); throw new RangeError("boom"); });
queueMicrotask(function () { print("second"); });
print("script");
