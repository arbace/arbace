// The counts a JavaScript function takes (doc/core/SPEC.md §36.13), for arbace.kernel.bound's check alone: no program's side. Its
// IR is arity.jsir (bin/jsi lower --strict).
"use strict";
function js_default(f, x = 0) { return f(x); }
function js_optional(f = 0) { return f; }
function js_rest(f, ...xs) { return f(xs.length); }
