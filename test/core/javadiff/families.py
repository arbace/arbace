"""gen.py's families: each a feature of Java by a random shape of its own, f_NAME(g) -> (members of the class, statements of a test)."""

import re

PR = ["byte", "short", "char", "int", "long", "float", "double"]
CODE = {"byte": "b", "short": "s", "char": "c", "int": "i", "long": "l", "float": "f", "double": "d", "boolean": "z", "String": "t"}


def show(g, *es):
    if g.plain:  # nor what j2g's runtime does not hand-write
        es = [e for e in es if not re.search(r"\.compare\(|\.split\(|To(Int|Long)Bits\(", e)]
    return "p(\"%d \" + %s);" % (g.k(), " + \" \" + ".join(es))


def guarded(g, *ls):
    if g.plain:  # a fixture's world has none of these
        ls = [l for l in ls if not re.search(r"\b(EnumMap|TreeMap|HashMap|List|ArrayList|Iterator|Comparator)\b", l)]
    v = g.id("x")
    return ["try {"] + ["  " + x for x in ls] + ["} catch (RuntimeException %s) { p(\"%d \" + why(%s)); }" % (v, g.k(), v)]


def f_assign_order(g):
    """a[i] = i = 2, a[i++] += f(i), an operand that replaces the array or the index (JLS 15.7, 15.26)"""
    t = g.ch(["int", "long", "byte", "short", "char", "double", "float"])
    a, i, b = g.id("a"), g.id("i"), g.id("b")
    out = ["%s[] %s = {%s}, %s = {%s};" % (t, a, ", ".join(g.lit(t) for _ in range(4)), b, ", ".join(g.lit(t) for _ in range(4))), "int %s = %d;" % (i, g.r.randint(0, 3))]
    s = {"a": a, "i": i, "b": b, "t": t}
    forms = [
        "{a}[{i}] = ({t}) ({i} = {k});", "{a}[{i}] += {i} = {k};", "{a}[{i}++ & 3] += {i};", "{a}[++{i} & 3] *= t_i({n}, {i} = {k});",
        "{a}[({i} = {k})] = {a}[{i} ^ 1]++;", "{a}[{i} & 3] = ({a} = {b})[{i} & 3];", "{a}[{i} & 3] -= ({a} = {b})[({i} ^= 1) & 3];",
        "({i} == {k} ? {a} : {b})[{i} = {k}] += {i}++ + {i};", "{i} = {i}++ + ++{i};", "{i} += {i}++ * {i}--;", "{i} = ({i} = {k}) + {i} * ({i} = {k2});",
        "{a}[{i} & 3]++;", "--{a}[({i} += 3) & 3];", "{a}[{i} & 3] = {a}[({i} + 1) & 3] = ({t}) {i};", "{i} = {a}.length + ({a} = {b}).length + ({i} -= {k});",
        "{a}[t_i({n}, {k})] = ({t}) t_i({n2}, {i}++);", "{a}[{i} & 3] %= ({i} = {k}) + 1;", "{i} <<= {i} = {k};", "{i} -= ({i} = {k2}) - {i};"]
    for _ in range(g.r.randint(3, 7)):
        out += guarded(g, g.ch(forms).format(k=g.r.randint(0, 3), k2=g.r.randint(-9, 99), n=g.k(), n2=g.k(), **s))
        g.f("assign-order")
        out.append(show(g, i, "Arrays.toString(%s)" % a if t != "char" else "(int) %s[0] + \",\" + (int) %s[%d]" % (a, a, g.r.randint(1, 3)), "(%s == %s)" % (a, b)))
    return [], out


def f_two_failures(g):
    """two operands that fail: the first one's exception, and what ran before it (JLS 15.7.3, 15.10.4, 15.12.4.4, 15.26.1)"""
    out = ["int[] na = null; int[] ok = {1, 2, 3}; String ns = null; int zero = s_i & 0; C0 no = null; Object[] sa = new String[2]; int j = 0; long[][] ll = {null, {1, 2}};"]
    ops = ["na[j = 9] = 1 / zero;", "na[1 / zero] = 5;", "na[ki(%d)] = 7;", "ok[j = 7] = 1 / zero;", "ok[7] = ki(%d);", "ok[7] += ki(%d);", "na[j++] += ki(%d);",
           "na[j++]++;", "no.x = 1 / zero;", "no.x = ki(%d);", "no.x += ki(%d);", "no.x++;", "no.m(ki(%d));", "no.m(j++);", "ns.length();", "ns.charAt(1 / zero);", "ns.charAt(j++);",
           "sa[5] = Integer.valueOf(j++);", "sa[1] = Integer.valueOf(ki(%d));", "sa[j++] = Integer.valueOf(3);", "sa[0] = j++ > 0 ? \"q\" : (Object) 5L;",
           "j = ok[3] + ki(%d);", "j = ki(%d) / zero;", "j = 1 / zero + ki(%d);", "j = (1 / zero) << ki(%d);", "ll[0][j++] = 1 / zero;", "ll[0][ki(%d)] = 3;", "ll[1][2] = ll[0][j++];", "ll[5][ki(%d)]++;",
           "int[] q = new int[-1 + zero]; j = 5;", "int[][] q = new int[j++][-1 - zero];", "int[][] q = new int[-3][ki(%d)];", "((int[]) (Object) ns)[j++] = 1 / zero;",
           "j = ((Integer) (Object) \"s\") + ki(%d);", "Object o = \"s\"; j = ki(%d) + (Integer) o;", "synchronized (ns) { j = 5; }", "throw (RuntimeException) null;",
           "Integer b = null; j = b + ki(%d);", "Integer b = null; j = ki(%d) + b;", "Integer b = null; ok[7] = b;", "Integer b = null; na[j++] = b;", "switch (ns) { default: j = 3; }",
           "E e = null; switch (e) { case A: j = 1; default: j = 2; }", "for (int q : na) j++;", "no.new2(ki(%d));", "Integer b = null; b++;", "Integer b = null; j = b == 3 ? 1 : 2;",
           "ok[-1]++;", "ok[j = -1] = ok[j = 8];", "j = ok[j = 2] / (ok[j] - 3) + ok[9];", "sa = new Integer[] {ki(%d), 1 / zero};", "long q = 5L % (long) zero;", "j %%= zero;", "ok[j++] /= zero;", "s_b /= (byte) zero;",
           "ns = ns + ki(%d);", "ns += 1 / zero;", "at(ns, ki(%d), 1 / zero);", "at(ns.trim(), ki(%d), 0);", "new C0(1 / zero).m(ki(%d));", "((C1) new C0(1)).m(ki(%d));", "java.util.function.IntSupplier u = ns::length; j++;",
           "java.util.function.IntSupplier u = no::hashCode; j++;", "E.valueOf(\"Q\" + j++);", "int q = ns.length() + na.length;", "int q = na.length + ns.length();", "boolean q = na[0] == 1 || ki(%d) == 2;"]
    for o in g.r.sample(ops, g.r.randint(6, 14)):
        g.f("two-failures")
        o = o.replace("no.new2(", "no.m(3 + ")
        o = o.replace("%d", str(g.k())) if "%d" in o else o
        out += guarded(g, *(["{ %s }" % o.replace("%%", "%")] if not o.startswith("throw") else ["if (j < 99) %s" % o]))
        out.append(show(g, "j", "ok[0]", "ns"))
    n = [] if "ki(" in "".join(g.shared) else ["  static int ki(int n) { tr(\"!\" + n); throw new Y(n); }", "  static void at(String s, int i, int j) { tr(\"at\"); }"]
    g.shared.append("ki(")
    return n, out


