package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndClassInit --families class_init 145: a random program (doc/core/SPEC.md §24.29), its answers in FxRndClassInit.out. */
@SuppressWarnings("all")
public class FxRndClassInit {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Stop extends Error { }
  static int fuel = 500;
  static int line = 0;
  static StringBuilder trace = new StringBuilder();
  static void tick() { if (--fuel < 0) throw new Stop(); }
  static void tr(String s) { if (trace.length() < 200) trace.append(s).append(' '); }
  static StringBuilder out = new StringBuilder();
  static void p(String s) { if (line++ < 60) out.append(s.replace('\n', '/')).append("; "); }
  static String why(Throwable e) {
    String c = e.getClass().getSimpleName();
    for (Throwable x : e.getSuppressed()) c += " suppressed " + why(x);
    if (e instanceof NullPointerException || e instanceof ClassCastException || e instanceof LinkageError) return c;
    return c + " " + e.getMessage();
  }
  static byte k_b(int n, byte v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static short k_s(int n, short v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static char k_c(int n, char v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int in(String s, int v) { tr(s); return v; }
  interface Ci1 { int F = in("ICi1", 18); int K = 18; default void dm() { } }
  interface Ci2 { int F = in("JCi2", 4); }
  static class Ci3 implements Ci1 { static int a = in("P", 1); static final int K = 18; static final int NK = in("PK", 2); static final Integer BK = 18; int z = in("pz", 3); Ci3() { tr("P()"); v(); } void v() { tr("pv"); } static void st() { tr("st"); } }
  static class Ci4 extends Ci3 implements Ci2 { static int b = in("Q", a + 1); int q = in("qz", 7); { tr("q{" + q); } Ci4(int k) { tr("Q" + k + q); } void v() { tr("qv" + q); } static { b += 18; tr("Qs" + b); } }
  static class Ci5 { static int ok = 5; static int bad = in("bad", 1) / (ok - 5); static int never = in("never", 1); Ci5() { tr("no"); } static int sm() { return ok; } }
  static class Ci6 { static Ci6 me = new Ci6(); static int c1; static int c2 = 4; int snap; Ci6() { c1++; c2++; snap = c2; } }
  static void test0() {
    try { p("" + Ci1.K); } catch (Throwable t) { p("7 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { Ci3 y = new Ci4(1); y.v(); } catch (Throwable t) { p("8 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { Ci4.st(); } catch (Throwable t) { p("9 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { Ci3 x = null; x.st(); } catch (Throwable t) { p("10 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { in("left", 1); Ci4.b += Ci2.F; } catch (Throwable t) { p("11 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { p("" + Ci4.a); } catch (Throwable t) { p("12 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { p("" + Ci3.BK); } catch (Throwable t) { p("13 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { Ci4.b = in("rhs", 9); } catch (Throwable t) { p("14 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { new Ci5(); } catch (Throwable t) { p("15 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
    try { p("" + Ci5.ok); } catch (Throwable t) { p("16 " + why(t) + (t instanceof ExceptionInInitializerError ? why(t.getCause()) : "")); }
    tr("|");
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
