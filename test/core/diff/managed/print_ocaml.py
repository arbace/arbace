"""gen.py's printer for OCaml 5.5 (arguments right to left, ocamlc's order: doc/ocaml/OCAML-SURVEY.md)."""
from funbase import Fun, body, hole, raw
from tree import walk

PRELUDE = r'''(* made by test/core/diff/managed/gen.py: %s *)
open Effect
open Effect.Deep
exception E1 of int
exception E2 of string
exception Fuel
type v = A of int | B of int * string | N of v * v
type _ Effect.t += Ask : int -> int Effect.t | Tell : int -> unit Effect.t
let fuel = ref 0
let lines = ref 0
let tick () = decr fuel; if !fuel < 0 then raise Fuel
let show_i = string_of_int
let show_f x = if x <> x then "nan" else Printf.sprintf "%%.17g" x
let show_b = string_of_bool
let show_s s = "\"" ^ String.escaped s ^ "\""
let show_l l = "[" ^ String.concat "; " (List.map string_of_int l) ^ "]"
let show_a a = "|" ^ show_l (Array.to_list a)
let rec show_v = function A n -> "(A " ^ show_i n ^ ")" | B (n, s) -> "(B " ^ show_i n ^ " " ^ show_s s ^ ")" | N (l, r) -> "(N " ^ show_v l ^ " " ^ show_v r ^ ")"
let out id s = incr lines; if !lines < 120 then (print_int id; print_string (" " ^ s ^ "\n"))
let rec take l n = match l with x :: r when n > 0 -> x :: take r (n - 1) | _ -> []
let cut_l l = if List.length l > 9 then take l 9 else l
let cut_s s = if String.length s > 24 then String.sub s 0 24 else s
let cut_v v = let rec go n = function N (l, r) -> if n = 0 then A 0 else let r = go (n - 1) r in N (go (n - 1) l, r) | B (x, s) -> B (x, cut_s s) | v -> v in go 4 v
let ftoi x = if x > -1e18 && x < 1e18 then int_of_float x else 0
let imod a n = let r = a mod n in if r < 0 then r + n else r
let caught = function E1 n -> "E1 " ^ show_i n | E2 s -> "E2 " ^ show_s s | Fuel -> "Fuel" | Division_by_zero -> "div" | Invalid_argument s -> "invalid " ^ s
  | Not_found -> "not found" | Failure s -> "failure " ^ s | Fun.Finally_raised (E1 n) -> "finally E1 " ^ show_i n | Fun.Finally_raised _ -> "finally" | Match_failure _ -> "match"
  | Effect.Unhandled _ -> "unhandled" | Continuation_already_resumed -> "resumed" | CamlinternalLazy.Undefined -> "undefined" | _ -> "other"
let program id f = fuel := 3000; lines := 0;
  (match f () with () -> print_string (string_of_int id ^ " end\n") | exception x -> print_string (string_of_int id ^ " ended " ^ caught x ^ "\n"))
'''
TY = {"I": "int", "F": "float", "B": "bool", "S": "string", "L": "int list", "A": "int array", "C": "(int -> int)", "V": "v"}
BIN = {"add": "+", "sub": "-", "mul": "*", "quo": "/", "rem": "mod", "and": "land", "or": "lor", "xor": "lxor", "lt": "<", "le": "<=", "gt": ">",
       "eq": "=", "ne": "<>", "fless": "<", "fle": "<=", "feq": "=", "fne": "<>", "seq": "=", "and2": "&&", "or2": "||", "sapp": "^", "cons": "::",
       "lapp": "@", "fadd": "+.", "fsub": "-.", "fmul": "*.", "fdiv": "/."}
UN = {"neg": "-", "not": "not", "itof": "float_of_int", "ftoi": "ftoi", "itos": "string_of_int", "rev": "List.rev", "fneg": "-.", "fabs": "abs_float",
      "fsqrt": "sqrt"}


def file(texts, seeds):
    return PRELUDE % f"seeds {seeds[0]} to {seeds[-1]}" + "\n".join(texts)