def f_array_store(g):
    g.f("array-store")
    out = ["Object[][] all = {new String[3], new Integer[3], new Object[3], new Number[3], new CharSequence[3], new C0[3], new C1[3], new Object[3][], new String[3][2], new int[3][]};"]
    vals = ["\"s\"", "Integer.valueOf(%d)" % g.r.randint(-5, 300), "Long.valueOf(4)", "new C1(2)", "new C0(1)", "null", "new int[2]", "new String[1]", "new StringBuilder(\"b\")", "s_c", "2.5"]
    for v in g.r.sample(vals, 5):
        i = g.id("i")
        out += ["for (int %s = 0; %s < all.length; %s++) {" % (i, i, i), "  try { all[%s][t_i(%d, %d)] = %s; p(\"%d \" + %s + \" ok\"); }" % (i, g.k(), g.ch([0, 1, 2, 3]), v, g.k(), i),
                "  catch (ArrayStoreException | ArrayIndexOutOfBoundsException e) { p(\"%d \" + %s + \" \" + why(e)); }" % (g.k(), i), "}"]
    out += ["Object[] cl = all[0].clone(); p(cl.getClass().getSimpleName() + (cl instanceof String[]) + (all[8] instanceof Object[]) + (cl.length));"]
    return [], ["line = -80;"] + out


def f_patterns(g):
    """sealed types, record patterns, guards with effects, null and dominance, a switch as an expression and a statement"""
    s = g.id("S")
    g.f("pattern-switch")
    d = ["  sealed interface %s permits %sA, %sB, %sC {}" % (s, s, s, s), "  record %sA(int x, String t) implements %s {}" % (s, s), "  record %sB(%s l, Object r) implements %s {}" % (s, s, s),
         "  static final class %sC implements %s { long v = %s; public String toString() { return \"C\" + v; } }" % (s, s, g.lit("long")),
         "  static boolean g%s(int n, boolean b) { tr(\"g\" + n); return b; }" % s]
    arms = ["case %sA(int x, String t) when g%s(%d, x > %d) -> \"1\" + x + t;" % (s, s, g.k(), g.r.randint(-3, 5)),
            "case %sA(var x, var t) when g%s(%d, t == null || t.length() > 1) -> \"2\" + (x + 1);" % (s, s, g.k()),
            "case %sB(%sA(int x, var u), Integer i) when g%s(%d, x < i) -> \"3\" + x + i + u;" % (s, s, s, g.k()),
            "case %sB(%sB(var a, var b), var c) -> \"4\" + a + b + c;" % (s, s),
            "case %sB(var a, String c) -> \"5\" + a + c.length();" % s,
            "case %sB(%sC c, %s r) -> \"6\" + c.v + r;" % (s, s, g.ch(["Number", "Object", "Character"])),
            "case %sC c when g%s(%d, c.v > 5) -> \"7\" + c.v++;" % (s, s, g.k())]
    arms = [a for a in arms if g.p(.75)]
    if g.p(.5):
        arms.insert(g.r.randint(0, len(arms)), "case null -> \"0\";")
    tail = g.ch([["default -> \"d\" + o;"], ["case %sA a -> a.toString();" % s, "case %sC c -> \"c\" + c.v;" % s, "case %sB b -> b.toString();" % s]])
    d += ["  static String m%s(%s o) {" % (s, s), "    return switch (o) {"] + ["      " + a for a in arms + tail] + ["    };", "  }"]
    d += ["  static String n%s(Object o) {" % s, "    String r = \"\";", "    switch (o) {",
          "      case Integer i when i > %d: r += \"I\" + i; break;" % g.r.randint(-2, 200), "      case Integer i: r += \"i\" + (i + 1);  break;",
          "      case String q when q.isEmpty(): r += \"E\"; break;", "      case Character c: r += (char) (c + 1); break;", "      case int[] a when a.length > 1: r += a[1]; break;",
          "      case E e when e.ordinal() > 1: r += e; break;", "      case %s z: r += m%s(z); break;" % (s, s)] + (["      case null: r += \"N\";"] if g.p(.5) else [])
    d += ["      default: r += \"D\";", "    }", "    if (o instanceof %sA(int x, String t) && x != 0 | t == null) r += x; else if (!(o instanceof String w)) r += \"!\"; else r += w.length();" % s, "    return r;", "  }"]
    a = "new %sA(%s, %s)"
    A = lambda: a % (s, g.e("int", 1), g.ch([g.lit("String"), "null"]))
    vs = [A(), A(), "new %sB(%s, %s)" % (s, A(), g.lit("int")), "new %sB(new %sB(null, 'c'), %s)" % (s, s, g.lit("double")), "new %sB(null, \"xyz\")" % s, "new %sB(new %sC(), %s)" % (s, s, g.ch(["5", "'q'", "null"])), "new %sC()" % s, "null"]
    out = ["%s[] vs = {%s};" % (s, ", ".join(vs)), "for (%s v : vs) {" % s] + ["  " + x for x in guarded(g, show(g, "m%s(v)" % s))] + ["}"]
    os = [g.lit("int"), "%s" % g.lit("String"), "'x'", "new int[] {1, 2}", "new int[0]", "E.D", "E.A", "3L", "null", "vs[0]", "vs[2]"]
    out += ["for (Object v : new Object[] {%s}) {" % ", ".join(os)] + ["  " + x for x in guarded(g, show(g, "n%s(v)" % s))] + ["}"]
    return d, out


def f_records(g):
    n = g.id("Rec")
    g.f("record")
    cs = [(g.ch(PR + ["boolean", "String", "Integer", "int[]"]), "c%d" % i) for i in range(g.r.randint(1, 5))]
    ty = [("null" if t == "int[]" else g.lit("int" if t == "Integer" else t)) for t, _ in cs]
    d = ["  record %s(%s) implements Comparable<%s> {" % (n, ", ".join("%s %s" % c for c in cs), n), "    static int made = %s;" % g.lit("int")]
    num = [c for c in cs if c[0] in PR]
    d.append("    %s { made++; %s tr(\"rec\" + made); }" % (n, "".join("%s = (%s) (%s + 1); " % (c, t, c) for t, c in num if g.p(.4))))
    if g.p(.5):
        g.f("record-other-constructor")
        d.append("    %s() { this(%s); tr(\"none\"); }" % (n, ", ".join(ty)))
    else:
        d.append("    static %s none() { return new %s(%s); }" % (n, n, ", ".join(ty)))
    if num and g.p(.5):
        g.f("record-accessor")
        t, c = num[0]
        d.append("    public %s %s() { tr(\"get\"); return (%s) (%s - 1); }" % (t, c, t, c))
    d += ["    public int compareTo(%s o) { return %s; }" % (n, "hashCode() < o.hashCode() ? -1 : hashCode() == o.hashCode() ? 0 : 1" if g.plain else "Integer.compare(hashCode(), o.hashCode())"), "  }"]
    none = "new %s()" % n if any("this(" in x for x in d) else n + ".none()"
    args = lambda: ", ".join("null" if t == "int[]" or (t in ("String", "Integer") and g.p(.2)) else g.e(t, 1) for t, _ in cs)
    out = guarded(g, "%s a = %s, b = %s, c = new %s(%s);" % (n, none, none, n, args()),
                  show(g, "a", "c", "c.%s()" % cs[0][1] if cs[0][0] != "int[]" else "0"),
                  show(g, "a.equals(b)", "a.equals(c)", "(a.hashCode() == b.hashCode())", "a.compareTo(b)", "a.equals(null)", "%s.made" % n),
                  show(g, "a.hashCode()") if not any(t in ("boolean",) for t, _ in cs) else "")
    # (a record's hashCode is not specified beyond its contract: what HotSpot gives is what jrt gives, 31 * h + hash)
    return d, out


