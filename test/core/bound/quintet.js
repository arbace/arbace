// CR8 between managed worlds (doc/core/SPEC.md §36.25): the JavaScript side of the program quintet. Its script defines functions,
// the others' imports from it; the hs_ functions and scm_relay are its imports, and hs_square is called once here, before Haskell
// has started.
"use strict";
let early; try { early = "" + hs_square(3); } catch (e) { early = e.message; }
function js_early() { return early; }
function js_grin() { return "\ud83d\ude00"; }
function js_lone() { return "a\ud800"; }
function js_echo(s) { return s; }
function js_relay(f, x) { return scm_relay(f, x); }
function js_fail(s) { throw new TypeError(s); }
function js_call_hs(x) { return hs_square(x) + 1; }
function js_any(f, x) { try { return f(x); } catch (e) { return -1; } }
// a value of every type that crosses, given to Haskell's hs_turn and turned again (as scm_via)
function js_via(v) {
  const [[n, b, d], [s, y], l, f] = hs_turn(v);
  const z = new Uint8Array(y.length + 1); z.set(y); z[y.length] = 3;
  return [[n - 1, !b, d * 2], [s + "j", z], l.slice(1), x => f(f(x))];
}
// a resource of JavaScript's, and Haskell's counter used by JavaScript
function js_new(n) { return { n }; }
function js_plus(p, k) { return p.n += k; }
function js_free(p) { scm_show("pad freed"); p.n = -1; }
function js_lent(c) { return hs_plus(c, 5); }
function js_count() {
  const c = hs_new(30); hs_plus(c, 2); const r = hs_plus(c, 3); drop_counter(c); return r;
}
// the types of doc/core/SPEC.md §36.28, each through a function of Haskell's
function js_mix(v) { const w = hs_mix(v); w.n += 1; return w; }
function js_div2(a, b) { const [q, r] = hs_divmod(a, b); return [10 * q + r, "j"]; }
// Haskell's counters had in a list, lent back and dropped
function js_counters(n) {
  try {
    const cs = hs_counters(n).map(p => p[0]);
    const s = hs_counters_sum(cs);
    for (const c of cs) drop_counter(c);
    return { tag: "ok", val: s };
  } catch (e) { return { tag: "err", val: e.message }; }
}
