// jsi run's clearTimeout (doc/js/SPEC.md §11.7.1, "jsi run's host"; the user's word of 2026-12-25: as Bun does it): one map of
// active timers, so clearTimeout and clearInterval each clear a timeout or an interval; a missing handle or one that is no
// timer's is ignored; it works from the timer's own callback; a cleared timer no longer keeps the run.
var log = [];
var t1 = setTimeout(function () { log.push("t1"); }, 0);
clearInterval(t1);
var i1 = setInterval(function () { log.push("i1"); }, 0);
clearTimeout(i1);
clearTimeout();
clearTimeout(undefined);
clearTimeout(null);
clearTimeout(12345);
clearTimeout(t1);
var t2 = setTimeout(function () {
  clearTimeout(t2);
  log.push("t2");
}, 0);
var n = 0;
var i2 = setInterval(function () {
  n++;
  log.push("i2-" + n);
  if (n === 3) clearTimeout(i2);
}, 1);
clearTimeout(setTimeout(function () { log.push("long timeout"); }, 100000));
clearInterval(setInterval(function () { log.push("long interval"); }, 100000));
setTimeout(function () { print(log.join(" ")); }, 50);
print([typeof clearTimeout, clearTimeout.length, clearTimeout.name, clearTimeout(i1) === undefined].join(" "));
