package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndAssignOrder --families assign_order 98: a random program (doc/core/SPEC.md §24.29), its answers in FxRndAssignOrder.out. */
@SuppressWarnings("all")
public class FxRndAssignOrder {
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
  static int t_i(int n, int v) { tr("" + n); return v; }
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static void test0() {
    int[] a1 = {0, (-1304455133), 32, 128}, b3 = {1670864918, 128, (-7), 2};
    int i2 = 0;
    try {
      i2 <<= i2 = 1;
    } catch (RuntimeException x6) { p("7 " + why(x6)); }
    p("8 " + i2 + " " + str(a1) + " " + (a1 == b3));
    try {
      a1[i2 & 3] %= (i2 = 1) + 1;
    } catch (RuntimeException x11) { p("12 " + why(x11)); }
    p("13 " + i2 + " " + str(a1) + " " + (a1 == b3));
    try {
      a1[i2] += i2 = 0;
    } catch (RuntimeException x16) { p("17 " + why(x16)); }
    p("18 " + i2 + " " + str(a1) + " " + (a1 == b3));
    try {
      a1[t_i(19, 1)] = (int) t_i(20, i2++);
    } catch (RuntimeException x21) { p("22 " + why(x21)); }
    p("23 " + i2 + " " + str(a1) + " " + (a1 == b3));
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
