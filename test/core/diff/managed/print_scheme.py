"""gen.py's printer for Scheme (R6RS, as si takes it: operands left to right, SCHEME-SURVEY.md)."""
from funbase import Fun, body, hole, raw
from tree import walk

PRELUDE = r''';; made by test/core/diff/managed/gen.py: %s
(import (rnrs) (rnrs mutable-pairs) (rnrs r5rs))
(define-record-type e1 (fields v))
(define-record-type e2 (fields v))
(define-record-type va (fields x))
(define-record-type vb (fields x s))
(define-record-type vn (fields l r))
(define fuel 0)
(define lines 0)
(define (tick) (set! fuel (- fuel 1)) (when (< fuel 0) (raise 'fuel)))
(define (show x)
  (cond [(and (flonum? x) (not (= x x))) (display "nan")]
        [(va? x) (display "(A ") (show (va-x x)) (display ")")]
        [(vb? x) (display "(B ") (show (vb-x x)) (display " ") (write (vb-s x)) (display ")")]
        [(vn? x) (display "(N ") (show (vn-l x)) (display " ") (show (vn-r x)) (display ")")]
        [else (write x)]))
(define (out id x)
  (set! lines (+ lines 1))
  (when (< lines 120) (display id) (display " ") (show x) (newline)))
(define (cut-i x) (if (< -1000000000000000000000000000000 x 1000000000000000000000000000000) x (remainder x 2305843009213693951)))
(define (take l n) (if (or (null? l) (= n 0)) '() (cons (car l) (take (cdr l) (- n 1)))))
(define (cut-l l) (if (> (length l) 9) (take l 9) l))
(define (cut-s s) (if (> (string-length s) 24) (substring s 0 24) s))
(define (cut-v v) (let go ([v v] [n 4]) (cond [(vn? v) (if (= n 0) (make-va 0) (make-vn (go (vn-l v) (- n 1)) (go (vn-r v) (- n 1))))] [(vb? v) (make-vb (vb-x v) (cut-s (vb-s v)))] [else v])))
(define (ftoi x) (if (and (= x x) (< -1e25 x 1e25)) (exact (truncate x)) 0))
(define (lmap f l) (if (null? l) '() (let ([x (f (car l))]) (cons x (lmap f (cdr l))))))
(define (caught x)
  (cond [(e1? x) (list 'e1 (e1-v x))] [(e2? x) (list 'e2 (e2-v x))] [(symbol? x) x] [(condition? x) (if (violation? x) 'violation 'condition)] [else (list 'other x)]))
(define (program id f)
  (set! fuel 3000) (set! lines 0)
  (guard (x [#t (display id) (display " ended ") (write (caught x)) (newline)]) (f) (display id) (display " end") (newline)))
'''


def file(texts, seeds):
    return PRELUDE % f"seeds {seeds[0]} to {seeds[-1]}" + "\n".join(texts)


def calls(e):
    return any(x and x[0] in ("call", "callc", "raw") for x in walk(e))


OPS = {"add": "+", "sub": "-", "mul": "*", "quo": "quotient", "rem": "remainder", "and": "bitwise-and", "or": "bitwise-ior", "xor": "bitwise-xor",
       "neg": "-", "min": "min", "max": "max", "callc": "", "itof": "exact->inexact", "ftoi": "ftoi", "lt": "<", "le": "<=", "gt": ">", "eq": "=",
       "seq": "string=?", "not": "not", "and2": "and", "or2": "or", "sapp": "string-append", "itos": "number->string", "cons": "cons",
       "lapp": "append", "rev": "reverse", "va": "make-va", "vb": "make-vb", "vn": "make-vn", "aget": "vector-ref", "mkarr": "make-vector",
       "fsqrt": "flsqrt", "ifx": "if"}
FL = {"fadd": ("fl+", "+"), "fsub": ("fl-", "-"), "fmul": ("fl*", "*"), "fdiv": ("fl/", "/"), "fneg": ("fl-", "-"), "fabs": ("flabs", "abs"),
      "fless": ("fl<?", "<"), "fle": ("fl<=?", "<="), "feq": ("fl=?", "=")}


