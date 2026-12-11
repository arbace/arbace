// §11.4.2: the call depth past its limit (implementation-defined, 4,000) is a RangeError, catchable; a sloppy recursion
// (no tail call) reaches it.
function deep(n) { return 1 + deep(n + 1); }
try { deep(0); } catch (e) { print(e instanceof RangeError); print(e.message); }
var d = 0;
function count() { d++; count(); }
try { count(); } catch (e) { print(d > 1000 && d <= 4000); }
