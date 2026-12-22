// CR8 between managed worlds (doc/core/SPEC.md §36.16): the JavaScript side of the program quartet. Its script defines functions
// only, Python's and OCaml's imports from it; scm_relay, ml_big and py_square are its imports.
"use strict";
function js_len(s) { return s.length; }
function js_echo(s) { return s; }
function js_grin() { return "\ud83d\ude00"; }
function js_big() { return ml_big(); }
function js_relay(f, x) { return scm_relay(f, x); }
function js_fail(s) { throw new TypeError(s); }
function js_call_py(x) { return py_square(x) + 1; }
function js_any(f, x) { try { return f(x); } catch (e) { return -1; } }