class Printer(Fun):
    UNIT = "()"
    TICK = "tick ()"

    def text(self):
        p, s = self.prog, self.seed
        defs = [self.top_def(x) for x in p["tops"]]
        if self.nested:
            return f"let p{s} () =\n" + "\n".join(d + " in" for d in defs) + f"\n  {self.block(p['main'])}\nlet () = program {s} p{s}\n"
        return "\n".join(defs) + f"\nlet p{s} () = {self.block(p['main'])}\nlet () = program {s} p{s}\n"

    def top_def(self, s):
        if s[0] == "let":
            return f"let {self.nm(s[1])} : {TY[s[2]]}{' ref' if s[1] in self.mut else ''} = {'ref ' if s[1] in self.mut else ''}{self.expr(s[3])}"
        fs = s[1] if s[0] == "fns" else [s]
        rec = "rec " if any(x and x[0] == "call" and x[2] == fs[0][1] for x in walk(fs)) else ""
        return f"let {rec}" + "\nand ".join(self.fundef(f) for f in fs)

    def fundef(self, s):
        _, name, ps, ret, b = s
        return f"{self.nm(name)} {' '.join(f'({q} : {TY[t]})' for q, t in ps) or '()'} : {TY[ret]} = {self.refs(ps, self.function(ps, ret, b))}"

    def refs(self, ps, b):
        for q, _ in ps:
            if q in self.mut:
                b = f"let {q} = ref {q} in {b}"
        return b

    def SEQ(self, a, b):
        return a if b == self.UNIT else f"({a};\n    {b})"

    def LET(self, v, t, e, b):
        return f"(let {v} = {'ref ' if v in self.mut else ''}{e} in\n    {b})"

    def LETFN(self, v, x, f, b):
        return f"(let {v} {x} = {self.refs([(x, 'I')], f)} in\n    {b})"

    def IF(self, c, a, b):
        return f"(if {c} then {a})" if b == self.UNIT and self.p(0.5) else f"(if {c} then {a} else {b})"

    def RAISE(self, k, e):
        return f"(raise ({k} {e}))" if self.p(0.7) else f"(raise_notrace ({k} {e}))"

    def exc(self, n):
        return "X" + n

    def ESCAPE(self, n, e):
        return f"(raise {self.exc(n)})" if e is None else f"(raise ({self.exc(n)} {e}))"

    def CATCH(self, n, t, b):
        x = self.exc(n)
        return f"(let exception {x} of {TY[t]} in try {b} with {x} r -> r)" if t else f"(let exception {x} in try {b} with {x} -> ())"

    def NEXT(self, i):
        return f"loop{i} ({i} + 1)"

    def FOR(self, i, n, b):
        return f"(let rec loop{i} {i} = if {i} < {n} then (tick (); {b}) in loop{i} 0)"

    def TRY(self, b, kind, x, h):
        pat = {"E1": f"E1 {x}", "E2": f"E2 {x}", "any": "(E1 _ | E2 _ | Division_by_zero | Invalid_argument _)"}[kind]
        if self.p(0.3):
            return f"(match {b} with () -> () | exception {pat} -> {h})"
        return f"(try {b} with {pat} -> {h})"

    def FINALLY(self, b, f):
        k = self.r.randrange(3)
        if k == 0:
            return f"(Fun.protect ~finally:(fun () -> {f}) (fun () -> {b}))"
        n = f"fin{self.r.randrange(10**6)}"
        return f"(let {n} () = {f} in match {b} with () -> {n} () | exception e -> {n} (); raise e)"

    def GUARD(self, b):
        return f"(try {b} with x -> out {self.seed} (\"caught \" ^ caught x))"

    def SET(self, v, e):
        return f"{self.nm(v)} := {e}"

    def ASET(self, a, i, e):
        return f"{a}.({i}) <- {e}"

    def PRINT(self, t, e):
        return f"out {self.seed} (show_{t.lower()} {e})"

    def VAR(self, v):
        return ("!" if v in self.mut else "") + self.nm(v)

    def OP(self, k, a):
        if k in BIN:
            return f"({a[0]} {BIN[k]} {a[1]})"
        if k in UN:
            return f"({UN[k]} {a[0]})"
        if k == "callc":
            return f"({a[0]} {a[1]})"
        if k in ("min", "max"):
            return f"({self.r.choice([k, 'Int.' + k])} {a[0]} {a[1]})"
        if k == "ifx":
            return f"(if {a[0]} then {a[1]} else {a[2]})"
        if k == "aget":
            return f"{a[0]}.({a[1]})"
        if k == "mkarr":
            return f"(Array.make {a[0]} {a[1]})"
        if k == "va":
            return f"(A {a[0]})"
        return f"({k[1].upper()} ({a[0]}, {a[1]}))"

    def e_int(self, e):
        return f"({e[2]})" if e[2] < 0 else str(e[2])

    def e_flt(self, e):
        return {"nan": "nan", "inf": "infinity", "-inf": "neg_infinity"}.get(e[2], f"({e[2]})" if e[2][0] == "-" else e[2])

    def e_bool(self, e):
        return "true" if e[2] else "false"

    def e_str(self, e):
        return '"' + e[2].replace("\\", "\\\\").replace('"', '\\"').replace("\t", "\\t").replace("\n", "\\n") + '"'

    def e_list(self, e):
        return "[" + "; ".join(self.expr(x) for x in e[2]) + "]"

    def e_arr(self, e):
        return "[|" + "; ".join(self.expr(x) for x in e[2]) + "|]"

    def e_shl(self, e):
        return f"({self.expr(e[2])} lsl {e[3]})"

    def e_shr(self, e):
        return f"({self.expr(e[2])} {self.r.choice(['asr', 'asr', 'lsr'])} {e[3]})"

    def e_len(self, e):
        return f"({ {'S': 'String', 'L': 'List', 'A': 'Array'}[e[2][1]]}.length {self.expr(e[2])})"

    def e_ix(self, e):
        return f"(imod {self.expr(e[2])} (Array.length {self.expr(e[3])}))"

    def e_cut(self, e):
        return f"(cut_{e[1].lower()} {self.expr(e[2])})"

    def e_lam(self, e):
        return f"(fun {e[2]} -> {self.expr(e[3])})"

    def e_fold(self, e):
        _, _, x, a, b, i, l = e
        i, l = self.expr(i), self.expr(l)
        if self.p(0.5):
            return f"(List.fold_left (fun {a} {x} -> {self.expr(b)}) {i} {l})"
        return f"(let rec go {a} = function [] -> {a} | {x} :: l -> go {self.expr(b)} l in go {i} {l})"

    def e_map(self, e):
        return f"(List.map (fun {e[2]} -> {self.expr(e[3])}) {self.expr(e[4])})"

    def e_filter(self, e):
        return f"(List.filter (fun {e[2]} -> {self.expr(e[3])}) {self.expr(e[4])})"

    def e_call(self, e):
        return "(" + " ".join([self.nm(e[2])] + ([self.expr(x) for x in e[3]] or ["()"])) + ")"

    def e_match(self, e):
        _, _, v, a, x, b, c, y, l, r, z = e
        return f"(match {self.expr(v)} with A {a} -> {self.expr(x)} | B ({b}, {c}) -> {self.expr(y)} | N ({l}, {r}) -> {self.expr(z)})"

    def e_lcase(self, e):
        _, _, l, n, h, t, c = e
        return f"(match {self.expr(l)} with [] -> {self.expr(n)} | {h} :: {t} -> {self.expr(c)})"


