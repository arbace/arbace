// CR8 between managed worlds (doc/core/SPEC.md §36.13): the JavaScript side of the program trio, a strict script run by jsi's
// machine (composed) or attached to corejs's evaluator from its lowered unit in trio.core (core). Its IR print is trio.jsir. Its
// script defines functions only; Scheme's side calls js_main, which runs the rows. The scm_, ml_ and c_ functions are its imports;
// the js_ functions are the others' imports from it (js_inc C's export). ForeignError is the world's (CR8-J8).
"use strict";

// a row's text through Scheme's display: one output stream for every world
function show(x) { scm_show(typeof x === "string" ? x : text(x)); }
function text(x) {
  if (typeof x === "string") return JSON.stringify(x);
  if (Array.isArray(x)) return "[" + x.map(text).join(", ") + "]";
  if (typeof x === "object" && x !== null) return "{" + Object.keys(x).map(k => k + ": " + text(x[k])).join(", ") + "}";
  return String(x);
}
// f's value, or what it threw: another world's error by its world and text, an Error of JavaScript's by its name and text
function caught(f) {
  try {
    return text(f());
  } catch (e) {
    if (e instanceof ForeignError) return "caught " + e.world + "'s: " + e.message;
    if (e instanceof Error) return "raised " + e.name + ": " + e.message;
    return "raised " + text(e);
  }
}
// the name of what f threw
function thrownName(f) { try { f(); return "nothing"; } catch (e) { return e.name; } }

// the others' imports from JavaScript
function js_square(x) { return x * x; }
function js_times(x, k = 10) { return x * k; }
function js_inc(x) { if (x < 0) throw new RangeError("negative " + x); return x + 1; }
function js_apply(f, x) { return f(x); }
function js_map(f, l) { return l.map(x => f(x)); }
function js_down(n) { return n === 0 ? 0 : scm_down(n - 1) + 1; }
let kept = null;
function js_hold_tally(t) { kept = t; scm_tally_add(t, 1); throw new Error("after one"); }
function js_rethrow(f) { try { return f(0); } catch (e) { throw e; } }
// for the control exit-through-js (tools/boundrun): the depth a recursion reaches before jsi's RangeError
function js_depth() { let n = 0; const r = () => { n++; r(); }; try { r(); } catch (e) { } return n; }
// for the collector's control (tools/boundrun): a closure of JavaScript's and one of OCaml's that hold each other
function js_make_cycle() { let other = null; const mine = x => x === 0 ? 0 : other(x - 1); other = ml_wrap(mine); return mine; }

