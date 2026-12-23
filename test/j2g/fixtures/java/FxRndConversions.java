package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndConversions --families conversions 145: a random program (doc/core/SPEC.md §24.29), its answers in FxRndConversions.out. */
@SuppressWarnings("all")
public class FxRndConversions {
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
  static double s_d = 0.1;
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static void test0() {
    { byte v1 = (byte) (-1); p("2 " + (byte) v1 + " " + (short) v1 + " " + (int) (char) v1 + " " + (int) v1 + " " + (long) v1 + " " + (float) v1 + " " + (double) v1); }
    { double v3 = Double.MAX_VALUE; p("4 " + (byte) v3 + " " + (short) v3 + " " + (int) (char) v3 + " " + (int) v3 + " " + (long) v3 + " " + (float) v3 + " " + (double) v3); }
    { double v5 = (-684510.60072); p("6 " + (byte) v5 + " " + (short) v5 + " " + (int) (char) v5 + " " + (int) v5 + " " + (long) v5 + " " + (float) v5 + " " + (double) v5); }
    { long v7 = 9L; p("8 " + (byte) v7 + " " + (short) v7 + " " + (int) (char) v7 + " " + (int) v7 + " " + (long) v7 + " " + (float) v7 + " " + (double) v7); }
    double d9 = (-370458.40737); float e10 = 829.469f;
    p("11 " + d9 % 0.1 + " " + (e10 + 0.1f) + " " + (float) d9 + " " + (int) e10 + " " + (long) (d9 * 1e10) + " " + (char) 66 + " " + (d9 == d9) + " " + (e10 != e10) + " " + (d9 < e10) + " " + -d9 + " " + (d9 - d9));
    p("12 " + (int) Float.NaN + " " + (long) Double.POSITIVE_INFINITY + " " + (byte) 300.7 + " " + (char) -1.5 + 0 + " " + (short) 1e10 + " " + 1 / 3f + " " + 2 / 3.0 + " " + 100f / 3 + " " + 1e7 + " " + 1.0E-3 + " " + 123456789f + " " + 0x1p-1074 + " " + (double) 0.1f + " " + 1e21f + " " + (0.1 + 0.2) + " " + Float.floatToIntBits(e10) + " " + Double.doubleToLongBits(d9));
    char w0 = (char) s_d;
    byte w1 = (byte) w0;
    short w2 = (short) w1;
    float w3 = (float) w2;
    int w4 = (int) w3;
    p("13 " + (int) w0 + " " + w1 + " " + w2 + " " + w3 + " " + w4);
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_d);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