class Printer(Fun):
    UNIT = "(if #f #f)"
    TICK = "(tick)"

    def text(self):
        p = self.prog
        if self.nested:
            defs = "\n".join("  " + self.top_def(s) for s in p["tops"])
            return f"(define (p{self.seed})\n{defs}\n  {self.block(p['main'])})\n(program {self.seed} p{self.seed})\n"
        defs = "\n".join(self.top_def(s) for s in p["tops"])
        return f"{defs}\n(define (p{self.seed}) {self.block(p['main'])})\n(program {self.seed} p{self.seed})\n"

    def top_def(self, s):
        if s[0] == "let":
            return f"(define {self.nm(s[1])} {self.expr(s[3])})"
        if s[0] == "fns":
            return "\n".join(self.top_def(f) for f in s[1])
        _, name, ps, ret, body = s
        return f"(define ({' '.join([self.nm(name)] + [q for q, _ in ps])}) {self.function(ps, ret, body)})"

    def SEQ(self, a, b):
        return a if b == self.UNIT else f"(begin {a}\n    {b[7:-1] if b.startswith('(begin ') else b})"

    def LET(self, v, t, e, b):
        return f"(let ([{v} {e}]) {b})"

    def LETFN(self, v, x, f, b):
        return f"(let ([{v} (lambda ({x}) {f})]) {b})" if self.p(0.5) else f"(letrec ([{v} (lambda ({x}) {f})]) {b})"

    def IF(self, c, a, b):
        return f"(when {c} {a})" if b == self.UNIT and self.p(0.5) else f"(if {c} {a} {b})"

    def RAISE(self, k, e):
        return f"(raise (make-{k.lower()} {e}))"

    def ESCAPE(self, n, e):
        return f"({n} {e or 0})"

    def CATCH(self, n, t, b):
        return f"(call/cc (lambda ({n}) {b}))"

    def NEXT(self, i):
        return f"(loop{i} (+ {i} 1))"

    def FOR(self, i, n, b):
        return f"(let loop{i} ([{i} 0]) (if (< {i} {n}) (begin (tick) {b}) 0))"

    def TRY(self, b, kind, x, h):
        c = self.r.randrange(3)
        test, bind = {"E1": ("(e1? {0})", f"(let ([{x} (e1-v {{0}})]) {h})"), "E2": ("(e2? {0})", f"(let ([{x} (e2-v {{0}})]) {h})"),
                      "any": ("(not (symbol? {0}))", h)}[kind]
        c = "x" + x
        test, bind = test.replace("{0}", c), bind.replace("{0}", c)
        if self.p(0.7):
            return f"(guard ({c} [{test} {bind}]) {b} 0)"
        return (f"((call/cc (lambda (k{x}) (with-exception-handler (lambda ({c}) (if {test} (k{x} (lambda () {bind})) (raise {c}))) "
                f"(lambda () {b} (lambda () 0))))))")

    def FINALLY(self, b, f):
        return f"(dynamic-wind (lambda () 0) (lambda () {b}) (lambda () {f}))"

    def GUARD(self, b):
        x = f"g{self.r.randrange(10**6)}"
        return f"(guard ({x} [#t (out '({self.seed} caught) (caught {x}))]) {b})"

    def SET(self, v, e):
        return f"(set! {self.nm(v)} {e})"

    def ASET(self, a, i, e):
        return f"(vector-set! {a} {i} {e})"

    def PRINT(self, t, e):
        return f"(out {self.seed} {e})"

    def VAR(self, v):
        return self.nm(v)

    def OP(self, k, a):
        if k in FL:
            op = FL[k][self.r.randrange(2)]
        elif k in ("ne", "fne"):
            return f"(not (= {' '.join(a)}))"
        elif k == "itof":
            op = self.r.choice(["exact->inexact", "inexact"])
        else:
            op = OPS[k]
        return f"({op} {' '.join(map(str, a))})" if op else f"({' '.join(a)})"

    def e_int(self, e):
        return str(e[2])

    def e_flt(self, e):
        return {"nan": "+nan.0", "inf": "+inf.0", "-inf": "-inf.0"}.get(e[2], e[2])

    def e_bool(self, e):
        return "#t" if e[2] else "#f"

    def e_str(self, e):
        return '"' + e[2].replace("\\", "\\\\").replace('"', '\\"').replace("\t", "\\t").replace("\n", "\\n") + '"'

    def e_list(self, e):
        return "(list" + "".join(" " + self.expr(x) for x in e[2]) + ")"

    def e_arr(self, e):
        return "(vector" + "".join(" " + self.expr(x) for x in e[2]) + ")"

    def e_shl(self, e):
        return f"(bitwise-arithmetic-shift-left {self.expr(e[2])} {e[3]})"

    def e_shr(self, e):
        return f"(bitwise-arithmetic-shift-right {self.expr(e[2])} {e[3]})"

    def e_len(self, e):
        return f"({ {'S': 'string-length', 'L': 'length', 'A': 'vector-length'}[e[2][1]]} {self.expr(e[2])})"

    def e_ix(self, e):
        return f"(modulo {self.expr(e[2])} (vector-length {self.expr(e[3])}))"

    def e_cut(self, e):
        return f"(cut-{e[1].lower()} {self.expr(e[2])})"

    def e_lam(self, e):
        return f"(lambda ({e[2]}) {self.expr(e[3])})"

    def e_fold(self, e):
        _, _, x, a, b, i, l = e
        i, l = self.expr(i), self.expr(l)
        if self.p(0.5):
            return f"(fold-left (lambda ({a} {x}) {self.expr(b)}) {i} {l})"
        return f"(let go ([{a} {i}] [l {l}]) (if (null? l) {a} (go (let ([{x} (car l)]) {self.expr(b)}) (cdr l))))"

    def e_map(self, e):
        return f"({'lmap' if calls(e[3]) or self.p(0.3) else 'map'} (lambda ({e[2]}) {self.expr(e[3])}) {self.expr(e[4])})"

    def e_filter(self, e):
        return f"(filter (lambda ({e[2]}) {self.expr(e[3])}) {self.expr(e[4])})"

    def e_call(self, e):
        return "(" + " ".join([self.nm(e[2])] + [self.expr(x) for x in e[3]]) + ")"

    def e_match(self, e):
        _, _, v, a, x, b, c, y, l, r, z = e
        m = f"w{a}"
        return (f"(let ([{m} {self.expr(v)}]) (cond [(va? {m}) (let ([{a} (va-x {m})]) {self.expr(x)})] "
                f"[(vb? {m}) (let ([{b} (vb-x {m})] [{c} (vb-s {m})]) {self.expr(y)})] [else (let ([{l} (vn-l {m})] [{r} (vn-r {m})]) {self.expr(z)})]))")

    def e_lcase(self, e):
        _, _, l, n, h, t, c = e
        l = self.expr(l)
        return f"(if (null? {l}) {self.expr(n)} (let ([{h} (car {l})] [{t} (cdr {l})]) {self.expr(c)}))"