function js_main() {
  // jobs (CR8-J9, ECMA-262 §9.5): each runs to its end before the next, though job A calls into Scheme, which calls JavaScript
  Promise.resolve().then(() => { scm_show("job A1"); scm_show("job A: scm_call_js(2) = " + caught(() => scm_call_js(2))); scm_show("job A2"); });
  Promise.resolve().then(() => scm_show("job B"));

  // values: copies, each side's encoding (CR8-J1 to CR8-J6)
  show(ml_join(", ", ["a", "λ", ""]));
  show(scm_scale(3, [["x", 1], ["é", -2]]));
  show(ml_succ(41));
  show(ml_succ(41n));
  show(ml_succ(2 ** 53 - 2));
  show(caught(() => ml_succ(1.5)));
  show(caught(() => ml_succ(2 ** 53)));
  show(caught(() => ml_succ(2 ** 53 - 1)));
  show(ml_succ(-(2 ** 53 - 1)));
  show(caught(() => ml_succ(-(2 ** 53))));
  show(caught(() => ml_adder(-(2 ** 53 - 1))(-1)));
  show(caught(() => ml_big()));
  show(caught(() => ml_succ(undefined)));
  show(caught(() => ml_succ(null)));
  show(ml_half(3));
  show(scm_upcase("λx"));
  show(caught(() => scm_upcase("a\uD800")));
  show(ml_echo("a\uD800b") === "a\uD800b");
  show(Array.from(ml_twice_bytes(new Uint8Array([1, 255]))));
  show(caught(() => ml_sum([1, , 3])));
  const sparse = [];
  sparse.length = 2 ** 32 - 1;
  show(caught(() => ml_sum(sparse)));
  const g = [1];
  Object.defineProperty(g, 1, { get() { return 2; }, enumerable: true, configurable: true });
  show(caught(() => ml_sum(g)));
  show(caught(() => ml_sum({ 0: 1, length: 1 })));
  // a cyclic array: the trap, not a crash; its text ends
  const cy = [1, 2];
  cy.push(cy);
  show(caught(() => ml_sum(cy)));
  const cz = [[1]];
  cz.push(cz);
  show(caught(() => ml_sum2(cz)));

  // functions by reference, both ways (CR8-J7)
  show(ml_map(x => x * x, [1, 2, 3]));
  const a = [1, 2];
  const b = scm_same_list(a);
  b[0] = 9;
  show(text(a) + " " + (a === b));
  const add5 = ml_adder(5);
  show(add5(10));
  show(ml_map(add5, [1, 2]));
  show(ml_same(js_square) === js_square);
  show(caught(() => add5(1, 2)));
  show(thrownName(() => new add5(1)));
  const o = { k: 3, f(x) { return this === undefined ? x : x * this.k; } };
  show(ml_map(o.f, [1, 2]));
  show(scm_apply(add5, 1));
  show(scm_call_js(4));
  show(ml_call_js(5));

  // generators and promises (CR8-J9, CR8-J10)
  show(caught(() => ml_apply(function* (x) { yield x; }, 1)));
  show(ml_apply(async x => x + 1, 1));
  show(caught(() => ml_apply(async x => { throw new TypeError("late"); }, 1)));
  show(caught(() => ml_apply(async x => { await null; return x; }, 1)));
  show([...(function* () { yield ml_succ(1); yield scm_call_js(3); })()]);
  (async () => { await null; scm_show("an async body after its await: ml_succ(1) = " + ml_succ(1)); })();
  Promise.resolve(7).then(v => scm_show("a job of js's after the outermost call returned: " + v));

  // errors (CR8-J8)
  const boom = new Error("boom");
  show(thrownIs(() => scm_relay(x => { throw boom; }, 1), boom));
  show(ml_guard(x => { throw new Error("no"); }, 1));
  show(caught(() => scm_fail("no luck")));
  show(caught(() => ml_div(1, 0)));
  show(thrownIs(() => ml_div(1, 0), null));
  show(scm_home());
  show(caught(() => ForeignError("x")));

  // a borrow of Scheme's held by a callback when an error passes: dead after
  show(scm_lend());
  show(caught(() => scm_tally_add(kept, 5)));
  show(caught(() => scm_tally_add(Object.create(Object.getPrototypeOf(kept)), 5)));

  // control: an escape of Scheme's through JavaScript's frames refused; the depth limit through JavaScript
  show(caught(() => scm_escape()));
  show(caught(() => scm_down(100000)));
  show(scm_down(3));

  // C: JavaScript calls C, which calls JavaScript; an error under C's frames refused at the export
  show(c_twice(5));
  show(caught(() => c_twice(-1)));
}
// the interface types of cr8-types (doc/core/SPEC.md §36.19), each in JavaScript's own form; a family's rows a function Scheme
// calls (js_rows_NAME), its imports from JavaScript beside it.
// Scalars: a u64 a Number that is a safe integer or a BigInt, a Number back (past 2^53 - 1 the trap); an f32 a Number that is
// a float32's value; a char a string of one code point, a scalar value
function js_u64_succ(n) { return n + 1; }
function js_f32_neg(x) { return -x; }
function js_char_up(c) { return c.toUpperCase(); }
function js_rows_scalars() {
  show(scm_u64_succ(41));
  show(caught(() => scm_u64_succ(-1)));
  show(caught(() => scm_u64_succ(18446744073709551614n)));
  show(caught(() => scm_u64_succ(18446744073709551615n)));
  show(caught(() => scm_u64_succ(18446744073709551616n)));
  show(ml_u64_succ(2 ** 53 - 2));
  show(caught(() => ml_u64_succ(2n ** 62n)));
  show(caught(() => ml_u64_succ(2n ** 62n - 1n)));
  show(scm_f32_neg(1.5));
  show(caught(() => scm_f32_neg(0.1)));
  show(scm_f32_neg(Math.fround(0.1)));
  show(scm_f32_neg(-Infinity));
  show(Number.isNaN(scm_f32_neg(NaN)));
  show(caught(() => scm_f32_neg(2 ** 128)));
  show(ml_f32_half(3));
  show(caught(() => ml_f32_third(1)));
  show(text(scm_char_up("λ")));
  show(text(scm_char_up("😀")));
  show(caught(() => scm_char_up("ab")));
  show(caught(() => scm_char_up("")));
  show(caught(() => scm_char_up("\uD800")));
  show(text(ml_char_succ("a")));
  show(caught(() => ml_char_succ("\uD7FF")));
  show(caught(() => ml_char_succ("\u{10FFFF}")));
  show(caught(() => ml_nan(2)));
  show(ml_nan(1));
  show(ml_nan(-1));
  show(caught(() => ml_nan(0)));
  show(ml_f32_half(-NaN));
  show(ml_f32_half(NaN));
}

