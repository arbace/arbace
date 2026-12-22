// CR8 between managed worlds (doc/core/SPEC.md §36.16): the JavaScript side of the program quartet. Its script defines functions,
// Python's and OCaml's imports from it; scm_relay, ml_big and py_square are its imports, and
// py_square is called once here, before Python has started.
"use strict";
let early; try { early = "" + py_square(3); } catch (e) { early = e.message; }
function js_early() { return early; }
function js_len(s) { return s.length; }
function js_echo(s) { return s; }
function js_grin() { return "\ud83d\ude00"; }
function js_big() { return ml_big(); }
function js_relay(f, x) { return scm_relay(f, x); }
function js_fail(s) { throw new TypeError(s); }
function js_call_py(x) { return py_square(x) + 1; }
function js_any(f, x) { try { return f(x); } catch (e) { return -1; } }
