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

// the interface types of cr8-types (§36.19) for Python's column (§36.20, CR8-T12 to CR8-T18): trio's probes, JavaScript's calls of
// Python's (their values an array back to Python, a list of Python's cups lent and made) and its catch of Python's bad cups
function js_u64_succ(n) { return n + 1; }
function js_f32_neg(x) { return -x; }
function js_char_up(c) { return c.toUpperCase(); }
function js_opt_succ(o) { return o === undefined ? null : o + 1; }
function js_res_flip(r) { return { tag: r.tag === "ok" ? "err" : "ok", val: r.val }; }
function js_color_next(c) { return { red: "green", green: "blue", blue: "red" }[c]; }
function js_point_move(p) { return { x: p.x + 1, label: p.label + "'" }; }
function js_divmod(a, b) { return [Math.trunc(a / b), a % b]; }
function js_rows_py() {
  return [py_u64_succ(2 ** 53 - 2), py_f32_half(-3), py_char_up("\ud83d\ude00"), py_opt_succ(5), py_opt_succ(undefined),
          py_res_flip({ tag: "ok", val: 9 }), py_color_next("green"), py_point_move({ x: -1, label: "j" }), py_divmod(9, 4)];
}
function js_pair_py(k) { const r = py_pair_bad(k); return r[0] + r[1]; }
function js_cups_sum(cs) { let s = 0; for (const c of cs) s += py_cup_get(c); return s; }
function js_cups_take(n) { const cs = py_cups(n); const s = js_cups_sum(cs); for (const c of cs) drop_cup(c); return s; }
function js_cups_back(n) { const cs = py_cups(n); const s = py_cups_sum(cs); for (const c of cs) drop_cup(c); return s; }
function js_cups_bad() { try { py_cups_bad(); return "made"; } catch (e) { return e.message; } }
function js_num_str(n) { return [n + 1, "j"]; }
function js_num_str_via_py(n) { const [a, s] = py_num_str(n); return [a + 1, s + "!"]; }
function js_cups_same() { const cs = py_cups_same(); const s = py_cup_get(cs[0]) + py_cup_get(cs[1]); drop_cup(cs[0]); drop_cup(cs[1]); return s; }
