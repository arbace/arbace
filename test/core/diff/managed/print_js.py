"""gen.py's printer for JavaScript (a sloppy script on test262's host: print)."""
from stmbase import Stm, body, hole, raw

PRELUDE = r'''// made by test/core/diff/managed/gen.py: %s
class E1 extends Error { constructor(v) { super(); this.v = v; } }
class E2 extends Error { constructor(v) { super(); this.v = v; } }
class Fuel {}
var fuel = 0; const count = {};
function tick() { fuel--; if (fuel < 0) throw new Fuel(); }
function show(x) {
  if (typeof x === "string") return JSON.stringify(x);
  if (Object.is(x, -0)) return "-0";
  if (Array.isArray(x)) { let s = "["; for (let i = 0; i < x.length; i++) s += (i ? "," : "") + (i in x ? show(x[i]) : "hole"); return s + "]"; }
  if (x !== null && typeof x === "object") return x.k === 0 ? "(A " + show(x.x) + ")" : x.k === 1 ? "(B " + show(x.x) + " " + show(x.s) + ")" : x.k === 2 ? "(N " + show(x.l) + " " + show(x.r) + ")" : JSON.stringify(x);
  return typeof x === "bigint" ? x + "n" : typeof x === "function" ? "function" : String(x);
}
function out(id, x) { count[id] = (count[id] || 0) + 1; if (count[id] < 120) print(id + " " + show(x)); }
const cutl = (l) => l.length > 9 ? l.slice(0, 9) : l, cuts = (s) => s.slice(0, 24);
const cutv = (v, n = 4) => v.k === 2 ? (n ? { k: 2, l: cutv(v.l, n - 1), r: cutv(v.r, n - 1) } : { k: 0, x: 0 }) : v.k === 1 ? { k: 1, x: v.x, s: cuts(v.s) } : v;
const imod = (a, n) => ((a %% n) + n) %% n;
function fold(f, i, l) { for (const x of l) i = f(i, x); return i; }
const caught = (e) => e instanceof Fuel ? "Fuel" : e instanceof E1 ? "E1 " + show(e.v) : e instanceof E2 ? "E2 " + show(e.v) : e instanceof Error ? e.name : "other " + show(e);
function program(id, f) { fuel = 3000; try { f(); print(id + " end"); } catch (e) { print(id + " ended " + caught(e)); } }
'''
BIN = {"add": "+", "sub": "-", "mul": "*", "rem": "%", "and": "&", "or": "|", "xor": "^", "lt": "<", "le": "<=", "gt": ">", "eq": "===",
       "ne": "!==", "fless": "<", "fle": "<=", "feq": "===", "fne": "!==", "seq": "===", "and2": "&&", "or2": "||", "sapp": "+",
       "fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/"}
UN = {"neg": "(-{})", "fneg": "(-{})", "not": "(!{})", "itof": "{}", "rev": "[...{}].reverse()", "fabs": "Math.abs({})", "fsqrt": "Math.sqrt({})", "va": "{{ k: 0, x: {} }}"}


def file(texts, seeds):
    return PRELUDE % f"seeds {seeds[0]} to {seeds[-1]}" + "\n".join(texts)


