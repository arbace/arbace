#!/usr/bin/env python3
"""probe.py UNIT.i UNIT.o DIR ID: a unit's own types probed (doc/core/SPEC.md, `core-kernel c2r-abi-probe`; tools/abiprobe/README.md).

UNIT.i is the unit preprocessed, UNIT.o gcc's object of it with -gbtf. Written: DIR/ID.c, the unit's text without the bodies of its functions,
its objects and its asm, and behind it functions over each structure, union and enumeration gcc's BTF names (what each asks: `emit`);
DIR/ID.main.c, the harness that runs gcc's object of ID.c against the Rust one; DIR/ID.types.tsv, a row a type: its number, name, size, whether a function
of the unit passes it by value, its digest, and `ok` or why it is left out. An output
under /dev is refused by its name (out_ok). ABI_PROBE_MACHINE=aarch64: gcc is that machine's, and more is asked at a call (`more_calls`, `fixed_calls`);
ABI_PROBE_OBJCOPY: an objcopy that reads its objects. Arbace's own, EPL-1.0."""
import hashlib, os, re, struct, subprocess, sys

INT, PTR, ARRAY, STRUCT, UNION, ENUM, FWD, TYPEDEF, VOLATILE, CONST, RESTRICT, FUNC, PROTO, VAR, SEC, FLOAT, DTAG, TTAG, ENUM64 = range(1, 20)
QUALS = (VOLATILE, CONST, RESTRICT, TTAG)
A64 = os.environ.get("ABI_PROBE_MACHINE", "x86-64") == "aarch64"


class Btf:
    """The .BTF section of an object: [kind, name, size or type, kind_flag, what follows] a type, from 1; 0 is void."""

    def __init__(self, path):
        # (into a file of its own: binutils unlinks an output that stands and has bytes, /dev/stdout's link too)
        out = path + ".btf"
        subprocess.run([os.environ.get("ABI_PROBE_OBJCOPY", "objcopy"), "-O", "binary", "--only-section=.BTF", "--set-section-flags", ".BTF=alloc", path, out], check=True, capture_output=True)
        with open(out, "rb") as h: raw = h.read()
        os.remove(out)
        magic, _, _, hlen, toff, tlen, soff, slen = struct.unpack_from("<HBBIIIII", raw)
        assert magic == 0xEB9F, "no BTF"
        s = raw[hlen + soff:hlen + soff + slen]
        name = lambda o: s[o:s.index(b"\0", o)].decode()
        self.t = [(0, "void", 0, 0, None)]
        p, end = hlen + toff, hlen + toff + tlen
        while p < end:
            n, info, sz = struct.unpack_from("<III", raw, p)
            p += 12
            kind, v, kf = info >> 24 & 31, info & 0xFFFF, info >> 31
            u = lambda f, k, w: [struct.unpack_from(f, raw, p + i * w) for i in range(k)]
            if kind == INT: x = u("<I", 1, 4)[0][0]; p += 4
            elif kind == ARRAY: x = u("<III", 1, 12)[0]; p += 12
            elif kind in (STRUCT, UNION):
                x = [(name(a), t, o & 0xFFFFFF if kf else o, o >> 24 if kf else 0) for a, t, o in u("<III", v, 12)]; p += 12 * v
            elif kind == ENUM: x = [name(a) for a, _ in u("<Ii", v, 8)]; p += 8 * v
            elif kind == ENUM64: x = [name(a) for a, _, _ in u("<III", v, 12)]; p += 12 * v
            elif kind == PROTO: x = [t for _, t in u("<II", v, 8)]; p += 8 * v
            elif kind in (VAR, DTAG): x = None; p += 4
            elif kind == SEC: x = None; p += 12 * v
            else: x = None
            self.t.append((kind, name(n), sz, kf, x))

    def bare(self, i, quals=None):
        """The type I without qualifiers and typedefs; QUALS collects the qualifiers met."""
        while self.t[i][0] in QUALS or self.t[i][0] == TYPEDEF:
            if quals is not None: quals.add(self.t[i][0])
            i = self.t[i][2]
        return i

    def size(self, i):
        i = self.bare(i)
        k, _, s, _, x = self.t[i]
        return 8 if k == PTR else x[2] * self.size(x[0]) if k == ARRAY else 0 if k in (0, PROTO, FWD, FUNC) else s

    def held(self, i, at, bits):
        """Marks in BITS (a bytearray, a mask a byte) what the type I at the bit AT holds: its members, no padding."""
        i = self.bare(i)
        k, _, s, _, x = self.t[i]
        if k == ARRAY:
            z = self.size(x[0])
            for j in range(x[2]): self.held(x[0], at + 8 * z * j, bits)
        elif k in (STRUCT, UNION):
            for _, t, o, w in x:
                if w:
                    for b in range(at + o, at + o + w): bits[b >> 3] |= 1 << (b & 7)
                else: self.held(t, at + o, bits)
        else:
            for b in range(self.size(i)): bits[(at >> 3) + b] = 255


    def told(self, i):
        """The type I's shape in words, for its digest: kinds, sizes, offsets, widths and qualifiers of all it holds, no names; a pointer is a pointer."""
        k, n, s, _, x = self.t[i]
        if k in QUALS or k == TYPEDEF: return ("" if k in (TTAG, TYPEDEF) else "%d(" % k) + self.told(s)
        if k == ARRAY: return "[%d]%s" % (x[2], self.told(x[0]))
        if k in (STRUCT, UNION): return "%d %d{%s}" % (k, s, ";".join("%d:%d%s %s" % (o, w, "" if a else "-", self.told(t)) for a, t, o, w in x))
        if k == PTR: return "*"
        return "%d %s %s" % (k, s, x)