def f_enums(g):
    n = g.id("En")
    g.f("enum")
    ks = ["K%d" % i for i in range(g.r.randint(2, 5))]
    con = []
    for k in ks:
        b = g.r.random()
        con.append("%s(%s)%s" % (k, g.lit("int"), " { public int op(int a) { return a %s v; } }" % g.ch(["+", "*", "^", "-"]) if b < .5 else " { public int op(int a) { tr(name()); return super.op(a) + ordinal(); } public String toString() { return \"<\" + name().toLowerCase(); } }" if b < .7 else ""))
    d = ["  interface I%s { int op(int a); default int tw(int a) { return op(op(a)); } }" % n, "  enum %s implements I%s {" % (n, n), "    %s;" % ", ".join(con),
         "    static int cnt = %d; static final int KON = %d;" % (g.r.randint(0, 9), g.r.randint(0, 9)), "    static { for (%s e : values()) cnt += e.v; tr(\"clinit\" + cnt); }" % n,
         "    final int v; int w = KON;", "    %s(int v) { this.v = v + ordinal(); }" % n, "    public int op(int a) { return a - v; }", "    %s next() { return values()[(ordinal() + 1) %% values().length]; }" % n, "  }"]
    sw = ["switch (e) {"]
    for k in g.r.sample(ks, g.r.randint(1, len(ks))):
        sw.append("  case %s: p(\"%d is %s\"); %s" % (k, g.k(), k, g.ch(["break;", "", "break;"])))
    if g.p(.5):
        sw.append("  default: p(\"%d other\");" % g.k())
    sw.append("}")
    x = g.e("int", 1)
    out = guarded(g, *(["p(\"\" + %s.KON);" % n, "for (%s e : %s.values()) {" % (n, n), "  p(\"%d \" + e + e.op(%s) + \" \" + e.tw(3) + e.next() + e.w + e.compareTo(%s.K1) + e.getDeclaringClass().getSimpleName());" % (g.k(), x, n)] + ["  " + q for q in sw] + ["}",
                       "EnumMap<%s, Integer> em = new EnumMap<>(%s.class); em.put(%s.K1, 3); em.put(%s.K0, %s); p(\"%d \" + em + %s.valueOf(\"K0\") + (%s.valueOf(\"K1\") == %s.K1));" % (n, n, n, n, g.lit("int"), g.k(), n, n, n),
                       "p(\"%d \" + switch (%s.K%d) { case K0 -> { tr(\"y\"); yield 1; } case K1 -> 'c'; default -> 2.5f; });" % (g.k(), n, g.r.randint(0, 1)), "%s.valueOf(%s);" % (n, g.ch(["\"K9\"", "null", "\"K0\""]))]))
    return d, out


def f_finally_jumps(g):
    """break, continue and return through one, two, three finallies, with loop variables the finally reads or writes"""
    g.f("finally-jump")
    L, M, i, j, t = g.id("L"), g.id("M"), g.id("i"), g.id("j"), g.id("t")
    jm = "break %s;" % M
    js = ["break;", "continue;", "break %s;" % L, "continue %s;" % L, "return %s;" % i, "throw new X(%s);" % i, jm, "%s += 1;" % j, "return %s++ + %s;" % (t, i)]
    c = lambda: "if ((%s + %s) %% %d == %d) %s" % (i, g.ch([j, t]), g.r.randint(2, 4), g.r.randint(0, 2), g.ch(js))
    fn = g.id("fj")
    fin = lambda: "%s %s" % (g.ch(["tr(\"f\" + %s + %s);" % (i, j), "%s += %s;" % (t, i), "%s++;" % j, "p(\"%d \" + %s + %s + %s);" % (g.k(), i, j, t)]), c() if g.p(.4) else "")
    d = ["  static int %s(int n) {" % fn, "    int %s = n;" % t, "    %s: for (int %s = 0; %s < %d; %s++) {" % (L, i, i, g.r.randint(2, 5), i), "      tick();", "      try {",
         "        %s: for (int %s = 0; %s < %d; %s) {" % (M, j, j, g.r.randint(2, 5), g.ch([j + "++", j + " += 2", "%s++, %s += %s" % (j, t, i)])), "          tick();", "          try {", "            " + c(), "            try { %s } finally { %s }" % (c(), fin()),
         "            " + c(), "          } catch (X x) { tr(\"x\" + x.k); %s } finally {" % (c() if g.p(.5) else ""), "            " + fin(), "          }", "          %s += 10;" % t, "        }", "      } finally {",
         "        { int %s = -1; %s }" % (j, fin().replace(jm, "break;")), "      }", "      %s += 100;" % t, "    }", "    return %s;" % t, "  }"]
    return d, sum([guarded(g, show(g, "%s(%d)" % (fn, k))) for k in range(3)], [])


def f_finally_values(g):
    """what a return's value is when a finally assigns the variable, returns itself or throws; nested; as a while's condition"""
    d, out = [], []
    for _ in range(g.r.randint(2, 4)):
        g.f("finally-value")
        n, t = g.id("fv"), g.ch(["int", "long", "String", "Integer", "double"])
        inc = {"String": "v += \"+\";", "Integer": "v++;"}.get(t, "v += 1;")
        v2 = g.lit("int" if t == "Integer" else t)
        d += ["  static %s %s(int k, %s v) {" % (t, n, t), "    %s (true) {" % "while", "      try {", "        try {", "          if (k == 0) return v;", "          if (k == 1) throw new X(k);", "          if (k == 2) { v = %s; break; }" % v2,
              "          if (k == 3) { k = 0; continue; }", "          s_i = 1 / (k - 4);", "          return v = %s;" % v2, "        } finally { %s tr(\"in\" + v); %s }" % (inc, g.ch(["", "", "if (k == 5) return v;", "if (k == 1) throw new Y(9);", "if (k == 4) break;"])),
              "      } catch (%s e) { %s %s } finally { %s tr(\"out\" + v); }" % (g.ch(["X", "Y", "RuntimeException", "ArithmeticException"]), inc, g.ch(["if (k < 9) return v;", "", "if (k < 9) throw e;", "if (k < 9) break;"]), inc), "      k = 0;", "    }", "    %s" % inc, "    return v;", "  }"]
        for k in range(6):
            out += guarded(g, show(g, "%s(%d, %s)" % (n, k, v2)))
    return d, out