# -- what only Scheme has
I = lambda *ns: [(n, "I", False) for n in ns]  # noqa: E731


def x_reenter(g):
    """a continuation entered again, twice, into the middle of a sum"""
    k, n, v = g.new("k"), g.new("n"), g.new("v")
    return raw(f"(let ([{k} #f] [{n} 0]) (let ([{v} (+ ", hole(g), f" (call/cc (lambda (c) (set! {k} c) ", hole(g), ") ) ", hole(g), f")]) (set! {n} (+ {n} 1)) ",
               body(g, I(n, v)), f" (out {g.seed} {v}) (when (< {n} 3) ({k} (* {n} 10)))))")


def x_reenter_wind(g):
    k, n, v = g.new("k"), g.new("n"), g.new("v")
    return raw(f"(let ([{k} #f] [{n} 0]) (dynamic-wind (lambda () (out {g.seed} (list 'in {n}))) (lambda () (let ([{v} (call/cc (lambda (c) (set! {k} c) ",
               hole(g), f"))]) (set! {n} (+ {n} 1)) ", body(g, I(n, v)), f" (out {g.seed} (+ {v} {n})))) (lambda () (out {g.seed} (list 'out {n})))) (when (< {n} 3) ({k} {n})))")


def x_loop_reenter(g):
    """a loop's turns entered again: the values it kept are each turn's own"""
    k, i, a, n = g.new("k"), g.new("i"), g.new("a"), g.new("n")
    return raw(f"(let ([{k} #f] [{n} 0]) (let ([r (let go ([{i} 0] [{a} '()]) (if (= {i} 4) (reverse {a}) (let ([x (call/cc (lambda (c) (when (= {i} {g.r.randrange(4)}) (set! {k} c)) ",
               hole(g, vs=I(i)), f"))]) (go (+ {i} 1) (cons (+ x {i}) {a})))))]) (out {g.seed} r) (set! {n} (+ {n} 1)) (when (< {n} 3) ({k} {n}))))")