# ---- the text ----

TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|^[ \t]*#[^\n]*|[A-Za-z_$][\w$]*|[{}()\[\];=]|\n|[^\sA-Za-z_$"\'{}()\[\];=]+', re.M)


def types_of(text, functions=None):
    """TEXT without what an object shows: a function's definition is its declaration, a file-scope object with an
    initializer or without `extern` is left out but for the type it defines, and file-scope asm goes. FUNCTIONS, a set of
    names: only theirs of the functions' declarations, and an object of such a name declared: none is asked, no type's shape hangs on one, and they are most of a kernel unit's text."""
    out, i, n = [], 0, len(text)
    toks = [(m.group(), m.start(), m.end()) for m in TOKEN.finditer(text)]
    toks = [t for t in toks if t[0] != "\n"]
    k, N = 0, len(toks)
    while k < N:
        if toks[k][0].lstrip().startswith("#"):
            out.append("\n" + text[toks[k][1]:toks[k][2]].strip() + "\n"); k += 1; continue
        a, words, depth, eq, brace, parens = k, set(), 0, None, None, False
        while k < N:
            t = toks[k][0]
            if depth == 0:
                if t == "=" and eq is None: eq = k
                elif t == ";": k += 1; break
                elif t == "{" and brace is None and eq is None: brace = k
            if t in "({[" and len(t) == 1: depth += 1
            elif t in ")}]" and len(t) == 1:
                depth -= 1
                if depth == 0 and t == "}" and brace is not None and eq is None:
                    # a function's body ends the item; a structure's members do not
                    if fn_body(toks, a, brace): k += 1; break
            elif depth == 0: words.add(t)
            k += 1
        s = lambda x, y: text[toks[x][1]:toks[y][2]]
        body = brace is not None and fn_body(toks, a, brace)
        if words & {"asm", "__asm__", "__asm"} and toks[a][0] in ("asm", "__asm__", "__asm"): continue
        # (it may ask the size of an object that is cut away, and defines no type)
        if toks[a][0] in ("_Static_assert", "static_assert"): continue
        # (another name of what is cut away: no type of its own)
        if brace is None and any(t[0] in ("alias", "__alias__", "ifunc", "__ifunc__") for t in toks[a:k]): continue
        if functions is not None and not any(t[0] in functions for t in toks[a:k]) and (body or brace is None and eq is None and "typedef" not in words and declares_function(toks, a, k)): continue
        if body:
            out.append(s(a, brace - 1) + ";")
        elif words & {"typedef", "extern"} and eq is None: out.append(s(a, k - 1))
        elif brace is not None and words & {"struct", "union", "enum"}:
            e, d = brace, 0
            while True:
                d += {"{": 1, "}": -1}.get(toks[e][0], 0)
                if d == 0: break
                e += 1
            # what stands between the `}` and the declarator: its attributes
            f = e + 1
            while f < k and toks[f][0] in ("__attribute__", "__attribute"):
                f += 1; d = 0
                while True:
                    d += {"(": 1, ")": -1}.get(toks[f][0], 0); f += 1
                    if d == 0: break
            b = a
            while toks[b][0] in ("static", "const", "volatile"): b += 1
            out.append(s(b, f - 1) + ";")
        elif eq is None and declares_function(toks, a, k): out.append(s(a, k - 1))
        elif eq is None and k - a == 3 and toks[a][0] in ("struct", "union", "enum"): out.append(s(a, k - 1))  # `struct S;`
        # (an object of the unit's own that a declaration asks after, `extern typeof(x) x;`)
        elif functions and brace is None and any(t[0] in functions for t in toks[a:k]):
            b = a
            while toks[b][0] == "static": b += 1
            out.append("extern " + s(b, (eq if eq is not None else k - 1) - 1) + ";")
        out.append("\n")
    return "".join(out)


ATTRIBUTES = ("__attribute__", "__attribute", "__aligned", "__typeof__", "typeof", "_Alignas")


def fn_body(toks, a, b):
    """Whether the `{` at B, of the item from A, opens a function's body: before it a `)` that is no attribute's of a tag, or an attribute behind one."""
    seen, q = [], 0
    for t in toks[a:b]:  # (without the bounds of its arrays: `long set[(256 + 63) / 64]` is an object)
        q -= t[0] == "]"
        if q == 0 and t[0] != "]": seen.append(t[0])
        q += t[0] == "["
    d, plain, last = 0, [], None
    for x in seen:
        if x == "(":
            if d == 0: plain.append("ATTR" if last in ATTRIBUTES else "()")
            d += 1
        elif x == ")": d -= 1
        elif d == 0 and x.strip(): plain.append(x)
        last = x
    return "()" in plain