# -- what only OCaml has
I = lambda *ns: [(n, "I", False) for n in ns]  # noqa: E731


def x_while(g):
    i, a = g.new("i"), g.new("a")
    b = body(g, [(i, "I", False), (a, "I", False)])
    return raw(f"(let r = ref ", hole(g), f" and n = ref 0 in while !n < 4 do let {i} = !n and {a} = !r in ", b, "; r := !r + ", hole(g, vs=I(i, a)),
               f"; incr n done; for {i} = 3 downto 1 do let {a} = !r in r := !r - ", hole(g, vs=I(i, a)), f" done; out {g.seed} (show_i !r))")


def x_polyvar(g):
    a, b = g.new("a"), g.new("b")
    return raw("(let f = function `Zero -> 0 | `One ", a, " -> ", hole(g, vs=I(a)), f" | `Two ({a}, {b}) -> ", hole(g, vs=I(a, b)), " | `F x when x < 0.5 -> 1 | `F x -> ftoi x in ",
               f"out {g.seed} (show_l (List.map f [`Zero; `One ", hole(g), "; `Two (", hole(g), ", ", hole(g), "); `F ", hole(g, "F"), "])))")


def x_effect(g):
    n, x = g.new("n"), g.new("x")
    return raw(f"(let s = ref 0 in let r = (match (let {x} = perform (Ask ", hole(g), ") in ", body(g, I(x)), f"; perform (Tell {x}); {x} + perform (Ask ", hole(g, vs=I(x)),
               f")) with v -> v + !s | exception E1 {n} -> ", hole(g, vs=I(n)), f" | effect (Ask {n}), k -> if ", hole(g, "B", vs=I(n)), " then continue k ", hole(g, vs=I(n)),
               f" else (try continue k {n} with Not_found -> 7) | effect (Tell {n}), k -> s := !s + {n}; if ", hole(g, "B", vs=I(n)), " then continue k () else discontinue k (E1 ", hole(g, vs=I(n)),
               f")) in out {g.seed} (show_i r); out {g.seed} (show_i !s))")