def f_class_init(g):
    """when a class is initialized, in which order, what an initializer that throws leaves (JLS 12.4, 12.5)"""
    g.f("class-init")
    n = [g.id("Ci") for _ in range(6)]
    d = ["  static int in(String s, int v) { tr(s); return v; }"] if "in(" not in g.shared else []
    g.shared.append("in(")
    con = g.r.randint(0, 99)
    d += ["  interface %s { int F = in(\"I%s\", %d); int K = %d; default void dm() { } }" % (n[0], n[0], con, con), "  interface %s { int F = in(\"J%s\", 4); }" % (n[1], n[1]),
          "  static class %s implements %s { static int a = in(\"P\", 1); static final int K = %d; static final int NK = in(\"PK\", 2); static final Integer BK = %d; int z = in(\"pz\", 3); %s() { tr(\"P()\"); v(); } void v() { tr(\"pv\"); } static void st() { tr(\"st\"); } }" % (n[2], n[0], con, con, n[2]),
          "  static class %s extends %s implements %s { static int b = in(\"Q\", a + 1); int q = in(\"qz\", 7); { tr(\"q{\" + q); } %s(int k) { tr(\"Q\" + k + q); } void v() { tr(\"qv\" + q); } static { b += %d; tr(\"Qs\" + b); } }" % (n[3], n[2], n[1], n[3], con),
          "  static class %s { static int ok = 5; static int bad = in(\"bad\", 1) / (ok - 5); static int never = in(\"never\", 1); %s() { tr(\"no\"); } static int sm() { return ok; } }" % (n[4], n[4]),
          "  static class %s { static %s me = new %s(); static int c1; static int c2 = %d; int snap; %s() { c1++; c2++; snap = c2; } }" % (n[5], n[5], n[5], g.r.randint(2, 50), n[5])]
    acts = ["p(\"\" + %s.K);" % n[2], "p(\"\" + %s.K);" % n[0], "p(\"\" + %s.F);" % n[0], "p(\"\" + %s.a);" % n[3], "%s.st();" % n[3], "new %s(in(\"arg\", 5));" % n[3], "%s[] ar = new %s[in(\"len\", 2)]; p(\"\" + ar.length);" % (n[3], n[3]), "p(\"\" + %s.BK);" % n[2],
            "p(\"\" + %s.b);" % n[3], "p(\"\" + (s_p instanceof Object ? 1 : 0) + %s.class.getSimpleName());" % n[3], "%s.b = in(\"rhs\", 9);" % n[3], "%s.a += in(\"rhs\", 9);" % n[2], "%s x = null; x.st();" % n[2], "p(\"\" + %s.F);" % n[1],
            "p(\"\" + %s.c1 + %s.c2 + %s.me.snap);" % (n[5], n[5], n[5]), "in(\"left\", 1); %s.b += %s.F;" % (n[3], n[1]), "%s y = new %s(1); y.v();" % (n[2], n[3])]
    bad = ["p(\"\" + %s.ok);" % n[4], "new %s();" % n[4], "%s.sm();" % n[4], "%s.bad = in(\"r\", 1) ;" % n[4]]
    out = []
    for a in g.r.sample(acts, g.r.randint(4, 9)) + g.r.sample(bad, 2):
        out += ["try { %s } catch (Throwable t) { p(\"%d \" + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : \"\")); }" % (a, g.k()), "tr(\"|\");"]
    return d, out


def f_instance_init(g):
    """a field's initializer, an instance block, a constructor's chain, an overridden method that sees fields not set"""
    g.f("instance-init")
    a, b = g.id("Ia"), g.id("Ib")
    fs = ["int y;"] + g.r.sample(["final int k = %d;" % g.r.randint(1, 9), "int x = sup(\"x\");", "String s = \"s\" + sup(\"s\");", "{ y = sup(\"y\"); }", "int w = this.w0() + 1;", "long l = %s;" % g.lit("long")], g.r.randint(2, 6))
    d = ["  static abstract class %s { int n = 1; %s(int v) { tr(\"A\" + v); n += v; init(v); } abstract void init(int v); int sup(String s) { tr(s + n); return n++; } int w0() { return n * 2; } }" % (a, a),
         "  static class %s extends %s { %s int z = 5; int set; final String fs; { tr(\"{\" + z + n + set); }" % (b, a, " ".join(fs)),
         "    %s() { this(%d); tr(\"B()\" + z); }" % (b, g.r.randint(0, 9)), "    %s(int v) { super(v++ + v); fs = \"f\" + v; tr(\"Bv\" + v + z + set); }" % b,
         "    void init(int v) { set = 9; z = v; tr(\"init\" + z + fs); } public String toString() { return fs + z + \",\" + set + \",\" + n; } }"]
    return d, guarded(g, show(g, "new %s()" % b), show(g, "new %s(%s)" % (b, g.e("int", 1))), "%s q = new %s(3) { int z = 7; { tr(\"an\" + z + super.z); } void init(int v) { tr(\"anon\" + z); super.init(v + 1); } };" % (b, b), show(g, "q", "q.z", "((%s) q).z" % b))


def f_inner(g):
    """inner, local and anonymous classes: this$0, captured values, shadowing, a null outer, an inner class's subclass"""
    g.f("inner-class")
    o = g.id("Ou")
    d = ["  static class %s {" % o, "    int v = %s; static int made;" % g.lit("int"), "    class In { int v = %s; int sum(int v) { made++; return v + this.v + %s.this.v; } class Deep { int all() { return v + %s.this.v++ + ++In.this.v; } } }" % (g.lit("int"), o, o),
         "    class Sub extends In { int v = 3; int sum(int a) { return super.sum(a) * 2 + super.v + ((In) this).v; } }",
         "    In mk() { tr(\"mk\"); return new In(); }", "    IntSupplier cnt(final int st) { int loc = st * 3; class Lo implements IntSupplier { int c = st; public int getAsInt() { c += loc; v += c; return c; } } return %s; }" % g.ch(["new Lo()", "new Lo() { public int getAsInt() { return super.getAsInt() - 1; } }"]), "  }",
         "  static %s ou(int n, %s o) { tr(\"ou\" + n); return o; }" % (o, o), "  static class %sX extends %s.In { %sX(%s o, int k) { o.super(); tr(\"X\" + (k + v)); } }" % (o, o, o, o)]
    out = guarded(g, "%s o = new %s(); %s.In a = o.new In(), b = o.new Sub(), c = ou(1, o).mk(); %s.In.Deep e = a.new Deep();" % (o, o, o, o),
                  show(g, "a.sum(%s)" % g.e("int", 1), "b.sum(2)", "c.v", "e.all()", "e.all()", "o.v", "a.v", "%s.made" % o),
                  "IntSupplier s1 = o.cnt(%s), s2 = o.cnt(2); s1.getAsInt(); s2.getAsInt();" % g.lit("int"), show(g, "s1.getAsInt()", "s2.getAsInt()", "o.v"),
                  show(g, "new %sX(o, 5).sum(1)" % o))
    out += guarded(g, "%s o = null; o.new In().sum(ki2(%d));" % (o, g.k())) + guarded(g, "new %sX(null, ki2(%d));" % (o, g.k())) + guarded(g, "ou(3, null).new Sub();")
    if "ki2(" not in g.shared:
        d.append("  static int ki2(int n) { tr(\"!\" + n); throw new Y(n); }")
        g.shared.append("ki2(")
    out += ["int[] cap = {%d}; Runnable[] rs = new Runnable[3];" % g.r.randint(0, 9), "for (int i = 0; i < 3; i++) { int h = i * i; rs[i] = new Runnable() { int own = h; public void run() { cap[0] += own++ + h; tr(\"run\" + own); } }; }",
            "for (Runnable r : rs) { r.run(); r.run(); }", show(g, "cap[0]")]
    return d, out


