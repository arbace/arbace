package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndDefaults --families defaults 18: a random program (doc/core/SPEC.md §24.29), its answers in FxRndDefaults.out. */
@SuppressWarnings("all")
public class FxRndDefaults {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Stop extends Error { }
  static int fuel = 500;
  static int line = 0;
  static StringBuilder trace = new StringBuilder();
  static void tick() { if (--fuel < 0) throw new Stop(); }
  static void tr(String s) { if (trace.length() < 200) trace.append(s).append(' '); }
  static StringBuilder out = new StringBuilder();
  static void p(String s) { if (line++ < 60) out.append(s.replace('\n', '/')).append("; "); }
  static int h(String s) { return s == null ? -1 : s.hashCode(); }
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
  interface Df1 { default String m() { return "a" + h(1); } private String h(int i) { return i + k(); } default String k() { return "ka"; } static String s() { return "sa"; } }
  interface Df2 extends Df1 { default String m() { return "b" + Df1.super.m(); } }
  interface Df3 extends Df1 {  }
  static class Df4 { public String m() { return "class"; } public String k() { return "kk"; } }
  static class Df5 implements Df2, Df1 { public String m() { return "d" + Df2.super.m() + Df1.s(); } public String k() { return "kd" + Df2.super.k(); } }
  static class Df6 extends Df4 implements Df2, Df3 {  }
  static void test0() {
    try {
      Df1 a = new Df5(), b = new Df6(), c = new Df2() {}; Df4 e = new Df6();
      p("7 " + a.m() + " " + b.m() + " " + c.m() + " " + e.m() + " " + a.k() + " " + b.k() + " " + Df1.s());
    } catch (RuntimeException x8) { p("9 " + why(x8)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