class Printer(Stm):
    PASS = ";"

    def text(self):
        p, s = self.prog, self.seed
        tops = self.block(p["tops"])
        b = self.block(p["main"])
        if self.nested:
            return "\n".join([f"function p{s}() {{"] + self.ind(tops + b) + ["}", f"program({s}, p{s});", ""])
        return "\n".join(tops + [f"function p{s}() {{"] + self.ind(b) + ["}", f"program({s}, p{s});", ""])

    def sub(self, head, b, tail="}"):
        return [head + " {"] + self.ind(self.block(b)) + [tail]

    def stmt(self, s):
        k = s[0]
        e = self.expr
        if k == "let":
            kw = "let" if s[1] in self.mut else self.r.choice(["const", "const", "let", "var"])
            return [f"{kw} {self.nm(s[1])} = {e(s[3])};"]
        if k in ("fn", "letfn"):
            name, ps, b = (self.nm(s[1]), [q for q, _ in s[2]], s[4]) if k == "fn" else (s[1], [s[2]], s[3])
            strict = ['  "use strict";'] if self.p(0.2) else []
            if k == "letfn" and self.p(0.6):
                t = self.sub(f"const {name} = ({', '.join(ps)}) =>", b, "};")
            elif self.p(0.8):
                t = self.sub(f"function {name}({', '.join(ps)})", b)
            else:
                t = self.sub(f"const {name} = function ({', '.join(ps)})", b, "};")
            return t[:1] + strict + t[1:]
        if k == "fns":
            return sum((self.stmt(f) for f in s[1]), [])
        if k == "return":
            return [f"return {e(s[1])};"]
        if k == "raise":
            return [f"throw new {s[1]}({e(s[2])});"]
        if k in ("break", "continue"):
            return [k + ";"]
        if k == "if":
            t = self.sub(f"if ({e(s[1])})", s[2])
            return t[:-1] + self.sub("} else", s[3]) if s[3] else t
        if k == "for":
            i, n, b = s[1:]
            c = self.r.randrange(4)
            h = [f"for (let {i} = 0; {i} < {n}; {i}++)", f"for (var {i} = 0; {i} < {n}; {i}++)", f"for (const {i} of [{', '.join(map(str, range(n)))}])",
                 f"for (let {i} = 0; {i} < {n}; {i}++)"][c]
            return [h + " {", "  tick();"] + self.sub("", b)[1:]
        if k == "try":
            x = "x" + s[3]
            t = {"E1": f"if (!({x} instanceof E1)) throw {x};", "E2": f"if (!({x} instanceof E2)) throw {x};", "any": f"if ({x} instanceof Fuel) throw {x};"}[s[2]]
            bind = [] if s[2] == "any" else [f"  const {s[3]} = {x}.v;"]
            h = self.sub("", s[4])[1:]
            return self.sub("try", s[1], f"}} catch ({x}) {{") + ["  " + t] + bind + h
        if k == "finally":
            return self.sub("try", s[1])[:-1] + self.sub("} finally", s[2])
        if k == "guard":
            return self.sub("try", s[1], f"}} catch (x) {{ out({self.seed}, \"caught \" + caught(x)); }}")
        if k == "set":
            v, x = self.nm(s[1]), s[3]
            if x[0] in ("add", "sub", "mul", "and", "or", "xor", "sapp", "fadd", "fmul") and x[2] == ("var", s[2], s[1]):
                return [f"{v} {BIN[x[0]]}= {e(x[3])};"]
            return [f"{v} = {e(x)};"]
        if k == "aset":
            return [f"{e(s[1])}[{e(s[2])}] = {e(s[3])};"]
        if k == "print":
            return [f"out({self.seed}, {e(s[1])});"]
        if k == "tick":
            return ["tick();"]
        return self.raw(s[1]).split("\n")

    def OP(self, k, a):
        if k in BIN:
            return f"({a[0]} {BIN[k]} {a[1]})"
        if k in UN:
            return UN[k].format(a[0])
        if k == "quo":
            return f"Math.trunc({a[0]} / {a[1]})" if self.p(0.6) else f"(({a[0]} / {a[1]}) | 0)"
        if k == "callc":
            return f"({a[0]})({a[1]})"
        if k in ("min", "max"):
            return f"Math.{k}({a[0]}, {a[1]})"
        if k == "ifx":
            return f"({a[0]} ? {a[1]} : {a[2]})"
        if k == "aget":
            return f"{a[0]}[{a[1]}]"
        if k == "mkarr":
            return f"new Array({a[0]}).fill({a[1]})"
        if k == "cons":
            return f"[{a[0]}, ...{a[1]}]"
        if k == "lapp":
            return f"[...{a[0]}, ...{a[1]}]" if self.p(0.5) else f"{a[0]}.concat({a[1]})"
        if k == "ftoi":
            return self.r.choice(["Math.trunc({})", "({} | 0)", "({} >>> 0)", "Math.round({})", "(~~{})"]).format(a[0])
        if k == "itos":
            return self.r.choice(["String({})", '("" + {})', "`${{{}}}`"]).format(a[0])
        if k == "vb":
            return f"{{ k: 1, x: {a[0]}, s: {a[1]} }}"
        return f"{{ k: 2, l: {a[0]}, r: {a[1]} }}"

    def e_int(self, e):
        return f"({e[2]})" if e[2] < 0 else str(e[2])

    def e_flt(self, e):
        return {"nan": "NaN", "inf": "Infinity", "-inf": "(-Infinity)"}.get(e[2], f"({e[2]})" if e[2][0] == "-" else e[2])

    def e_bool(self, e):
        return "true" if e[2] else "false"

    def e_str(self, e):
        return '"' + e[2].replace("\\", "\\\\").replace('"', '\\"').replace("\t", "\\t").replace("\n", "\\n") + '"'

    def e_list(self, e):
        return "[" + ", ".join(self.expr(x) for x in e[2]) + "]"

    e_arr = e_list

    def e_shl(self, e):
        return f"({self.expr(e[2])} << {e[3]})"

    def e_shr(self, e):
        return f"({self.expr(e[2])} {self.r.choice(['>>', '>>>'])} {e[3]})"

    def e_len(self, e):
        return f"{self.expr(e[2])}.length"

    def e_ix(self, e):
        return f"imod({self.expr(e[2])}, {self.expr(e[3])}.length)"

    def e_cut(self, e):
        return f"cut{e[1].lower()}({self.expr(e[2])})"

    def e_lam(self, e):
        return f"(({e[2]}) => {self.expr(e[3])})"

    def body(self, e):
        t = self.expr(e)
        return f"({t})" if t.startswith("{") else t

    def e_fold(self, e):
        _, _, x, a, b, i, l = e
        i, l, b = self.expr(i), self.expr(l), self.expr(b)
        return f"{l}.reduce(({a}, {x}) => {b}, {i})" if self.p(0.5) else f"fold(({a}, {x}) => {b}, {i}, {l})"

    def e_map(self, e):
        return f"{self.expr(e[4])}.map(({e[2]}) => {self.expr(e[3])})"

    def e_filter(self, e):
        return f"{self.expr(e[4])}.filter(({e[2]}) => {self.expr(e[3])})"

    def e_call(self, e):
        return f"{self.nm(e[2])}({', '.join(self.expr(x) for x in e[3])})"

    def e_match(self, e):
        _, _, v, a, x, b, c, y, l, r, z = e
        w = "w" + a
        return (f"(({w}) => {w}.k === 0 ? (({a}) => {self.body(x)})({w}.x) : {w}.k === 1 ? (({{ x: {b}, s: {c} }}) => {self.body(y)})({w}) : "
                f"(({l}, {r}) => {self.body(z)})({w}.l, {w}.r))({self.expr(v)})")

    def e_lcase(self, e):
        _, _, l, n, h, t, c = e
        l = self.expr(l)
        return f"({l}.length === 0 ? {self.expr(n)} : (([{h}, ...{t}]) => {self.expr(c)})({l}))"