def declares_function(toks, a, k):
    if not fn_body(toks, a, k): return False
    # `T (*p)(..);` is an object, `T (*f(..))(..);` a function: whether what stands beside the `*` has parameters of its own
    seen, i = [t[0] for t in toks[a:k]], 0
    while i < len(seen):
        if seen[i] != "(": i += 1; continue
        d, j, inner = 0, i, []
        while True:
            d += {"(": 1, ")": -1}.get(seen[j], 0)
            if d == 0: break
            if d == 2 and seen[j] == "(": inner.append(seen[j - 1])
            j += 1
        if i and seen[i - 1] in ATTRIBUTES: i = j + 1; continue
        return seen[i + 1] != "*" or any(x not in ATTRIBUTES + ("[",) for x in inner)
    return True


# ---- the types ----

class Type:
    def __init__(self, b, i, name):
        self.i, self.name, (self.kind, _, self.size, _, self.x) = i, name, b.t[i]
        self.why = None


def the_types(b):
    """The structures, unions and enumerations a name reaches: by tag, or by a typedef of one without a tag. {ID: Type}, in the order of BTF."""
    got = {}
    for i, (k, n, s, _, x) in enumerate(b.t):
        if k in (STRUCT, UNION, ENUM, ENUM64) and n: got[i] = Type(b, i, {STRUCT: "struct ", UNION: "union "}.get(k, "enum ") + n)
    for i, (k, n, s, _, _) in enumerate(b.t):
        if k == TYPEDEF and b.t[s][0] in (STRUCT, UNION, ENUM, ENUM64) and s not in got: got[s] = Type(b, s, n)
    return got


def passed(b):
    """The types some function's type of the unit passes or returns by value."""
    s = set()
    for k, _, r, _, x in b.t:
        if k == PROTO: s |= {b.bare(t) for t in [r] + x}
    return s


def places(b, i, path="", const=False, vol=False):
    """The members of the type I as [PATH, 'place' or 'scalar' or 'bits' or 'bool' or 'pointer', assignable]: through structures without a tag to their members."""
    for n, t, o, w in b.t[i][4]:
        q = set()
        u = b.bare(t, q)
        k, tag, _, _, x = b.t[u]
        c = const or CONST in q
        p = path + ("." if path and n else "") + n if n else path
        if w: yield p, "bits", not c; continue
        if n: yield p, "open" if k == ARRAY and not x[2] else "place", False
        if k == ARRAY:
            if x[2]:
                yield p + "[%d]" % (x[2] - 1), "place", False
                p, q = p + "[%d]" % (x[2] - 1), set()
                u = b.bare(x[0], q); k, tag, _, _, x = b.t[u]; c = c or CONST in q
            else: continue
        if k in (STRUCT, UNION):
            if not tag: yield from places(b, u, p, c)
        elif k in (INT, ENUM, ENUM64): yield p, "scalar", not c
        elif k == PTR: yield p, "pointer", not c


def natural(b, i):
    """The alignment the type I has by what it holds, no attribute heard."""
    k, _, _, _, x = b.t[b.bare(i)]
    if k == ARRAY: return natural(b, x[0])
    if k in (STRUCT, UNION): return max([natural(b, m[1]) for m in x] + [1])
    return max(1, min(16, b.size(i)))


def named_members(b, i):
    """The members of the type I that have a place and a name, through those without one: [NAME, type]."""
    for n, t, o, w in b.t[i][4]:
        if w: continue
        if n: yield n, t
        elif b.t[b.bare(t)][0] in (STRUCT, UNION): yield from named_members(b, b.bare(t))


def aligned(b, types, gcc, opts, path, text):
    """{ID: words} for the types gcc aligns otherwise than by what they hold (`aligned`, `packed`, a pragma): BTF says nothing of it, and it decides where a
    value goes at a call. Asked of gcc itself, by the numbers in its assembly; a type it cannot name at file scope has no words (drop_named says so)."""
    ask, want = {}, {}
    for n, (i, t) in enumerate(sorted(types.items()), 1):
        if t.kind not in (STRUCT, UNION) or not t.size: continue
        ms = list(named_members(b, i))
        want[n] = i, [natural(b, i)] + [natural(b, m) for _, m in ms]
        ask[n] = "const unsigned long abq_%d[] = { %s };" % (n, ", ".join(["_Alignof(%s)" % t.name] + ["__alignof__(((%s *)0)->%s)" % (t.name, m) for m, _ in ms]))
    while ask:
        with open(path, "w") as h: h.write(text + "\n" + "".join("# %d \"abi-probe\"\n%s\n" % (n + 1, s) for n, s in sorted(ask.items())))
        r = subprocess.run([gcc] + opts + ["-w", "-S", "-fmax-errors=0", "-x", "cpp-output", path, "-o", path + ".s"], capture_output=True, text=True)
        if not r.returncode: break
        bad = {int(m.group(1)) - 1 for m in re.finditer(r"(?m)^abi-probe:(\d+):(?:\d+:)? (?:fatal )?error: ", r.stderr)}
        if not bad & ask.keys(): sys.exit("probe.py: gcc refuses the unit's types: " + r.stderr[:300])
        for n in bad: ask.pop(n, None)
    out, got = {}, {}
    if ask:
        with open(path + ".s") as h: s = h.read()
        for l in s.splitlines():
            m = re.match(r"abq_(\d+):", l)
            if m: at = got.setdefault(int(m.group(1)), []); continue
            m = re.match(r"\s*\.(?:quad|xword)\s+(\d+)", l)
            if m and got: at.append(int(m.group(1)))
            elif not re.match(r"\s*\.(?:align|type|size|globl|global|section)", l) and got: at = []
    for n in ask:
        i, nat = want[n]
        if len(got.get(n, ())) != len(nat): sys.exit("probe.py: %s: %d alignments in gcc's assembly, not %d" % (types[i].name, len(got.get(n, ())), len(nat)))
        if got[n] != nat: out[i] = " aligned " + ",".join(map(str, got[n]))
    return out