def f_lambdas(g):
    """bound receivers evaluated once and checked at once, references of every kind, adaptations, captures"""
    g.f("lambda")
    n = g.id("la")
    d = ["  static <A, B, C> Function<A, C> %s(Function<? super A, ? extends B> f, Function<? super B, ? extends C> h) { return a -> h.apply(f.apply(a)); }" % n,
         "  static int va%s(Object... os) { return os == null ? -1 : os.length; }" % n, "  static long wide%s(long a, double b) { return a + (long) b; }" % n,
         "  interface Tri%s { long go(int a, char b); }" % n, "  interface Ob%s { Object go(int a, Integer b); }" % n, "  interface Un%s { void go(int a); }" % n]
    x = g.lit("int")
    pool = [["StringBuilder sb = new StringBuilder(\"q\"); Supplier<String> s = sb::toString; sb.append(1); sb = null;", show(g, "s.get()")],
            ["C0 r = s_p; IntUnaryOperator f = ob(%d, r)::m; r = null;" % g.k(), show(g, "f.applyAsInt(2)", "f.applyAsInt(3)")],
            ["C0 r = null; tr(\"b4\"); IntUnaryOperator f = r::m; tr(\"after\");"], ["C0 r = null; IntUnaryOperator f = q -> r.m(q); tr(\"after\"); f.applyAsInt(1);"],
            ["Function<Integer, int[]> mk = int[]::new; IntFunction<String[][]> m2 = String[][]::new;", show(g, "mk.apply(3).length", "m2.apply(2).length"), "mk.apply(-2);"],
            ["Tri%s t = Main::wide%s;" % (n, n), show(g, "t.go(5, 'c')")], ["Ob%s t = Main::va%s, u = (a, b) -> a > b ? a : b;" % (n, n), show(g, "t.go(5, 6)", "u.go(5, 6)", "u.go(%s, 3).getClass().getSimpleName()" % x), "u.go(1, null);"],
            ["Un%s t = Main::va%s, u = s_o == null ? a -> tr(\"z\" + a) : a -> s_i += a, w = Integer::valueOf, y = C0::new; t.go(1); u.go(2); w.go(3); y.go(4);" % (n, n), show(g, "s_i")],
            ["Function<Object, String> f = Object::toString; Function<String, Integer> h = String::length;", show(g, "%s(f, h).apply(%s)" % (n, x), "%s(h, f).apply(\"four\")" % n), "%s(f, h).apply(null);" % n],
            ["IntFunction<IntFunction<IntUnaryOperator>> cur = a -> b -> c -> a * b - c + s_i;", show(g, "cur.apply(%s).apply(3).applyAsInt(4)" % x)],
            ["int[] c = {0}; Supplier<Supplier<Integer>> ss = () -> { int q = ++c[0]; return () -> q + c[0]++; }; Supplier<Integer> a = ss.get(), b = ss.get();", show(g, "a.get()", "b.get()", "a.get()", "c[0]")],
            ["BiFunction<Integer, Integer, Integer> f = Math::max; ToLongFunction<Integer> w = Integer::intValue; ToIntFunction<Integer> un = i -> i; Comparator<String> cm = String::compareTo;",
             show(g, "f.apply(3, %s)" % x, "w.applyAsLong(7)", "cm.reversed().compare(\"a\", \"b\")"), "un.applyAsInt(null);"],
            ["Runnable r = () -> { throw new X(3); }; try { r.run(); } finally { tr(\"fin\"); }"],
            ["Supplier<Runnable> sr = () -> () -> tr(\"inner\"); sr.get().run(); Callable2 k = E::values;", show(g, "k.go().length")],
            ["Object o = (Supplier<String> & D0) () -> \"both\";", show(g, "((D0) o).q()", "((Supplier<?>) o).get()")]]
    if "Callable2" not in g.shared:
        d.append("  interface Callable2 { E[] go(); }")
        g.shared.append("Callable2")
    out = []
    for q in g.r.sample(pool, g.r.randint(4, 8)):
        out += guarded(g, *q)
        g.f("lambda-shape")
    return d, out


def f_bridges(g):
    """generic classes and interfaces, bridges, covariant returns, a cast a bridge makes, heap pollution"""
    g.f("bridge")
    b = g.id("Br")
    d = ["  static abstract class %s<T> { T last; T id(T t) { tr(\"base\"); return last = t; } abstract Number size(T t); T twice(T t) { return id(id(t)); } }" % b,
         "  static class %sS extends %s<String> implements Comparable<%sS>, Function<String, Integer> { String id(String s) { tr(\"str\"); return super.id(s + \"'\"); } Integer size(String s) { return s.length(); } public int compareTo(%sS o) { return last.compareTo(o.last); } public Integer apply(String s) { return size(s) * 2; } }" % (b, b, b, b),
         "  static class %sI extends %s<Integer> { Integer id(Integer i) { return last = i + 1; } Long size(Integer i) { return (long) i << 33; } }" % (b, b),
         "  static <T extends Comparable<? super T>> T top%s(T a, T... r) { for (T x : r) if (x.compareTo(a) > 0) a = x; return a; }" % b, "  @SuppressWarnings(\"unchecked\") static <T> T un%s(Object o) { tr(\"un\"); return (T) o; }" % b]
    out = guarded(g, "%sS s = new %sS(); %s<String> q = s; %sI i = new %sI();" % (b, b, b, b, b), show(g, "q.twice(\"a\")", "q.size(\"four\")", "i.twice(%s)" % g.lit("int"), "((%s<Integer>) i).size(3)" % b, "s.apply(\"xy\")"),
                  show(g, "top%s(3, %s, 5)" % (b, g.lit("int")), "top%s(\"b\", \"abc\")" % b, "top%s('c')" % b), "Function raw = s; raw.apply(%s);" % g.ch(["5", "\"ok\"", "null"]))
    out += guarded(g, "%s raw = new %sS(); raw.id(Integer.valueOf(3)); tr(\"no\");" % (b, b)) + guarded(g, "List<String> l = new ArrayList<>(); ((List) l).add(5); Object o = l.get(0); tr(\"obj\"); String t = l.get(0); tr(\"no\");")
    out += guarded(g, "Object o = un%s(\"x\"); tr(\"ok\"); int k = Main.<Integer>un%s(\"x\"); tr(\"no\");" % (b, b)) + guarded(g, "Comparable c = \"s\"; c.compareTo(4);")
    if g.plain:  # its own Function: the fixtures' world has not the JDK's
        d = ["  interface Function<A, B> { B apply(A a); }"] + d
    return d, out


def f_defaults(g):
    """default methods: the most specific one, a class's before an interface's, X.super.m, private and static members"""
    g.f("default-method")
    n = [g.id("Df") for _ in range(6)]
    d = ["  interface %s { default String m() { return \"a\" + h(1); } private String h(int i) { return i + k(); } default String k() { return \"ka\"; } static String s() { return \"sa\"; } }" % n[0],
         "  interface %s extends %s { default String m() { return \"b\" + %s.super.m(); } }" % (n[1], n[0], n[0]), "  interface %s extends %s { %s }" % (n[2], n[0], g.ch(["default String k() { return \"kc\"; }", "String k();", ""])),
         "  static class %s { public String m() { return \"class\"; } public String k() { return \"kk\"; } }" % n[3], "  static class %s implements %s, %s { %s public String k() { return \"kd\" + %s.super.k(); } }" % (n[4], n[1], g.ch([n[0], n[0]]), g.ch(["public String m() { return \"d\" + %s.super.m() + %s.s(); }" % (n[1], n[0]), ""]), n[1]),
         "  static class %s extends %s implements %s, %s { %s }" % (n[5], n[3], n[1], n[2], g.ch(["", "public String m() { return super.m() + %s.super.m(); }" % n[1]]))]
    return d, guarded(g, "%s a = new %s(), b = new %s(), c = new %s() {}; %s e = new %s();" % (n[0], n[4], n[5], n[1], n[3], n[5]), show(g, "a.m()", "b.m()", "c.m()", "e.m()", "a.k()", "b.k()", "%s.s()" % n[0]))


