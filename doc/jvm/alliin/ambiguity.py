#!/usr/bin/env python3
# ambiguity.py -- which source distinctions survive into the class file?
#
#   ./test/ambiguity.py
#
# Compiles each pair of source forms twice with alliin.recompiler and sorts the
# pair into one of three classes:
#
#   IDENTICAL                 the class files agree in every byte javap -v
#                             reports. The distinction carried no information,
#                             so the decompiler cannot recover which form was
#                             written and must invent an answer.
#   code same, debug differs  javap -c -constants agrees but the debug tables do
#                             not. Recoverable only from -g builds, and inert on
#                             a -g:none corpus by construction.
#   code differs              the instructions differ, so the class file records
#                             which form was written and no guessing is needed.
#
# The first class is the ambiguity inventory: every entry is a question the
# decompiler answers by heuristic today and that a canonical dialect answers by
# not having two forms. doc/DIALECT.md is what this feeds.
#
# The probes are deliberately single-method and minimal, so a verdict is about
# the construct and not about its surroundings. A pair that fails to compile is
# reported rather than skipped -- a silent skip would shrink the inventory.
import os, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.environ.get("ALLIIN_TMP", os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), ".tmp")) + "/alliin-ambiguity"

ADD_EXPORTS = subprocess.run(
    ["sh", "-c", ". %s/make/conf/module-exports && echo $ADD_EXPORTS" % ROOT],
    capture_output=True, text=True).stdout.split()
JAVAR = ["java"] + ADD_EXPORTS + ["-p", ROOT + "/build/modules",
                                  "-m", "alliin.recompiler/recompiler.javac.Main"]

HEAD = """import java.util.*;
public class P {
    int fi; static int f; static int[] a = new int[4]; static boolean p, q;
    static final int NAMED = 2;
    static class Q { static final int QN = 2; }
    static void g(int x) {} static int h() { return 1; } static void v(int... xs) {}
    static void o(long x) {} static void str(String s) {}
"""