def has_const(b, i):
    """Whether an object of the type I cannot be assigned whole: a member, however deep, is const."""
    q = set()
    i = b.bare(i, q)
    k, _, _, _, x = b.t[i]
    return CONST in q or (k == ARRAY and has_const(b, x[0])) or (k in (STRUCT, UNION) and any(has_const(b, m[1]) for m in x))


def flexible(b, i):
    """Whether the last member of the type I, however deep, is an array without a length: gcc says no size of an initializer for it."""
    k, _, _, _, x = b.t[b.bare(i)]
    return bool(k in (STRUCT, UNION) and x and any(b.t[b.bare(m[1])][0] == ARRAY and b.t[b.bare(m[1])][4][2] == 0 or flexible(b, m[1]) for m in x))


UL, UC = "unsigned long", "unsigned char"
BY_VALUE = 64    # a structure no function of the unit passes is passed all the same up to this size
LOCAL = 1024     # a structure above this is copied through pointers alone (a frame of the kernel's is small)


def emit(b, n, t, by):
    """The probe's functions over the type T, number N, as {NAME: TEXT}, and its row of the harness."""
    T, f, ps = t.name, {}, list(places(b, t.i)) if t.kind in (STRUCT, UNION) else []
    fn = lambda k, ret, args, body: f.__setitem__("abp_%s_%d" % (k, n), "%s abp_%s_%d(%s) { %s }" % (ret, k, n, args, body))
    ext = lambda k, ret, args: "extern %s abp_x_%s_%d(%s);\n" % (ret, k, n, args)
    if t.kind in (ENUM, ENUM64):
        cs = t.x[:200]
        fn("l", "void", UL + " *o", " ".join("o[%d] = %s;" % (j, e) for j, e in enumerate(["sizeof(%s)" % T, "_Alignof(%s)" % T, "(%s)-1 < 0" % T] +
           [e for c in cs for e in ("(%s)%s" % (UL, c), "sizeof(%s)" % c, "%s - %s - 1 < 0" % (c, c))])))
        fn("e", T, "long a, %s s, long b" % T, "return a > b ? s : (%s)b;" % T)
        fn("ce", UL, "long a, long v, long b", "return (%s)abp_x_e_%d(a, (%s)v, b);" % (UL, n, T))
        f["abp_ce_%d" % n] = ext("e", T, "long, %s, long" % T) + f["abp_ce_%d" % n]
        return f, dict(kind="e", nl=3 + 3 * len(cs), nv=0)
    plain, all_ = [p for p in ps if p[1] in ("place", "open")], [p for p in ps if p[1] not in ("place", "open")]
    fn("l", "void", "%s *p, %s *o" % (T, UL), " ".join("o[%d] = %s;" % (j, e) for j, e in enumerate(
        ["sizeof(%s)" % T, "_Alignof(%s)" % T, "(%s *)(p + 1) - (%s *)p" % (UC, UC)] +
        [e for p, k, _ in plain for e in ("(%s *)&p->%s - (%s *)p" % (UC, p, UC), "sizeof(p->%s)" % p if k == "place" else "0")])))
    rd = " ".join("o[%d] = (%s)p->%s;" % (j, UL, p) for j, (p, _, _) in enumerate(all_))
    val = lambda p, k, j: "v[%d]" % j if k == "bits" else "(__typeof__(p->%s))v[%d]" % (p, j)
    wr = [(j, p, val(p, k, j)) for j, (p, k, a) in enumerate(all_) if a]
    if all_: fn("r", "void", "%s *p, %s *o" % (T, UL), rd)
    if wr: fn("w", "void", "%s *p, %s *v" % (T, UL), " ".join("p->%s = %s;" % (p, e) for _, p, e in wr))
    const, flex = has_const(b, t.i), flexible(b, t.i)
    if t.size and not const:
        fn("k", "void", "%s *d, %s *s" % (T, T), "*d = *s;")
        if t.size <= LOCAL and wr and not flex:
            one = wr[:1] if t.kind == UNION else wr
            lit = "(%s){ %s }" % (T, ", ".join(".%s = %s" % (p, e) for _, p, e in one if "[" not in p) or "0")
            fn("b", "void", "%s *d, %s *v, %s *p" % (T, UL, T), "*d = %s;" % lit)
            j, p, e = wr[-1]
            fn("h", "void", "%s *d, %s *v, %s *p" % (T, UL, T), "*d = (%s){ .%s = %s };" % (T, p, e) if "[" not in p else "*d = (%s){ };" % T)
            fn("g", "void", "%s *d, %s *v, %s *p" % (T, UL, T), "%s t = *p; t.%s = %s; *d = t;" % (T, p, e))
            fn("q", "void", "%s *d, %s *v, %s *p" % (T, UL, T), "*d = v[0] & 1 ? *p : %s;" % lit)
            fn("m", "static __attribute__((noinline)) %s" % T, "%s *v, %s *p" % (UL, T), "return %s;" % lit)
            fn("n", "void", "%s *d, %s *v, %s *p" % (T, UL, T), "*d = abp_m_%d(v, p);" % n)
            fn("z", "void", "%s *d, %s *v, %s *p" % (T, UL, T), "%s t; t.%s = %s; *d = t;" % (T, p, e))
    if by and t.size:
        put = "__builtin_memcpy(o, &s, sizeof s);"
        six = "long a, long c, long e, long g, long h, %s s, long b, %s *o" % (T, UC)
        for k, args, call in (("v", "long a, %s s, long b, %s *o" % (T, UC), "5, *p, 7, o"), ("s", six, "5, 1, 2, 3, 4, *p, 7, o"))[:by]:
            fn(k, "long", args, put + " return a * 31 + b;")
            fn("c" + k, "long", "%s *p, %s *o" % (T, UC), "return abp_x_%s_%d(%s);" % (k, n, call))
            f["abp_c%s_%d" % (k, n)] = ext(k, "long", args) + f["abp_c%s_%d" % (k, n)]
        if by == 2: fn("cp", "long", "long (*f)(long, %s, long, %s *), %s *p, %s *o" % (T, UC, T, UC), "return f(5, *p, 7, o);")
        if not const and by == 2:
            fn("u", T, "long a, %s *p, long b" % T, "return a > b ? *p : p[1];")
            fn("cu", "void", "%s *d, %s *p" % (T, T), "*d = abp_x_u_%d(9, p, 7);" % n)
            f["abp_cu_%d" % n] = ext("u", T, "long, %s *, long" % T) + f["abp_cu_%d" % n]
        if not const:
            fn("t", T, "long a, %s s, long b" % T, "return s;")
            fn("ct", "void", "%s *d, %s *p" % (T, T), "*d = abp_x_t_%d(9, *p, 7);" % n)
            f["abp_ct_%d" % n] = ext("t", T, "long, %s, long" % T) + f["abp_ct_%d" % n]
        if A64: more_calls(f, fn, ext, n, T, const, put)
    return f, dict(kind="s", nl=3 + 2 * len(plain), nv=len(all_))