def f_overloads(g):
    """the choice of an overload: widening before boxing before varargs, the most specific, null, constants (JLS 15.12.2)"""
    g.f("overload")
    n = g.id("ov")
    sigs = ["int a", "long a", "double a", "Integer a", "Object a", "Number a", "short a", "char a", "String a", "CharSequence a", "int... a", "Object... a", "long... a", "byte a", "float a"]
    ch = g.r.sample(sigs, g.r.randint(4, 8))
    if "Object a" not in ch:
        ch.append("Object a")
    if "String a" in ch and ("Integer a" in ch or "Number a" in ch):
        ch.remove("String a")
    if "CharSequence a" in ch and ("Integer a" in ch or "Number a" in ch):
        ch.remove("CharSequence a")
    if "int... a" in ch and "Object... a" in ch:
        ch.remove("Object... a")
    d = ["  static String %s(%s) { return \"%s \"; }" % (n, s, s.replace(" a", "")) for s in ch]
    d += ["  static String two%s(int a, long b) { return \"il\" + a + b; }" % n, "  static String two%s(long a, Integer b) { return \"lI\" + a + b; }" % n, "  static String two%s(Object a, Object... b) { return \"Ov\" + a + b.length; }" % n,
          "  static String two%s(double a, double b) { return \"dd\" + a + b; }" % n]
    args = ["1", "(byte) 1", "(short) 1", "'a'", "1L", "1f", "1.0", "\"s\"", "(Object) \"s\"", "Integer.valueOf(1)", "Long.valueOf(1)", "Character.valueOf('c')", "new StringBuilder()", "new int[2]", "s_i++", "s_b += 1", "s_c++", "true ? 1 : 'a'", "true ? 1 : 2L", "s_z ? 1 : 'a'", "s_z ? s_I : 'a'", "s_z ? null : 1", "s_b"]
    out = ["String r = \"\";"]
    for a in g.r.sample(args, 12):
        out.append("r += %s(%s);" % (n, a))
    out += ["p(r); r = \"\";"]
    for a in g.r.sample(["1, 2", "1, 2L", "1L, 2", "1L, 2L", "'a', 'b'", "1, 'c'", "1f, 2", "1, s_I", "\"a\"", "\"a\", 1, 2", "1, 2, 3", "\"a\", null, null", "\"a\", new Object[3]", "\"a\", new int[3]"], 8):
        out.append("try { r += two%s(%s) + \";\"; } catch (NullPointerException e) { r += \"npe;\"; }" % (n, a))
    return d, out + ["p(r);"]


def f_boxing(g):
    """identity in the caches, equals across types, a conditional's promotion, compound assignment and ++ on boxes"""
    g.f("boxing")
    v = g.ch([127, 128, -128, -129, 0, 1000])
    out = ["Integer a = %d, b = %d; int c = %d; Long l = (long) %d, m = (long) %d; Short s = (short) %d; Byte y = (byte) %d; Character h = (char) %d, h2 = (char) %d; Object o;" % (v, v, v, v, v, v, v & 127, v & 255, v & 255)]
    if v not in (128, -129, 1000):
        out.append(show(g, "(a == b)", "(l == m)", "(h == h2)" if v & 255 <= 127 else "0", "(Integer.valueOf(%d) == a)" % v))
    out += [show(g, "a.equals(b)", "a.equals(c)", "l.equals(a)", "l.equals((long) c)", "s.equals(c)", "(a == c)", "(l == c)", "(a <= b && a >= b)", "new Object[] {a}[0].equals(%d)" % v),
            "o = s_z ? a : l; %s" % show(g, "o", "o.getClass().getSimpleName()"), "o = s_z ? a : (Object) l; %s" % show(g, "o.getClass().getSimpleName()"), "o = s_z ? a : 'x'; %s" % show(g, "o", "o.getClass().getSimpleName()"),
            "o = s_z ? 1 : 2.0; %s" % show(g, "o"), "a++; ++b; a += b--; h++; y = (byte) (y + 1); s_I = a++ + ++a; %s" % show(g, "a", "b", "(int) h", "y", "s_I"),
            "Integer[] ia = {1, 2, 3}; int i = 0; ia[i++]++; ia[i++] += i; ia[i] = ia[0]--; %s" % show(g, "ia[0]", "ia[1]", "ia[2]", "i")]
    out += guarded(g, "Integer nn = null; long q = s_z ? nn : 5L; p(\"q\" + q);") + guarded(g, "Integer nn = null; Object q = s_z ? nn : 5; p(\"q\" + q);") + guarded(g, "Integer nn = null; Integer q = s_z ? nn : Integer.valueOf(5); p(\"q\" + q);")
    out += guarded(g, "Map<Character, Integer> mp = new TreeMap<>(); for (char q : \"%s\".toCharArray()) mp.merge(q, 1, Integer::sum); mp.put('z', mp.getOrDefault('z', 0) + 1); p(mp.toString()); int w = mp.get('!');" % g.ch(["hello", "aab", ""]))
    out += guarded(g, "Long k = %s; k <<= 3; k ^= c; k >>>= a; %s Double e = 1.5; e /= 0; e %%= 2; %s Boolean t = s_z; t ^= true; t |= c > 3; %s" % (g.lit("long"), show(g, "k"), show(g, "e", "e.equals(Double.NaN)", "(e == e.doubleValue())"), show(g, "t")))
    out += [show(g, "Double.valueOf(0.0).equals(-0.0)", "(0.0 == -0.0)", "Double.compare(0.0, -0.0)", "Float.valueOf(Float.NaN).equals(0f / 0f)", "Math.min(-0.0, 0.0)", "Math.max(-0.0f, 0.0f)")]
    return [], out


def f_overflow_loops(g):
    """long loops over ints and longs that overflow, shift by any count, mixed widths"""
    out = []
    for _ in range(g.r.randint(1, 3)):
        g.f("overflow-loop")
        t = g.ch(["int", "long", "short", "byte", "char", "float"])
        x, i = g.id("x"), g.id("i")
        n = g.r.randint(40, 700)
        ops = ["{x} += {i} * {k};", "{x} ^= {x} << {s};", "{x} ^= {x} >>> {s};", "{x} = ({t}) ({x} * {k} + {i});", "{x} -= {x} >> {i};", "{x} *= {i} | 1;", "{x} += {i} << {i};", "{x} = ({t}) ({x} / 3 - {i});", "{x} %= {k} | 1;", "{x} >>>= {i} & 3;", "{x} += ({x} & 1) == 0 ? {i} : -{i};", "{x}++;", "{x} = ({t}) ~{x};", "{x} |= ({x} << {i}) & {k};", "{x} += {l};"]
        if t == "float":
            ops = ["{x} += {i} * 0.1f;", "{x} *= 1.0001f;", "{x} -= {i} / 3;", "{x} = {i} % 7 - {x} / 2;", "{x} += {k};", "{x} = (float) ({x} * 1.1);"]
        body = [g.ch(ops).format(x=x, i=i, t=t, k=g.r.randint(-9999, 99999), s=g.r.randint(0, 70), l=g.lit("long")) for _ in range(g.r.randint(2, 4))]
        out += ["%s %s = %s;" % (t, x, g.lit(t))] + ["for (int %s = %d; %s < %d; %s++) {" % (i, 0, i, n, i)] + ["  " + b for b in body] + ["}", show(g, x if t != "char" else "(int) " + x)]
    a, b = g.id("u"), g.id("u")
    out += ["int %s = Integer.MAX_VALUE - 3, %s = 0; do { %s++; } while (++%s > 0); %s" % (a, b, b, a, show(g, a, b)), "byte bb = 120; int cc = 0; while (bb++ > 0) cc += bb; %s" % show(g, "bb", "cc"), "char ch = 0; ch--; ch += 2; ch -= 5; short sh = (short) ch; %s" % show(g, "(int) ch", "sh", "(sh >>> 4)", "(ch >>> 4)", "(byte) ch")]
    return [], out