PROBES = [
    ("compound assignment on a static field", "static void m(){ f += 1; }",           "static void m(){ f = f + 1; }"),
    ("while vs for with no init or step",     "static void m(){ while(p) g(1); }",    "static void m(){ for(;p;) g(1); }"),
    ("de Morgan",                             "static void m(){ if(p||q) g(1); }",    "static void m(){ if(!(!p&&!q)) g(1); }"),
    ("redundant block",                       "static void m(){ { g(1); } }",         "static void m(){ g(1); }"),
    ("final on a local, computed init",       "static void m(){ final int i=h(); g(i); }", "static void m(){ int i=h(); g(i); }"),
    ("final on a local, constant init",        "static void m(){ final int i=5; g(i); }", "static void m(){ int i=5; g(i); }"),
    ("widening reference cast",               "static Object m(){ return (Object)\"x\"; }", "static Object m(){ return \"x\"; }"),
    ("named constant in a case label",        "static void m(int i){ switch(i){ case NAMED: g(1); } }",
                                              "static void m(int i){ switch(i){ case 2: g(1); } }"),
    ("named constant of another class, case label", "static void m(int i){ switch(i){ case Q.QN: g(1); } }",
                                              "static void m(int i){ switch(i){ case 2: g(1); } }"),
    ("named constant of another class, expression", "static void m(){ g(Q.QN); }", "static void m(){ g(2); }"),
    # A static import is the case real code uses and it does NOT behave like the
    # qualified form: `import static pk.Q.QN; ... case QN:` interns pk/Q, 439
    # bytes against 429, while `case Q.QN:` interns nothing. This harness
    # compiles one file, so the pair below cannot express it -- it is measured by
    # hand and recorded in doc/CANON.md. Left here as a marker so the gap in the
    # inventory is visible rather than forgotten.
    ("redundant parentheses",                 "static int m(int b,int c){ return f+b*c; }", "static int m(int b,int c){ return f+(b*c); }"),
    ("integer literal radix",                 "static void m(){ g(0x10); }",          "static void m(){ g(16); }"),
    ("char vs int literal",                   "static void m(){ g('a'); }",           "static void m(){ g(97); }"),
    ("array declarator position",             "static void m(){ int[] b = a; g(b[0]); }", "static void m(){ int b[] = a; g(b[0]); }"),
    ("qualified vs simple type name",         "static void m(){ java.lang.String x=\"q\"; str(x); }", "static void m(){ String x=\"q\"; str(x); }"),
    ("autoboxing vs explicit valueOf",        "static Object m(){ Integer x = 1; return x; }", "static Object m(){ Integer x = Integer.valueOf(1); return x; }"),
    ("varargs spread vs explicit array",      "static void m(){ v(1,2); }",           "static void m(){ v(new int[]{1,2}); }"),
    ("constant string concatenation",         "static void m(){ str(\"a\"+\"b\"); }", "static void m(){ str(\"ab\"); }"),
    ("widening integer literal",              "static void m(){ o(1); }",             "static void m(){ o(1L); }"),
    ("explicit this on a field",              "void m(){ this.fi = 1; }",             "void m(){ fi = 1; }"),
    ("qualified static call",                 "static void m(){ P.g(1); }",           "static void m(){ g(1); }"),
    ("empty else branch",                     "static void m(){ if(p) g(1); else {} }", "static void m(){ if(p) g(1); }"),
    ("for step vs update in the body",        "static void m(int n){ for(int i=0;i<n;i++) g(i); }",
                                              "static void m(int n){ int i=0; while(i<n){ g(i); i++; } }"),
    ("iinc vs the long form, on a local",     "static void m(int i){ i++; }",         "static void m(int i){ i = i + 1; }"),
    ("compound assignment on a local",        "static void m(int i){ i += 2; }",      "static void m(int i){ i = i + 2; }"),
    ("compound assignment on a field",        "void m(){ fi += 1; }",                 "void m(){ fi = fi + 1; }"),
    ("compound assignment on an array",       "static void m(int i){ a[i] += 1; }",   "static void m(int i){ a[i] = a[i] + 1; }"),
    ("branch orientation",                    "static void m(){ if(p) g(1); else g(2); }", "static void m(){ if(!p) g(2); else g(1); }"),
    ("ternary vs if/else",                    "static int m(){ return p?1:2; }",      "static int m(){ if(p) return 1; else return 2; }"),
    ("enhanced for over an array",            "static void m(){ for(int x : a) g(x); }",
                                              "static void m(){ int[] t=a; for(int i=0;i<t.length;i++){ int x=t[i]; g(x); } }"),
    ("do-while vs while(true) with a break",  "static void m(){ do g(1); while(p); }", "static void m(){ while(true){ g(1); if(!p) break; } }"),
    ("chained assignment",                    "static void m(){ int x,y; x = y = h(); g(x+y); }",
                                              "static void m(){ int x,y; y = h(); x = y; g(x+y); }"),
]


def build(src, d):
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    open(d + "/P.java", "w").write(HEAD + src + "\n}\n")
    return subprocess.run(JAVAR + ["-g", "-d", d, d + "/P.java"],
                          capture_output=True, text=True)


def javap(d, args):
    out = subprocess.run(["javap"] + args + ["-p", d + "/P.class"],
                         capture_output=True, text=True).stdout
    return "\n".join(l for l in out.splitlines()
                     if not l.startswith("Classfile")
                     and "SHA-256" not in l and "Last modified" not in l)


def main():
    if not os.path.isdir(ROOT + "/build/modules/alliin.recompiler"):
        sys.stderr.write("build/modules/alliin.recompiler missing - run make first\n")
        return 2
    rows = []
    for name, a, b in PROBES:
        ra, rb = build(a, WORK + "/A"), build(b, WORK + "/B")
        if ra.returncode or rb.returncode:
            rows.append((name, "BUILD FAIL"))
            continue
        same_all = javap(WORK + "/A", ["-v"]) == javap(WORK + "/B", ["-v"])
        same_code = javap(WORK + "/A", ["-c", "-constants"]) == javap(WORK + "/B", ["-c", "-constants"])
        rows.append((name, "IDENTICAL" if same_all else
                     ("code same, debug differs" if same_code else "code differs")))
    width = max(len(r[0]) for r in rows)
    for name, verdict in rows:
        print("%-*s  %s" % (width, name, verdict))
    counts = {}
    for _, v in rows:
        counts[v] = counts.get(v, 0) + 1
    print()
    for v in ("IDENTICAL", "code same, debug differs", "code differs", "BUILD FAIL"):
        if v in counts:
            print("%-24s %d" % (v, counts[v]))
    print("\nwork=%s" % WORK)
    return 0


if __name__ == "__main__":
    sys.exit(main())