def more_calls(f, fn, ext, n, T, const, put):
    """What AAPCS64 decides besides, for the type T by value: `sa` behind seven words, one register left; `sb` behind nine, on the stack from an odd word on;
    `y` a callee that writes over its own; `rp` a result whose registers hold more than the type. (As an argument of `...`
    c2r refuses a structure, on both sides: `va_arg` of it and the call.)"""
    longs = lambda k: ", ".join("long a%d" % j for j in range(k))
    for k, w in (("sa", 7), ("sb", 9)):
        args = "%s, %s s, long b, %s *o" % (longs(w), T, UC)
        fn(k, "long", args, put + " return a0 * 31 + b + (%s) - %d;" % (" + ".join("a%d" % j for j in range(1, w)), w - 1))
        fn("c" + k, "long", "%s *p, %s *o" % (T, UC), "return abp_x_%s_%d(5, %s, *p, 7, o);" % (k, n, ", ".join("1" for _ in range(1, w))))
        f["abp_c%s_%d" % (k, n)] = ext(k, "long", args) + f["abp_c%s_%d" % (k, n)]
    if not const:
        fn("y", "void", "long a, %s s, long b" % T, "__builtin_memset(&s, (int)(a + b), sizeof s); __asm__ volatile(\"\" : : \"r\"(&s) : \"memory\");")
        fn("cy", "void", "%s *d, %s *p" % (T, T), "%s t = *p; abp_x_y_%d(9, t, 7); *d = t;" % (T, n))
        f["abp_cy_%d" % n] = ext("y", "void", "long, %s, long" % T) + f["abp_cy_%d" % n]
        fn("rp", "void", "%s *d, %s (*f)(void)" % (T, T), "*d = f();")