def x_generator(g):
    """a generator on call/cc, each side's continuation taken at each step"""
    r, k, x, s = (g.new(c) for c in "rkxs")
    return raw(f"(letrec ([{r} #f] [{k} #f] [next (lambda () (call/cc (lambda (c) (set! {r} c) (if {k} ({k} 0) (begin (for-each (lambda ({x}) ",
               body(g, I(x)), f" (yield ", hole(g, vs=I(x)), f")) (lcopy ", hole(g, "L"), f")) ({r} 'done))))))] [lcopy (lambda (l) l)] "
               f"[yield (lambda (v) (call/cc (lambda (c) (set! {k} c) ({r} v))))] "
               f"[for-each (lambda (f l) (if (pair? l) (begin (f (car l)) (for-each f (cdr l)))))]) "
               f"(let go ([{s} 0]) (let ([v (next)]) (out {g.seed} v) (if (and (< {s} 5) (not (eq? v 'done))) (go (+ {s} 1))))))")


def x_values(g):
    a, b, c = g.new("a"), g.new("b"), g.new("c")
    if g.p(0.5):
        return raw(f"(call-with-values (lambda () (if ", hole(g, "B"), " (values ", hole(g), " ", hole(g), " ", hole(g), ") (values ", hole(g), " 1 ", hole(g),
                   f"))) (lambda ({a} {b} {c}) (out {g.seed} (list ", hole(g, vs=I(a, b, c)), f" {a} {b} {c}))))")
    return raw(f"(let*-values ([({a} {b}) (values ", hole(g), " ", hole(g), f")] [({c} . r) (apply values (list ", hole(g, vs=I(a, b)), " ", hole(g), f" {b}))]) (out {g.seed} (list {a} {b} {c} r)) ",
               body(g, I(a, b, c)), ")")


def x_wind_escape(g):
    k, v = g.new("k"), g.new("v")
    return raw(f"(let ([{v} (call/cc (lambda ({k}) (dynamic-wind (lambda () (out {g.seed} 'a)) (lambda () (dynamic-wind (lambda () (out {g.seed} 'b)) (lambda () ", body(g),
               f" (if ", hole(g, "B"), f" ({k} ", hole(g), ")) ", hole(g), f") (lambda () ", body(g), f" (out {g.seed} 'c)))) (lambda () (out {g.seed} 'd)))))]) (out {g.seed} {v}))")


def x_continuable(g):
    c, d = g.new("c"), g.new("d")
    return raw(f"(out {g.seed} (with-exception-handler (lambda ({c}) (if (e1? {c}) (let ([{d} (e1-v {c})]) ", hole(g, vs=I(d)), f") (raise {c}))) (lambda () (+ ", hole(g),
               " (raise-continuable (make-e1 ", hole(g), ")) ", hole(g), "))))")


def x_named_let(g):
    i, a, fs = g.new("i"), g.new("a"), g.new("fs")
    return raw(f"(let ([{fs} (let go ([{i} 0] [{a} ", hole(g), f"] [fs '()]) (cond [(= {i} 4) fs] [", hole(g, "B", vs=I(i, a)), f" (go (+ {i} 1) ", hole(g, vs=I(i, a)),
               f" (cons (lambda () (set! {a} (+ {a} 1)) (+ {a} {i})) fs))] [else (go (+ {i} 1) {a} (cons (lambda () (- {a} {i})) fs))]))]) (out {g.seed} (lmap (lambda (f) (f) (f)) {fs})))")


def x_do(g):
    i, a = g.new("i"), g.new("a")
    return raw(f"(let ([v (make-vector 5 0)]) (do ([{i} 0 (+ {i} 1)] [{a} ", hole(g), " (cut-i ", hole(g, vs=I(i, a)), f")]) ((= {i} 5) (out {g.seed} {a}) (out {g.seed} v)) (vector-set! v {i} {a}) ", body(g, I(i, a)), "))")


def x_foreach_escape(g):
    k, x = g.new("k"), g.new("x")
    f = g.r.choice([("for-each", "L"), ("vector-for-each", "A"), ("lmap", "L")])
    return raw(f"(out {g.seed} (call/cc (lambda ({k}) ({f[0]} (lambda ({x}) (if ", hole(g, "B", vs=I(x)), f" ({k} ", hole(g, vs=I(x)), ")) 0) ", hole(g, f[1]), ") ", hole(g), ")))")


