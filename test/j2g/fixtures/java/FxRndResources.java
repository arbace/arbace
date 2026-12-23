package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndResources --families resources 65: a random program (doc/core/SPEC.md §24.29), its answers in FxRndResources.out. */
@SuppressWarnings("all")
public class FxRndResources {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Y extends X { Y(int k) { super(-k); } }
  static class Stop extends Error { }
  static class R implements AutoCloseable {
    final int k; final boolean z;
    R(int k, boolean z) { tr("r" + k); this.k = k; this.z = z; }
    public void close() { tr("c" + k); if (z) throw new Y(k); }
  }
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
  static int rs1(int k, boolean a, boolean b) {
    try (R x = new R(1, a); R y = k == 2 ? null : new R(2, b); R z = k == 3 ? nr() : null) {
      tr("body"); if (k == 0) return 5; if (k == 1) throw new X(7); x.close();
    } catch (Y e) { p("2 " + why(e)); return -1; } finally { tr("fin"); }
    return 1;
  }
  static R nr() { throw new X(33); }
  static void test0() {
    try {
      p("3 " + rs1(0, false, true));
    } catch (RuntimeException x4) { p("5 " + why(x4)); }
    try {
      p("6 " + rs1(1, false, true));
    } catch (RuntimeException x7) { p("8 " + why(x7)); }
    try {
      p("9 " + rs1(2, false, true));
    } catch (RuntimeException x10) { p("11 " + why(x10)); }
    try {
      p("12 " + rs1(3, true, false));
    } catch (RuntimeException x13) { p("14 " + why(x13)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