# AAPCS64's rules for what is no structure of the unit's: a function `f` that makes one number of its arguments, called by the other language (`cf`) and
# by its own (`kf`, whose answer in C is the one wanted). [NAME, declarations, result, parameters, body, arguments]
def fixed_calls():
    if not A64 or os.environ.get("ABI_PROBE_FIXED") == "0": return []
    W = "(((__int128)0x1122334455667788l << 64) + 0x99aabbccddeeffl)"
    h = lambda *a: "unsigned long h = 7; " + " ".join("h = h * 31 + (unsigned long)(%s);" % x for x in a) + " return (long)h;"
    two = lambda v: ("%s >> 64" % v, v)
    eight, at8 = ", ".join("long a%d" % j for j in range(8)), ", ".join(str(j + 11) for j in range(8))
    a8 = ["a%d" % j for j in range(8)]
    va = "__builtin_va_list l; __builtin_va_start(l, n); unsigned long h = 7; "
    nxt = lambda T: "h = h * 31 + (unsigned long)__builtin_va_arg(l, %s); " % T
    pat, args = ["int", "long", "unsigned", "long", "int", "unsigned long", "int", "long", "int", "int", "long", "unsigned"], "-3, 1l << 40, 4000000000u, -5l, 6, ~0ul, -8, 9l, 10, -11, 12l, 13u"
    return [
        ["wide", "", "long", "int k, __int128 v, int m", h("k", *two("v"), "m"), "3, %s, 4" % W],
        ["wides", "", "long", "int k, __int128 v, int m, __int128 w, int q", h("k", *two("v"), "m", *two("w"), "q"), "3, %s, 4, -%s, 5" % (W, W)],
        ["wideseven", "", "long", "%s, __int128 v, int m" % ", ".join("long a%d" % j for j in range(7)), h(*(a8[:7] + list(two("v")) + ["m"])), "%s, %s, 4" % (", ".join(str(j + 11) for j in range(7)), W)],
        ["widestack", "", "long", "%s, int k, __int128 v, int m" % eight, h(*(a8 + ["k"] + list(two("v")) + ["m"])), "%s, 3, %s, 4" % (at8, W)],
        ["wideback", "", "__int128", "int k, __int128 v", "return v * 3 + k;", "3, %s" % W],
        ["empty", "struct abn_none { }; ", "long", "long a, struct abn_none e, long b", h("a", "b", "sizeof e"), "3, (struct abn_none){ }, 4"],
        ["emptystack", "struct abn_none; ", "long", "%s, struct abn_none e, int b" % eight, h(*(a8 + ["b"])), "%s, (struct abn_none){ }, 4" % at8],
        ["narrow", "", "long", "signed char a, unsigned char b, short c, unsigned short d, int e, unsigned f, _Bool g, char i", h(*"abcdefgi"), "-3, 200, -300, 60000, -5, 4000000000u, 1, 250"],
        ["narrowstack", "", "long", "%s, signed char a, unsigned char b, short c, unsigned short d, int e, unsigned f, _Bool g, char i, long j" % eight, h(*(a8 + list("abcdefgij"))), "%s, -3, 200, -300, 60000, -5, 4000000000u, 1, 250, 77" % at8],
        ["many", "", "long", "%s, long a8, long a9, long b0, long b1" % eight, h(*(a8 + ["a8", "a9", "b0", "b1"])), at8 + ", 21, 22, 23, 24"],
        ["anyargs", "", "long", "long n, ...", va + "h += n; " + "".join(map(nxt, pat)) + "__builtin_va_end(l); return (long)h;", "2, " + args],
        ["anylate", "", "long", "long a0, long a1, long a2, long a3, long a4, long a5, long a6, long n, ...", va + "h += a6 + n; " + "".join(map(nxt, pat)) + "__builtin_va_end(l); return (long)h;", "1, 2, 3, 4, 5, 6, 7, 8, " + args],
        ["anynarrow", "", "long", "long n, ...", va + "h += n; " + nxt("int") * 6 + "__builtin_va_end(l); return (long)h;", "2, (signed char)-3, (unsigned char)200, (short)-300, (unsigned short)60000, (_Bool)1, (char)250"],
        ["anywide", "", "long", "long n, ...", va + "h += n; { __int128 v = __builtin_va_arg(l, __int128); h = h * 31 + (unsigned long)(v >> 64); h = h * 31 + (unsigned long)v; } " + nxt("int") + "__builtin_va_end(l); return (long)h;", "2, %s, 5" % W],
        ["typedwide", "typedef long abn_even __attribute__((aligned(16))); ", "long", "int k, abn_even v, int m", h("k", "v", "m"), "3, 1l << 40, 4"],
        ["typedlow", "typedef __int128 abn_low __attribute__((aligned(8))); ", "long", "int k, abn_low v, int m", h("k", *two("v"), "m"), "3, %s, 4" % W],
        ["typedpair", "struct abn_pair { long a, b; }; typedef struct abn_pair abn_far __attribute__((aligned(16))); ", "long", "int k, abn_far v, int m", h("k", "v.a", "v.b", "m"), "3, (abn_far){ 5, 6 }, 4"]]


def fixed_text():
    out = []
    for k, decl, ret, ps, body, args in fixed_calls():
        num = "{ __int128 r = %s; return (long)(r >> 64) * 31 + (long)r; }" if ret == "__int128" else "{ return %s; }"
        out += [decl + "%s abp_f%s_0(%s) { %s }" % (ret, k, ps, body), "extern %s abp_x_f%s_0(%s);" % (ret, k, ps),
                "long abp_c%s_0(void) " % k + num % ("abp_x_f%s_0(%s)" % (k, args)), "long abp_k%s_0(void) " % k + num % ("abp_f%s_0(%s)" % (k, args))]
    return "\n".join(out) + "\n" if out else ""