def f_conversions(g):
    """every primitive from every other, at the edges (JLS 5.1.2, 5.1.3), and as text"""
    out = []
    for _ in range(g.r.randint(3, 6)):
        s = g.ch(PR)
        v = g.id("v")
        g.f("conversion-row-" + s)
        out.append("{ %s %s = %s; p(\"%d \" + (byte) %s + \" \" + (short) %s + \" \" + (int) (char) %s + \" \" + (int) %s + \" \" + (long) %s + \" \" + (float) %s + \" \" + (double) %s); }" % ((s, v, g.lit(s), g.k()) + (v,) * 7))
    d, e = g.id("d"), g.id("e")
    out += ["double %s = %s; float %s = %s;" % (d, g.lit("double"), e, g.lit("float")), show(g, "%s %% %s" % (d, g.lit("double")), "(%s + 0.1f)" % e, "(float) %s" % d, "(int) %s" % e, "(long) (%s * 1e10)" % d, "(char) 66", "(%s == %s)" % (d, d), "(%s != %s)" % (e, e), "(%s < %s)" % (d, e), "-%s" % d, "(%s - %s)" % (d, d)),
            show(g, "(int) Float.NaN", "(long) Double.POSITIVE_INFINITY", "(byte) 300.7", "(char) -1.5 + 0", "(short) 1e10", "1 / 3f", "2 / 3.0", "100f / 3", "1e7", "1.0E-3", "123456789f", "0x1p-1074", "(double) 0.1f", "1e21f", "(0.1 + 0.2)", "Float.floatToIntBits(%s)" % e, "Double.doubleToLongBits(%s)" % d)]
    ts = [g.ch(PR) for _ in range(5)]
    out += ["%s w%d = (%s) %s;" % (t, i, t, "s_d" if i == 0 else "w%d" % (i - 1)) for i, t in enumerate(ts)] + [show(g, *["%sw%d" % ("(int) " if t == "char" else "", i) for i, t in enumerate(ts)])]
    return [], out


def f_strings(g):
    """concatenation of every type, its operands' order, constants, identity of what is interned"""
    g.f("string")
    a = g.id("s")
    out = ["String %s = %s, sn = null; final String kc = \"k\" + 1 + 'c' + 2.0f + true + 3L; int i = 1; char c = 'x'; StringBuilder sb = new StringBuilder(\"b\");" % (a, g.lit("String")),
           show(g, "(kc == \"k1c2.0true3\")", "(kc == (\"k\" + i + \"c2.0true3\"))", "((\"k\" + i + \"c2.0true3\").intern() == kc)", "(\"a\" + null)"),
           "%s += i++ + i; %s += i + \"-\" + i++ + i; %s = c + 1 + %s + c + 1 + (char) (c + 1); %s" % (a, a, a, a, show(g, a, "i")), "%s = 1 + 2 + \"q\" + 1 + 2 + 'a' + ('a' + 1) + -0.0 + 1.0f + 100000000.0 + 1e-5f + sn + sb;" % a, show(g, a),
           "%s = \"\" + sb + sb.append(\"2\") + sb.append(\"3\"); %s" % (a, show(g, a)), "%s = %s + (%s = \"new\") + %s; %s" % (a, a, a, a, show(g, a)), "sn += sn; sn += 'c'; sn += 1 + 2; %s" % show(g, "sn"),
           "String[] ar = {\"p\", null}; ar[i = 0] += i + (ar[0] = \"z\") + i++; ar[i] += ar[0]; %s" % show(g, "ar[0]", "ar[1]", "i"), "char[] cs = {'h', 'i'}; %s = String.valueOf(cs) + cs.length + cs[1] + (cs[0] + cs[1]) + (char) cs[0]++ + cs[0]; %s" % (a, show(g, a)),
           "Object on = null; CharSequence sq = \"seq\"; %s" % show(g, "on", "(on + \"\" + sq)", "sq.length()", "((Object) 5 + \"y\")"),
           show(g, "\"%s\".compareTo(\"%s\")" % (g.ch(["a", "b", "abc"]), g.ch(["a", "b", "abd"])), "\"a,b,,\".split(\",\").length", "\"abc\".substring(%d)" % g.r.randint(0, 3), "\"\\u00e9\\ud83d\\ude00\".length()", "\"AaAa\".hashCode()", "'a' + 'b' + \"\"", "\"\" + 'a' + 'b'")]
    out += guarded(g, "\"abc\".substring(%d, %d);" % (g.r.randint(0, 5), g.r.randint(0, 5))) + guarded(g, "\"abc\".charAt(%d);" % g.r.randint(-1, 4))
    return [], out


def f_tostring_order(g):
    """an operand's toString in a concatenation runs when the operand is evaluated (JDK-8273914), and may throw"""
    g.f("tostring-order")
    n = g.id("Ts")
    d = ["  static class %s { int c; public String toString() { tr(\"ts\" + c); if (c == %d) throw new X(c); return \"<\" + c++ + \">\"; } }" % (n, g.r.randint(2, 5))]
    return d, guarded(g, "%s a = new %s(), b = new %s();" % (n, n, n), show(g, "a + a.c + a + b", "a.c"), "String q = \"\" + a + (a.c = 0) + a + (b.c = 9) + b; %s" % show(g, "q"), "q += a + (q = \"r\") + b; %s" % show(g, "q"), "for (int i = 0; i < 6; i++) q = a + \"\"; ") + [show(g, "s_i")]


def f_collections(g):
    """for-each over lists, maps and an Iterable of its own; the iterated variable assigned; an exception from the iterator"""
    g.f("collections")
    n = g.id("It")
    d = ["  static class %s implements Iterable<Integer> { final int n; %s(int n) { this.n = n; } public Iterator<Integer> iterator() { tr(\"it\"); return new Iterator<>() { int i = 0; public boolean hasNext() { tr(\"h\"); return i < n; } public Integer next() { tr(\"n\"); if (i == 3) throw new X(i); return i++ == 1 ? null : i; } }; } }" % (n, n)]
    out = ["List<Integer> l = new ArrayList<>(List.of(%s)); int sum = 0;" % ", ".join(str(g.r.randint(-200, 200)) for _ in range(4)), "for (Integer x : l) { sum += x; l = new ArrayList<>(); }", show(g, "sum", "l.size()"),
           "for (int k = 0; k < 5; k++) l.add(k * k); l.remove(1); l.remove(Integer.valueOf(16)); %s" % show(g, "l"), "for (Iterator<Integer> it = l.iterator(); it.hasNext();) if (it.next() % 2 == 0) it.remove(); " + show(g, "l")]
    out += guarded(g, "for (int x : new %s(%d)) sum += x;" % (n, g.r.randint(0, 5))) + guarded(g, "for (Integer x : new %s(%d)) { if (x == null) continue; if (x > 2) break; sum += x; }" % (n, g.r.randint(0, 5)))
    out += guarded(g, "for (Integer x : l) l.add(x);") + ["Map<String, List<Integer>> m = new HashMap<>(); for (int i = 0; i < 7; i++) m.computeIfAbsent(\"k\" + i % 3, q -> new ArrayList<>()).add(i);", show(g, "new TreeMap<>(m)", "sum"),
                                                          "int[] arr = {1, 2, 3}; int t = 0; for (int x : arr) { arr[2] = 10; if (x == 2) arr = null; t += x; }", show(g, "t")]
    return d, out