def x_effect_gen(g):
    """a generator by a deep handler, its continuation kept in a structure and resumed from outside"""
    x, y = g.new("x"), g.new("y")
    return raw(f"(let module G = struct type t = Done | Next of int * (unit, t) continuation end in let start f = match f () with () -> G.Done | effect (Tell n), k -> G.Next (n, k) in "
               f"let rec pull acc = function G.Done -> acc | G.Next (n, k) -> out {g.seed} (show_i n); pull (acc - n) (if n = 7 then (try discontinue k Not_found with Not_found -> G.Done) else continue k ()) in "
               f"out {g.seed} (show_i (pull ", hole(g), f" (start (fun () -> try List.iter (fun {x} -> ", body(g, I(x)), "; perform (Tell ", hole(g, vs=I(x)), f"); let {y} = {x} + 1 in if ", hole(g, "B", vs=I(x, y)),
               f" then perform (Tell {y})) ", hole(g, "L"), f" with E1 {x} -> perform (Tell {x}))))))")


def x_effect_finally(g):
    x = g.new("x")
    return raw("(let r = (try (try Fun.protect ~finally:(fun () -> ", body(g), f"; out {g.seed} \"fin\") (fun () -> let {x} = perform (Ask ", hole(g), f") in ", hole(g, vs=I(x)),
               ") with Division_by_zero -> perform (Ask 1)) with effect (Ask n), k -> if n land 1 = 0 then continue k (n / 2) else discontinue k (E1 n)) in ", f"out {g.seed} (show_i r))")


def x_record(g):
    a = g.new("a")
    return raw(f"(let module R = struct type t = {{ mutable x : int; y : float; f : int -> int }} type fr = {{ mutable u : float; w : float }} end in let r = {{ R.x = ", hole(g), "; y = ", hole(g, "F"),
               f"; f = (fun {a} -> ", hole(g, vs=I(a)), f") }} in let q = {{ r with R.x = r.f r.x }} in r.x <- r.x + 1; q.x <- q.x - r.x; let z = {{ R.u = r.y; w = ", hole(g, "F"),
               f" }} in z.u <- z.u +. z.w; let z2 = {{ z with w = z.u }} in out {g.seed} (show_l [r.x; q.x; q.f 2]); out {g.seed} (show_f z.u); out {g.seed} (show_b (z = z2 || compare z z2 < 0)); out {g.seed} (show_f z2.w))")


def x_farray(g):
    i = g.new("i")
    return raw("(let a = [| ", hole(g, "F"), "; ", hole(g, "F"), f"; 1.5 |] in let b = Array.map (fun x -> x *. ", hole(g, "F"), f") a in for {i} = 0 to 3 do (try a.({i}) <- a.({i}) +. b.(2 - {i}) with Invalid_argument _ -> out {g.seed} (show_i {i})) done; ",
               f"Array.iter (fun x -> out {g.seed} (show_f x)) a; out {g.seed} (show_f (Array.fold_left ( +. ) 0.0 b)); out {g.seed} (show_b (a = b)); out {g.seed} (show_i (compare a b)))")


def x_curry(g):
    a, b, c = g.new("a"), g.new("b"), g.new("c")
    return raw(f"(let f {a} = ", body(g, I(a)), f"; fun {b} {c} -> ", hole(g, vs=I(a, b, c)), " in let h = f ", hole(g), " in let k = h ", hole(g), f" in out {g.seed} (show_i (k 1 + k 2)); let o ?(w = ", hole(g), f") ~z {a} = ",
               hole(g, vs=I(a, "w", "z")), f" in out {g.seed} (show_i (o ~z:", hole(g), " ", hole(g), f")); out {g.seed} (show_i (o ~w:3 5 ~z:4)); let ap g x = g x in out {g.seed} (show_i (ap f 1 2 3)); out {g.seed} (show_i (ap h 2 3)))")


def x_lazy(g):
    return raw("(let n = ref 0 in let l = lazy (incr n; if !n < 2 && ", hole(g, "B"), " then raise Not_found; ", hole(g), f") in (try out {g.seed} (show_i (Lazy.force l)) with Not_found -> out {g.seed} \"nf\"); "
               f"(try out {g.seed} (show_i (Lazy.force l)) with Not_found -> out {g.seed} \"nf\"); (match l with lazy x -> out {g.seed} (show_i x) | exception Not_found -> ()); out {g.seed} (show_i !n))")