def x_numbers(g):
    a, b = g.new("a"), g.new("b")
    o = f"(out {g.seed} "
    return raw(f"(let ([{a} ", hole(g), f"] [{b} ", hole(g), f"]) {o}(list (expt 2 (bitwise-and {a} 127)) (gcd {a} {b}) (lcm (remainder {a} 1000) (remainder {b} 1000)) (even? {a}) (exact->inexact {a}))) "
               f"{o}(number->string {a} 16)) {o}(string->number (number->string {b}))) {o}(call-with-values (lambda () (exact-integer-sqrt (abs {a}))) list)) "
               f"{o}(let ([q (/ {a} {b})]) (list q (floor q) (round q) (* q {b}) (exact->inexact q)))) {o}(list (div {a} {b}) (mod {a} {b}) (modulo {a} {b}) (div0 {a} {b}) (mod0 {a} {b}))))")


def x_floats(g):
    a, b = g.new("a"), g.new("b")
    o = f"(out {g.seed} "
    return raw(f"(let ([{a} ", hole(g, "F"), f"] [{b} ", hole(g, "F"), f"]) {o}(eqv? {a} {b})) {o}(equal? (list {a}) (list (+ {a} 0.0)))) {o}(flmax {a} {b})) "
               f"{o}(string->number (number->string {a}))) {o}(floor {a})) {o}(round {b})) {o}(max {a} 1)) {o}(= {b} (ftoi {b}))) {o}(< {a} {b} 3)))")


def x_fixnum(g):
    op, op2 = g.r.choice(["fx+", "fx-", "fx*"]), g.r.choice(["fxand", "fxmin", "fxxor"])
    return raw(f"(let ([a ", hole(g, d=1), "] [b ", hole(g, d=1), f"]) (out {g.seed} (guard (x [#t 'no-fixnum]) ({op} a b))) (out {g.seed} (guard (x [#t 'no-fixnum]) (fx+ ({op2} a b) 1))) "
               f"(out {g.seed} (list (fixnum? a) (fixnum? (+ a b)) (eqv? a b))))")


def x_lazy(g):
    n = g.new("n")
    return raw(f"(let* ([{n} 0] [p (delay (begin (set! {n} (+ {n} 1)) ", hole(g, vs=I(n)), f"))]) (out {g.seed} {n}) (out {g.seed} (+ (force p) (force p))) (out {g.seed} {n}) (guard (x [#t (force p)]) ", body(g, I(n)), "))")


def x_rest(g):
    a, r = g.new("a"), g.new("r")
    return raw(f"(let ([f (case-lambda [({a}) ", hole(g, vs=I(a)), f"] [({a} . {r}) (cons ", hole(g, vs=I(a)), f" {r})])]) (out {g.seed} (f ", hole(g), f")) (out {g.seed} (apply f ", hole(g), " ", hole(g, "L"), ")))")


def x_mutual(g):
    n, m = g.new("n"), g.new("m")
    return raw(f"(letrec ([ev? (lambda ({n} acc) (or (and (<= {n} 0) (cons 'e acc)) (od? (- {n} 1) ", hole(g, vs=I(n)), f")))] [od? (lambda ({m} acc) (cond [(<= {m} 0) (list 'o acc)] [else (ev? (- {m} 2) (list ",
               hole(g, vs=I(m)), f" acc))]))]) (out {g.seed} (ev? {g.r.choice([3, 4, 11])} 0)))")


def x_case(g):
    a = g.new("a")
    return raw(f"(let ([{a} ", hole(g), f"]) (out {g.seed} (case {a} [(0 1 2) ", hole(g, vs=I(a)), "] [(-1 255 4611686018427387904 9223372036854775808) 'edge] [else ", hole(g, vs=I(a)),
               f"])) (out {g.seed} (cond [(memv {a} ", hole(g, "L"), f") => length] [(assv {a} (map (lambda (x) (cons x x)) ", hole(g, "L"), ")) => car] [else ", hole(g, vs=I(a)), "])))")


EXTRAS = [x_reenter, x_reenter_wind, x_loop_reenter, x_generator, x_values, x_wind_escape, x_continuable, x_named_let, x_do, x_foreach_escape, x_numbers,
          x_floats, x_fixnum, x_lazy, x_rest, x_mutual, x_case]