# -- what only JavaScript has
def x_loops(g):
    i, a = g.new("i"), g.new("a")
    k = g.r.choice(["let", "var"])
    return raw(f"const fs = [];\nfor ({k} {i} = 0; {i} < 4; {i}++) {{\n  {k} {a} = ", hole(g, vs=[i]), f";\n  if ({i} === {g.r.randint(0, 4)}) continue;\n  fs.push(() => {a} + {i}, () => ({i}++, {a}));\n  ", body(g, [i], loops=1), f"\n}}\nout({g.seed}, fs.map((f) => f()));\nout({g.seed}, fs.map((f) => f()));")


def x_accessors(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"class P {{\n  #x = ", hole(g), f"; static n = 0; y = this.x + 1;\n  constructor(q) {{ P.n++; this.z = q; }}\n  get x() {{ return this.#x; }}\n  set x({a}) {{ this.#x = ", hole(g, vs=[a]), f"; out({g.seed}, \"set\"); }}\n  m({a}) {{ return this.x + {a}; }}\n  static has(o) {{ return #x in o; }}\n}}\n"
               f"class Q extends P {{\n  constructor() {{ super(", hole(g), f"); }}\n  m({a}) {{ return super.m({a}) * 2; }}\n  get [\"c\" + 1]() {{ return new.target; }}\n}}\nconst {b} = new Q();\n{b}.x += 3; {b}.x++;\nout({g.seed}, [{b}.x, {b}.y, {b}.z, {b}.m(2), P.n, P.has({b}), P.has({{}}), {b}.c1]);\n"
               f"const o = {{ v: 1, get w() {{ return this.v++; }}, set w({a}) {{ this.v = {a} * 2; }} }};\no.w = o.w + o.w; o.w ||= 5; o.u ??= ", hole(g), f";\nout({g.seed}, [o.v, o.w, o.u, o?.q?.r]);")


def x_generator(g):
    x, y = g.new("x"), g.new("y")
    return raw(f"function* gen({x}) {{\n  try {{\n    for (let {y} = 0; {y} < 4; {y}++) {{\n      const got = yield ", hole(g, vs=[x, y]), f";\n      if (got !== undefined) out({g.seed}, got);\n      ", body(g, [x, y], loops=1), f"\n    }}\n  }} catch (e) {{\n    if (!(e instanceof E1)) throw e;\n    yield e.v;\n  }} finally {{\n    out({g.seed}, \"closing\");\n    ",
               g.r.choice(["", "yield 77;", "return 5;"]), f"\n  }}\n  return {x};\n}}\nfunction* deleg() {{ const r = yield* gen(", hole(g), f"); out({g.seed}, r); yield r; }}\nconst it = {g.r.choice(['gen(5)', 'deleg()'])};\nconst step = (r) => out({g.seed}, [r.value, r.done]);\n"
               f"step(it.next()); step(it.next(3)); step({g.r.choice(['it.throw(new E1(9))', 'it.return(8)', 'it.next()'])}); for (const v of it) {{ out({g.seed}, v); if (v > {g.r.randint(0, 9)}) break; }}\nstep(it.next());")