// option, result, enum: an option undefined (or null) or the value, a result {tag, val}, an enum its case's name (CR8-T4 to
// CR8-T6, CR8-T8)
function js_opt_succ(o) { return o === undefined ? null : o + 1; }
function js_res_flip(r) { return { tag: r.tag === "ok" ? "err" : "ok", val: r.val }; }
function js_color_next(c) { return { red: "green", green: "blue", blue: "red" }[c]; }
function js_rows_variants() {
  show(text(scm_opt_succ(1)));
  show(text(scm_opt_succ(undefined)));
  show(text(scm_opt_succ(null)));
  show(caught(() => scm_opt_bad(1)));
  show(text(ml_opt_succ(41)));
  show(text(ml_opt_succ(undefined)));
  show(caught(() => ml_opt_succ("x")));
  show(caught(() => ml_opt_bad(1)));
  show(text(ml_safe_div(7, 2)));
  show(text(ml_safe_div(1, 0)));
  show(text(ml_res_flip({ tag: "ok", val: 5 })));
  show(text(scm_res_flip({ tag: "err", val: "no" })));
  show(caught(() => scm_res_flip({ tag: "ok" })));
  show(caught(() => scm_res_flip({ tag: "ok", val: 1, extra: 2 })));
  show(caught(() => scm_res_flip({ tag: "maybe", val: 1 })));
  show(caught(() => scm_res_flip({ tag: "ok", get val() { return 1; } })));
  show(caught(() => scm_res_flip(Object.create({ tag: "ok", val: 1 }))));
  show(caught(() => scm_res_flip(["ok", 1])));
  show(text(scm_res_flip({ [Symbol("s")]: 1, tag: "ok", val: 2 })));
  show(caught(() => scm_res_flip({ tag: "ok", val: "x" })));
  show(ml_color_next("red"));
  show(scm_color_next("blue"));
  show(caught(() => ml_color_next("purple")));
  show(caught(() => ml_color_next(0)));
}

// records: an ordinary object of the fields' own data properties; an option's field may be missing (CR8-T7, CR8-T8)
function js_point_move(p) { return { x: p.x + 1, label: p.label + "'" }; }
function js_rows_records() {
  show(text(ml_point_move({ x: 1, label: "a" })));
  show(text(scm_point_move({ label: "b", x: 5 })));
  show(caught(() => ml_point_move({ x: 1 })));
  show(caught(() => ml_point_move({ x: 1, label: "a", y: 2 })));
  show(caught(() => ml_point_move({ x: 1, get label() { return "a"; } })));
  show(caught(() => ml_point_move(new Map())));
  const err = new Error(); delete err.stack; err.x = 1; err.label = "e";
  show(caught(() => ml_point_move(err)));
  show(text(ml_vec_scale({ a: 1.5, b: -2 })));
  show(ml_greet({ name: "Ada", nick: "A" }));
  show(ml_greet({ name: "Ada" }));
  show(ml_greet({ name: "Ada", nick: undefined }));
  show(caught(() => ml_greet({ nick: "A" })));
  class P { constructor() { this.x = 3; this.label = "c"; } }
  show(text(scm_point_move(new P())));
  show(caught(() => ml_vec_bad(0)));
}

// several results: an Array of them (CR8-T9)
function js_divmod(a, b) { return [Math.trunc(a / b), a % b]; }
function js_pair_bad() { return [1]; }
function js_num_str(n) { return [n + 1, "j"]; }
function js_rows_results() {
  show(text(ml_divmod(7, 2)));
  show(text(scm_divmod(-7, 2)));
  show(ml_apply2(x => [x, x * x], 3));
  show(caught(() => ml_apply2(x => [x], 3)));
  show(caught(() => scm_one_value(1)));
  show(caught(() => scm_three(1, 2)));
  show(text(ml_num_str(1)));
  show(text(scm_num_str(1)));
}

// a handle inside another type (§36.19): OCaml's cells handed out in a list, an option, a tuple and a record; Scheme's tallies
// lent in a list, one kept
let keptTally = null;
function js_tallies_sum(l) { keptTally = l[0]; let s = 0; for (const t of l) s += scm_tally_add(t, 0); return s; }
function js_tallies_check(l) { return l.length; }
function js_rows_handles() {
  const cs = ml_cells(3);
  show(cs.length + " " + ml_cells_sum(cs));
  show(ml_cells_sum([cs[1], cs[1]]));
  drop_cell(cs[2]);
  show(caught(() => ml_cells_sum(cs)));
  show(caught(() => { drop_cell(cs[0]); drop_cell(cs[1]); return "both dropped"; }));
  const o = ml_cell_opt(5);
  show(ml_cells_sum([o]));
  drop_cell(o);
  show(text(ml_cell_opt(0)));
  show(caught(() => ml_cells_big(3)));
  const r = ml_cell_named(7);
  show(r.label + " " + ml_cells_sum([r.c]));
  drop_cell(r.c);
  show(scm_lend_tallies());
  show(caught(() => scm_tally_add(keptTally, 1)));
  show(caught(() => ml_cells_twice(0)));
  show(caught(() => ml_cells_cdc(0)));
}

// whether f threw want itself (null: whether it threw a ForeignError, an Error too)
function thrownIs(f, want) {
  try { f(); return "nothing"; } catch (e) { return want === null ? (e instanceof ForeignError) + " " + (e instanceof Error) : e === want; }
}