SCALARS = [("b", "_Bool"), ("c", "unsigned char"), ("a", "signed char"), ("h", "unsigned short"), ("s", "short"), ("i", "int")]


def scalars():
    """The narrow types at a call, once a unit: passed and returned over the border, and a result whose register holds more than its type (`g`)."""
    out = []
    for k, T in SCALARS:
        out += ["%s abp_n%s_0(long a, %s x, %s y) { return a ? x : y; }" % (T, k, T, T),
                "extern %s abp_x_n%s_0(long, %s, %s); long abp_o%s_0(long a, long x, long y) { return abp_x_n%s_0(a, (%s)x, (%s)y); }" % (T, k, T, T, k, k, T, T),
                "long abp_g%s_0(%s (*f)(void)) { %s x = f(); return x ? x * 2L + 1 : -7; }" % (k, T, T)]
    if A64:  # (the same behind eight words, on the stack)
        for k, T in SCALARS: out.append("%s abp_m%s_0(%s, %s x, long b) { return b ? x : (%s)0; }" % (T, k, ", ".join("long a%d" % j for j in range(8)), T, T))
    return "\n".join(out) + "\n" + fixed_text()


def drop_named(gcc, opts, path, fixed, probes, types):
    """The probes gcc itself refuses (a type of a block's or a parameter list's scope, whose name the file's scope lacks or has for another) left out, by the line of its errors."""
    while True:
        with open(path, "w") as h:
            h.write(fixed)
            for n, (t, f, _) in sorted(probes.items()):
                s = "# %d \"abi-probe\"\n" % (n + 1) + " ".join(f.values()).replace("\n", " ") + "\n"
                h.write(s)
        r = subprocess.run([gcc] + opts + ["-w", "-fsyntax-only", "-fmax-errors=0", "-x", "cpp-output", path], capture_output=True, text=True)
        bad = {}
        for l in r.stderr.splitlines():
            m = re.match(r"([^:]*):(\d+):(?:\d+:)? (?:fatal )?error: (.*)", l)
            if m and m.group(1) != "abi-probe": sys.exit("probe.py: gcc refuses the unit's types: " + l[:300])
            if m: bad.setdefault(int(m.group(2)) - 1, m.group(3))
        if r.returncode and not bad: sys.exit("probe.py: gcc: " + r.stderr[:400])
        for n, why in bad.items():
            probes.pop(n)[0].why = "gcc: " + why
        if not bad: return


def out_ok(*paths):
    """Refuses an output under /dev, as it is written or behind its links, or one that stands and is no file (bin/lib/out-path.bash)."""
    for p in paths:
        for q in (os.path.normpath(os.path.abspath(p)), os.path.realpath(p)):
            if (q + "/").startswith("/dev/"): sys.exit("probe.py: refused: the output %s is under /dev" % p)
        if os.path.exists(p) and not os.path.isfile(p) and not os.path.isdir(p): sys.exit("probe.py: refused: the output %s is no file" % p)


def main():
    if sys.argv[1:2] == ["--out-ok"]: return out_ok(*sys.argv[2:])
    ipath, opath, d, uid = sys.argv[1:5]
    # ABI_PROBE_DONE: a file of digests, the types proved in another unit; ABI_PROBE_MOST: how many types one probe asks (the rest is said `later`)
    # (a line `DIGEST asked`: asked, and refused or different)
    done = dict((l.split() + ["proved"])[:2] for l in open(os.environ["ABI_PROBE_DONE"])) if os.environ.get("ABI_PROBE_DONE") else {}
    # ABI_PROBE_ONLY: the names of the types to ask, a comma between them
    only = set(filter(None, os.environ.get("ABI_PROBE_ONLY", "").split(",")))
    most = int(os.environ.get("ABI_PROBE_MOST", "100000"))
    opts = sys.argv[5:]
    out_ok(d, opath + ".btf")
    gcc = os.environ["ARBACE_GCC"]
    b = Btf(opath)
    source = open(ipath, encoding="latin-1").read()
    # the functions, and objects, gcc misses stay (a constant expression may name one); where it says no name, all do
    at, keep = os.path.join(d, uid + ".types.i"), set()
    while True:
        text = types_of(source, keep)
        with open(at, "w") as h: h.write(text)
        r = subprocess.run([gcc] + opts + ["-w", "-S", "-fmax-errors=0", "-x", "cpp-output", at, "-o", at + ".s"], capture_output=True, text=True)
        if not r.returncode: break
        more = set(re.findall(r"error: implicit declaration of function .(\w+)", r.stderr) + re.findall(r"error: \W*(\w+)\W* undeclared", r.stderr)) - keep
        if not more: text = types_of(source); print("functions kept"); break
        keep |= more
    by, types, probes, here = passed(b), the_types(b), {}, {}
    own = aligned(b, types, gcc, opts, os.path.join(d, uid + ".align.i"), text)
    for n, (i, t) in enumerate(sorted(types.items()), 1):
        t.n = n
        t.by = i in by
        t.digest = hashlib.sha256(("%s%s|%s" % (b.told(i), own.get(i, ""), t.by or -int(0 < t.size <= BY_VALUE))).encode()).hexdigest()[:24]
        if t.kind in (STRUCT, UNION) and not b.t[i][4] and not t.size: t.why = "empty"; continue
        if t.digest in done: t.why = done[t.digest]; continue
        if only and t.name not in only: t.why = "not asked"; continue
        # (another of its shape stands in this probe)
        if t.digest in here: t.why = "as %d" % here[t.digest]; continue
        if len(probes) >= most: t.why = "later"; continue
        here[t.digest] = n
        f, row = emit(b, n, t, 2 if t.by else int(0 < t.size <= BY_VALUE))
        f["size"] = "_Static_assert(sizeof(%s) == %d, \"another type of this name\");" % (t.name, t.size)
        probes[n] = (t, f, row)
    fixed = text + "\n# 1 \"abi-scalars\"\n" + scalars()
    drop_named(gcc, opts, os.path.join(d, uid + ".c"), fixed, probes, types)
    with open(os.path.join(d, uid + ".types.tsv"), "w") as h:
        for t in types.values(): h.write("%d\t%s\t%d\t%s\t%s\t%s\n" % (t.n, t.name, t.size, "by value" if t.by else "-", t.digest, t.why or "ok"))
    harness(b, os.path.join(d, uid + ".main.c"), probes)