def x_finally(g):
    a, i = g.new("a"), g.new("i")
    return raw(f"const f = function ({a}) {{\n  outer: for (let {i} = 0; {i} < 3; {i}++) {{\n    try {{\n      try {{\n        if (", hole(g, "B", vs=[a, i]), f") return {a};\n        ", body(g, [a, i], ret="I", loops=1), f"\n      }} finally {{\n        out({g.seed}, \"inner\");\n        ",
               g.r.choice(["", f"if ({i} > 0) continue outer;", f"if ({a} > 3) return -1;", f"if ({i} > 1) break outer;"]), f"\n      }}\n    }} catch (e) {{\n      ", g.r.choice(["continue;", "throw new E2(\"x\");", "return e.v;"]), f"\n    }} finally {{\n      {a}++;\n      ", g.r.choice(["", "", "return 5;"]),
               "\n    }\n  }\n  return ", hole(g, vs=[a]), f";\n}};\nout({g.seed}, f(", hole(g), f"));\nout({g.seed}, f(3));")


def x_numbers(g):
    a, b = g.new("a"), g.new("b")
    o = f"out({g.seed}, "
    return raw(f"const {a} = ", hole(g), f", {b} = ", hole(g, "F"), f";\n{o}[{a} | 0, {a} >>> 0, ~~{b}, {a} << 3, Math.imul({a}, {a}), Math.fround({b}), Math.clz32({a}), {a} ** 2, {a} % 3, -{a} % 3]);\n"
               f"{o}[String({b}), {a}.toString(16), {b}.toString(2).slice(0, 40), {b}.toFixed(2), {b}.toPrecision(4), {b}.toExponential(3), parseInt({b}), parseFloat(\"1e3x\"), Number(\" 12 \"), Number(\"\"), +\"0x1f\", +\"z\"]);\n"
               f"{o}[{b} === {b}, Object.is({b}, -0), {b} < {a}, {a} == String({a}), [{b}].includes({b}), [{b}].indexOf({b}), Math.sign({b}), 1 / {b}, Math.max({a}, {b}), Math.hypot({b}, 3), Number.isInteger({b}), Number.isSafeInteger({a})]);")


def x_bigint(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"const {a} = BigInt(Math.trunc(", hole(g), f" % 1e15) || 0), {b} = BigInt(Math.trunc(", hole(g), f" % 1e15) || 0);\nout({g.seed}, [{a} * {a}, ({a} << 65n) - {b}, {a} ** 5n, -{a} >> 3n, {a} & {b}, {a} ^ -{b}, ~{a}, BigInt.asIntN(64, {a} * {a} * {a}), BigInt.asUintN(33, {b}), {a} < {b}, {a} == Number({a}), typeof {a}]);\nout({g.seed}, {a} / {b});\nout({g.seed}, {a} % ({b} || 7n));\nout({g.seed}, {a} + 1);")


def x_destructure(g):
    a, b, c = g.new("a"), g.new("b"), g.new("c")
    return raw(f"const it = {{ [Symbol.iterator]() {{ let n = 0; return {{ next: () => ({{ value: n++, done: n > {g.r.randint(1, 6)} }}), return() {{ out({g.seed}, \"return\"); return {{}}; }} }}; }} }};\nlet [{a} = 9, , {b} = ", hole(g), f"] = it;\nconst {{ p: {{ q: {c} = {a} }} = {{}}, ...rest }} = {{ p: undefined, u: {b}, v: 2 }};\n"
               f"out({g.seed}, [{a}, {b}, {c}, rest.u, rest.v, rest.p, \"p\" in rest]);\n[{a}, {b}] = [{b}, {a}];\nconst f = ({a}, {b} = {a} + 1, ...r) => [{a}, {b}, r.length, ...r];\nout({g.seed}, f(...", hole(g, "L"), f"));\nout({g.seed}, f(", hole(g), f", undefined, ", hole(g), f"));\nfor (const x of it) {{ if (x > {g.r.randint(0, 5)}) break; ", body(g, loops=1), " }")


