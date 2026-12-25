// jsi run's setInterval and clearInterval (doc/js/SPEC.md §11.7.1, "jsi run's host"; HTML's timers): a handle a positive
// integer, each new one greater; the callback's arguments those after the delay; an interval armed again after its callback,
// so equal deadlines run in the order they were armed (setTimeout's order); clearInterval clears an interval, from its own
// callback too, and a timeout (one map of active timers); a handle that is no timer's is ignored; a cleared interval of a long
// delay does not keep the run.
var log = [];
var a = setInterval(function (x, y) {
  log.push("a" + x + y);
}, 0, 1, 2);
setTimeout(function () { log.push("t"); }, 0);
var b = setInterval(function () {
  log.push("b");
  if (log.length >= 7) {
    clearInterval(a);
    clearInterval(b);
    print(log.join(" "));
  }
}, 0);
var gone = setTimeout(function () { log.push("never"); }, 0);
clearInterval(gone);
clearInterval(gone);
clearInterval(undefined);
clearInterval(12345);
var long = setInterval(function () { log.push("long"); }, 100000);
clearInterval(long);
print([typeof a, a > 0, b > a, gone > b, long > gone, a === Math.floor(a)].join(" "));
var n = 0;
var c = setInterval(function () {
  n++;
  if (n === 3) {
    clearInterval(c);
    setTimeout(function () { print("c ran " + n + " times"); }, 20);
  }
}, 5);
try {
  setInterval("1");
} catch (e) {
  print(e instanceof TypeError);
}
print([setInterval.length, clearInterval.length, setInterval.name, clearInterval.name].join(" "));
