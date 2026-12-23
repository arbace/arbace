package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndConstants --families constants 96: a random program (doc/core/SPEC.md §24.29), its answers in FxRndConstants.out. */
@SuppressWarnings("all")
public class FxRndConstants {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Y extends X { Y(int k) { super(-k); } }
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
  static int s_i = 128;
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static class Kn1 { static { tr("never"); } static final int A = 48, B = A * 7 + 'a'; static final String S = "s" + A + (char) B + (B > 100 ? 1.5f : -1); static final byte Y = (byte) (A << 7); static final long L = 1L << A, M = ~L >>> 41; static final double D = 1 / 3.0 * A % 0.7; static final char C = 'a' + 1; static final boolean T = A / 7 > 3 ^ B % 2 == 0; static final float F = (float) D; }
  static void test0() {
    p("2 " + Kn1.A + " " + Kn1.B + " " + Kn1.S + " " + Kn1.Y + " " + Kn1.L + " " + Kn1.M + " " + Kn1.D + " " + Kn1.C + " " + Kn1.T + " " + Kn1.F);
    final byte lb = 10; final int li = lb * 3; byte nb = li; final char lc = li + 'A'; switch (s_i & 63) { case li: case lb: p("l"); break; case Kn1.A + 64: p("A"); }
    p("3 " + nb + " " + lc + " " + ("s" + lc == "s" + lc) + " " + (5 & 6 | 1 << 33) + " " + (-7 / 2) + " " + (-7 % 3) + " " + (-7 >> 1) + " " + (-7 >>> 28) + " " + (1 << -1) + " " + (5L >>> 65) + " " + ('a' * 2) + " " + (char) ('a' + 1) + " " + (byte) 200 + " " + (0.1f + 0.2f) + " " + (0.1f == 0.1) + " " + (Integer.MIN_VALUE / -1) + " " + (Long.MIN_VALUE % -1) + " " + Math.abs(Integer.MIN_VALUE));
    int m1 = Integer.MIN_VALUE, n1 = -1; long m2 = Long.MIN_VALUE; p("4 " + (m1 / n1) + " " + (m1 % n1) + " " + (m2 / n1) + " " + (m2 % n1) + " " + -m1 + " " + (m1 - 1) + " " + (-7 / (n1 * -2)) + " " + (-7 % (n1 * -3)) + " " + (7 % (n1 * 3)) + " " + (m1 >> 33) + " " + (m1 >>> n1) + " " + (m2 >>> 65) + " " + (1 << n1));
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_i);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