def x_switch(g):
    a, i = g.new("a"), g.new("i")
    return raw(f"const f = ({a}) => {{\n  let r = 0;\n  switch ({a}) {{\n    case 0: r += 1;\n    case ", hole(g), f": r += ", hole(g, vs=[a]), f"; break;\n    default: r = -1;\n    case 5: r -= 7;\n  }}\n  return r;\n}};\nout({g.seed}, [f(0), f(5), f(", hole(g), f"), f(1), f(\"0\")]);\nlb: for (let {i} = 0; {i} < 3; {i}++) {{\n  for (const x in {{ a: 1, b: 2 }}) {{\n    if (",
               hole(g, "B", vs=[i]), f") continue lb;\n    if (", hole(g, "B", vs=[i]), f") break lb;\n    out({g.seed}, x + {i});\n  }}\n}}")


def x_objects(g):
    a = g.new("a")
    return raw(f"const o = {{ valueOf() {{ out({g.seed}, \"v\"); return ", hole(g), f"; }}, toString() {{ return \"o\"; }}, [1 + 1]: 3, b: ", hole(g), f" }};\nout({g.seed}, [o + 1, `${{o}}`, o * 2, o > 3, o == 5, [o] + \"\", o[2], delete o.b, \"b\" in o, Object.keys(o).join()]);\nconst {a} = Object.create({{ z: 1, get w() {{ return this.k + 1; }} }}, {{ k: {{ value: 4 }} }});\n{a}.k = 9; {a}.z++;\nout({g.seed}, [{a}.k, {a}.w, {a}.z, {a}.hasOwnProperty(\"z\"), JSON.stringify({a})]);\n"
               f"(function () {{ \"use strict\"; {a}.k = 1; }})();")


def x_closures(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"const mk = ({a} = ", hole(g), f") => {{ let n = {a}; return {{ inc: (k = 1) => (n += k), get: () => n, set: function ({b}) {{ arguments[0] = {b} + 1; n = {b}; return arguments.length; }} }}; }};\nconst p = mk(), q = mk(", hole(g), f");\np.inc(); p.inc(", hole(g), f"); q.inc(p.get());\nout({g.seed}, [p.set(4, 5), p.get(), q.get()]);\n"
               f"try {{ out({g.seed}, zz); let zz = 1; }} catch (e) {{ out({g.seed}, e.name); }}\nout({g.seed}, typeof undeclared + [1, 2, 3].map(parseInt) + hoisted(2));\nfunction hoisted({a}) {{ if ({a}) {{ return ", hole(g, vs=[a]), "; } }")


def x_async(g):
    a, i = g.new("a"), g.new("i")
    return raw(f"const f = async ({a}) => {{\n  try {{\n    for (let {i} = 0; {i} < 2; {i}++) {{ out({g.seed}, await {a} + {i}); }}\n    if (", hole(g, "B", vs=[a]), f") throw new E1({a});\n    return ", hole(g, vs=[a]), f";\n  }} finally {{ await 0; out({g.seed}, \"fin\"); }}\n}};\nf(", hole(g), f").then((v) => out({g.seed}, v), (e) => out({g.seed}, caught(e)));\n"
               f"f(1).catch((e) => 3).then((v) => out({g.seed}, [v]));\n(async () => {{ async function* ag() {{ yield 1; try {{ yield ", hole(g), f"; }} finally {{ out({g.seed}, \"agf\"); }} }} for await (const x of ag()) {{ out({g.seed}, x); if (x !== 1) break; }} }})();\nout({g.seed}, \"sync\");")


def x_arrays(g):
    a = g.new("a")
    return raw(f"const {a} = [...", hole(g, "L"), f", 3, 1, 2];\n{a}[{a}.length + 1] = ", hole(g), f";\nout({g.seed}, {a});\nout({g.seed}, {a}.slice(-3, -1));\nout({g.seed}, {a}.splice(1, 2, 8, 9, 10));\n{a}.length = 4;\nout({g.seed}, [...{a}].sort((x, y) => y - x));\nout({g.seed}, [{a}.indexOf(9), {a}.at(-1), {a}.join(\"-\"), {a}.some((x) => x > 5), {a}.findLast((x) => x < 100), {a}.flatMap((x) => [x, x]).length]);\n"
               f"const t = new Int32Array([", hole(g), ", ", hole(g), f", 3]), u = new Uint8ClampedArray([", hole(g), ", ", hole(g, "F"), f"]), h = new Float32Array([", hole(g, "F"), f"]);\nt[0] += t[1]; t[5] = 1;\nout({g.seed}, [t[0], t[1], t[5], u[0], u[1], h[0], t.length]);")


EXTRAS = [x_loops, x_accessors, x_generator, x_finally, x_numbers, x_bigint, x_destructure, x_switch, x_objects, x_closures, x_async, x_arrays]