def f_arrays(g):
    """array creation: the dimensions' order, a negative one, defaults, initializers, clone, arrays of arrays shared"""
    g.f("array-create")
    out = guarded(g, "int i = 1; int[][][] a = new int[i++][i++][]; %s" % show(g, "a.length", "a[0].length", "a[0][1]", "i"), "long[][] b = new long[t_i(%d, 2)][t_i(%d, %d)]; b[1][0]++; %s" % (g.k(), g.k(), g.ch([1, 2, 0, -1]), show(g, "b[0][0]", "b[1][0]")))
    out += guarded(g, "int[][] z = new int[0][-5];" if g.p(.5) else "int[][] z = new int[t_i(%d, -2)][t_i(%d, -3)];" % (g.k(), g.k()), "p(\"made\");")
    out += guarded(g, "int[][] a = {{1, 2}, {3}}, c = a.clone(); c[0][1] = 9; c[1] = new int[] {7, 8}; %s" % show(g, "a[0][1]", "a[1].length", "c[1][1]", "(a[0] == c[0])"), "int[] d = a[0].clone(); d[0] = 5; %s" % show(g, "a[0][0]", "d[0]"),
                   "boolean[] zs = new boolean[2]; char[] cs = new char[1]; String[] ss = new String[2]; double[] ds = new double[1]; %s" % show(g, "zs[1]", "(int) cs[0]", "ss[1]", "ds[0]"),
                   "int k = 0; int[] e = {k++, k++, k += 5, k}; %s" % show(g, "Arrays.toString(e)"), "char[] f = {'a', 98, (char) (cs[0] + 'c')}; byte[] h = {1, -1, 'c'}; %s" % show(g, "String.valueOf(f)", "h[2]"),
                   "Object o = a; %s" % show(g, "(o instanceof int[][])", "(o instanceof Object[])", "((Object[]) o).length", "o.getClass().getSimpleName()"), "a[1][1]++;")
    return [], out


def f_resources(g):
    """try-with-resources: closing order, suppressed exceptions, a null resource, a body that returns"""
    g.f("resources")
    n = g.id("rs")
    d = ["  static int %s(int k, boolean a, boolean b) {" % n, "    try (R x = new R(1, a); R y = k == 2 ? null : new R(2, b); R z = k == 3 ? nr() : null) {", "      tr(\"body\"); if (k == 0) return 5; if (k == 1) throw new X(7); x.close();",
         "    } catch (Y e) { p(\"%d \" + why(e)); return -1; } finally { tr(\"fin\"); }" % g.k(), "    return 1;", "  }"]
    if "nr(" not in g.shared:
        d.append("  static R nr() { throw new X(33); }")
        g.shared.append("nr(")
    out = []
    for k in range(4):
        out += guarded(g, show(g, "%s(%d, %s, %s)" % (n, k, g.lit("boolean"), g.lit("boolean"))))
    return d, out


def f_ternaries(g):
    """a conditional's type: a constant that fits, binary promotion, boxes, null (JLS 15.25)"""
    g.f("conditional-type")
    es = ["s_z ? 1 : 'a'", "s_z ? 'b' : 1", "s_z ? 100000 : 'a'", "s_z ? s_i : 'a'", "s_z ? s_b : 'a'", "s_z ? s_b : 5", "s_z ? (short) 3 : s_b", "s_z ? 1 : 2L", "s_z ? 1 : 2f", "s_z ? null : 'a'", "s_z ? s_I : s_C", "s_z ? s_I : s_L", "s_z ? (Object) 1 : \"s\"", "s_z ? 1 : \"s\"", "s_z ? 'a' : s_C", "s_z ? s_D : 1",
          "s_z ? s_c : (byte) 1", "true ? 65 : s_c", "false ? 1.0 : 'c'", "s_z ? s_s : s_c", "switch (s_i & 1) { case 0 -> 1; default -> 'c'; }", "switch (s_i & 1) { case 0 -> 1; default -> 2.5; }", "s_z ? s_l : s_f"]
    out = []
    for z in ("true", "false"):
        out.append("s_z = %s; s_I = %d; s_C = 'k';" % (z, g.r.randint(0, 200)))
        for e in g.r.sample(es, 7):
            out.append("try { p(\"%d \" + (%s)); } catch (NullPointerException e) { p(\"npe\"); }" % (g.k(), e))
    return [], out


def f_constants(g):
    """constant variables: folding, a switch's labels, narrowing, a constant of another class"""
    g.f("constants")
    n = g.id("Kn")
    a, b = g.r.randint(1, 60), g.r.randint(1, 9)
    d = ["  static class %s { static { tr(\"never\"); } static final int A = %d, B = A * %d + 'a'; static final String S = \"s\" + A + (char) B + (B > 100 ? 1.5f : -1); static final byte Y = (byte) (A << 7); static final long L = 1L << A, M = ~L >>> %d; static final double D = 1 / 3.0 * A %% 0.7; static final char C = 'a' + 1; static final boolean T = A / %d > 3 ^ B %% 2 == 0; static final float F = (float) D; }" % (n, a, b, g.r.randint(0, 90), b)]
    out = [show(g, *["%s.%s" % (n, x) for x in "ABSYLMDCTF"]), "final byte lb = 10; final int li = lb * 3; byte nb = li; final char lc = li + 'A'; switch (s_i & 63) { case li: case lb: p(\"l\"); break; case %s.A + 64: p(\"A\"); }" % n, show(g, "nb", "lc", "(\"s\" + lc == \"s\" + lc)", "(5 & 6 | 1 << 33)", "(-7 / 2)", "(-7 %% 3)".replace("%%", "%"), "(-7 >> 1)", "(-7 >>> 28)", "(1 << -1)", "(5L >>> 65)", "('a' * 2)", "(char) ('a' + 1)", "(byte) 200", "(0.1f + 0.2f)", "(0.1f == 0.1)", "(Integer.MIN_VALUE / -1)", "(Long.MIN_VALUE % -1)", "Math.abs(Integer.MIN_VALUE)")]
    out += ["int m1 = Integer.MIN_VALUE, n1 = -1; long m2 = Long.MIN_VALUE; %s" % show(g, "(m1 / n1)", "(m1 % n1)", "(m2 / n1)", "(m2 % n1)", "-m1", "(m1 - 1)", "(-7 / (n1 * -2))", "(-7 % (n1 * -3))", "(7 % (n1 * 3))", "(m1 >> 33)", "(m1 >>> n1)", "(m2 >>> 65)", "(1 << n1)")]
    return d, out


FAMILIES = [v for k, v in sorted(globals().items()) if k.startswith("f_")]
# The families whose programs leave a thread alive on purpose past their main, a daemon java 26 ends with the JVM (none: gen.py's
# programs start no thread). gen.py marks such a program with a file "leaves" beside its Main.java; judge.py takes a thread left
# over past the class road's wait ("left over: THREAD, of OWNER") as its own class only in a program so marked, a fault in any
# other (a real hang would hide in the class: main's bound on jvm-load-checks-1224's item 5).
LEAVES = set()
