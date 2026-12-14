// the shape control (JS9.4): a sloppy function's call (no :tail) against A's strict one in tail position
function f(g) { "use sloppy"; return g(); }
