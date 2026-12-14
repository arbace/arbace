// the shape control (JS9.4): a strict function's call in tail position (js.call :tail true) against B's sloppy one
function f(g) { "use strict"; return g(); }