def harness(b, path, probes):
    here = os.path.dirname(os.path.abspath(__file__))
    out, decl, rows = [open(os.path.join(here, "harness.h")).read()], [], []
    names = {k for _, f, _ in probes.values() for k in f if k.startswith("abp_") and not k.startswith("abp_m_")}
    for k, _ in SCALARS: names |= {"abp_%s%s_0" % (x, k) for x in ("nogm" if A64 else "nog")}
    for k in fixed_calls(): names |= {"abp_%s%s_0" % (x, k[0]) for x in "fck"}
    for s in sorted(names): decl.append("extern char C%s[] __attribute__((weak)), R%s[] __attribute__((weak));" % (s[3:], s[3:]))
    has = lambda k, n: "{ C_%s_%d, R_%s_%d }" % (k, n, k, n) if "abp_%s_%d" % (k, n) in names else "{ 0, 0 }"
    for n, (t, f, row) in sorted(probes.items()):
        if row["kind"] == "e":
            rows.append('  { %d, "%s", %d, 1, 0, %d, 0, 0, { %s } },' % (n, t.name, t.size, row["nl"], ", ".join("[F_%s] = %s" % (k, has(k, n)) for k in ("l", "e", "ce"))))
            continue
        m = bytearray(t.size)
        b.held(t.i, 0, m)
        decl.append("static const unsigned char mask_%d[] = { %s };" % (n, ",".join(map(str, runs(m)))))
        ks = [k for k in KINDS if "abp_%s_%d" % (k, n) in names]
        rows.append('  { %d, "%s", %d, 0, %d, %d, %d, mask_%d, { %s } },' % (n, t.name, t.size, int(t.by), row["nl"], row["nv"], n, ", ".join("[F_%s] = %s" % (k, has(k, n)) for k in ks)))
    out += decl + ["static const struct probe probes[] = {"] + rows + ["  { 0 } };",
                   "static const struct narrow narrows[] = {"] + ['  { "%s", { %s }, { %s }, { %s } },' % (T, "C_n%s_0, R_n%s_0" % (k, k), "C_o%s_0, R_o%s_0" % (k, k), "C_g%s_0, R_g%s_0" % (k, k)) for k, T in SCALARS] + [
                   "  { 0 } };", "static const struct fixed fixeds[] = {"] + ['  { "%s", { C_c%s_0, R_c%s_0 }, C_k%s_0, { C_f%s_0, R_f%s_0 } },' % ((k[0],) * 6) for k in fixed_calls()] + [
                   "  { 0 } };"] + (["static void *const stacked[] = { %s };" % ", ".join("C_m%s_0, R_m%s_0" % (k, k) for k, _ in SCALARS)] if A64 else []) + [ "int main(int c, char **v) { return run(c, v); }"]
    open(path, "w").write("\n".join(out) + "\n")


KINDS = ["l", "r", "w", "k", "b", "h", "g", "q", "n", "z", "v", "cv", "s", "cs", "cp", "u", "cu", "t", "ct", "sa", "csa", "sb", "csb", "y", "cy", "rp"]


def runs(m):
    """The mask M as runs of one byte: LENGTH (two bytes, little end first), BYTE, and a length of 0 at the end."""
    out, j = [], 0
    while j < len(m):
        k = j
        while k < len(m) and m[k] == m[j] and k - j < 65535: k += 1
        out += [(k - j) & 255, (k - j) >> 8, m[j]]; j = k
    return out + [0, 0, 0]


if __name__ == "__main__": main()