def x_ints(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"(let {a} = ", hole(g), f" and {b} = ", hole(g), f" in out {g.seed} (show_l [max_int + {a}; min_int - {b}; abs {a}; {a} * {b}; {a} lsr 1; lnot {b}; compare {a} {b}; succ {a}; pred {b}]); "
               f"out {g.seed} (Int64.to_string (Int64.mul (Int64.of_int {a}) (Int64.add (Int64.of_int {b}) 9007199254740993L))); out {g.seed} (Int32.to_string (Int32.add (Int32.of_int {a}) (Int32.shift_left (Int32.of_int {b}) 7))); "
               f"out {g.seed} (Printf.sprintf \"%d %x %5d|%-4d|%s\" {a} {b} (Int64.to_int (Int64.shift_right (Int64.of_int {b}) 3)) (Nativeint.to_int (Nativeint.neg (Nativeint.of_int {a}))) (Int64.to_string (Int64.div Int64.min_int (Int64.of_int {b})))); "
               f"out {g.seed} (show_b (Int64.equal (Int64.of_int {a}) (Int64.of_int {b}) || Int32.compare (Int32.of_int {a}) 5l > 0)); out {g.seed} (show_i (Int64.to_int (Int64.of_float (float_of_int ({a} asr 12))))))")


def x_string(g):
    a = g.new("a")
    return raw(f"(let {a} = ", hole(g, "S"), f" in let b = Bytes.of_string ({a} ^ \"ab\") in Bytes.set b 0 'Z'; Bytes.unsafe_set b 1 (Char.chr (", hole(g), f" land 127)); out {g.seed} (show_s (Bytes.to_string b)); "
               f"out {g.seed} (show_i (compare {a} ", hole(g, "S"), f")); (match String.index_opt {a} 'a' with Some i -> out {g.seed} (show_i i) | None -> ()); out {g.seed} (show_s (String.sub {a} ", hole(g, d=1), " 1)))")


def x_match(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"(let f l o = match l, o with ({a} :: ({b} :: _ as t), Some 0) when ", hole(g, "B", vs=[(a, "I", False), (b, "I", False), ("t", "L", False)]), " -> ", hole(g, vs=[(a, "I", False), (b, "I", False), ("t", "L", False)]),
               f" | (([{a}] | [_; {a}]), _) -> ", hole(g, vs=I(a)), f" | ({a} :: _, Some {b}) -> ", hole(g, vs=I(a, b)), " | ([], None) -> 0 | ([] | _ :: _), _ -> 1 in ",
               f"out {g.seed} (show_l [f ", hole(g, "L"), " None; f ", hole(g, "L"), " (Some 0); f ", hole(g, "L"), " (Some ", hole(g), ")]))")


def x_object(g):
    a = g.new("a")
    return raw("(let o = object (self) val mutable x = ", hole(g), f" method get = x method add {a} = x <- x + {a}; self#hook {a} method hook {a} = if {a} > 0 then self#add ({a} / 2 - 1) else ", body(g, I(a)),
               f" end in o#add ({g.r.choice([5, 9, 1])}); out {g.seed} (show_i o#get); (try o#add ", hole(g, d=1), f" with Stack_overflow -> ()); out {g.seed} (show_i o#get))")


def x_functor(g):
    a = g.new("a")
    return raw(f"(let module F (X : sig val n : int val f : int -> int end) = struct let n = ref X.n let f {a} = incr n; X.f ({a} + !n) end in let module A = F (struct let n = ", hole(g), f" let f {a} = ", hole(g, vs=I(a)),
               f" end) in let module B = F (struct let n = 3 let f = A.f end) in out {g.seed} (show_l [B.f 1; A.f 2; !B.n; !A.n]))")


def x_sort(g):
    a, b = g.new("a"), g.new("b")
    return raw("(let n = ref 0 in let l = List.sort (fun ", a, " ", b, f" -> incr n; if !n > 6 && ", hole(g, "B", vs=I(a, b)), f" then raise (E1 !n); compare {b} {a}) (", hole(g, "L"), " @ [4; -1; 9; 4611686018427387903]) in ",
               f"out {g.seed} (show_l l); let t = Array.of_list l in Array.sort compare t; out {g.seed} (show_a t); out {g.seed} (show_l (List.concat_map (fun {a} -> [{a}; ", hole(g, vs=I(a)), "]) l)))")


EXTRAS = [x_while, x_polyvar, x_effect, x_effect_gen, x_effect_finally, x_record, x_farray, x_curry, x_lazy, x_ints, x_string, x_match, x_object, x_functor, x_sort]
