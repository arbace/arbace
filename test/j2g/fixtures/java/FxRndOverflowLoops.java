package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndOverflowLoops --families overflow_loops 288: a random program (doc/core/SPEC.md §24.29), its answers in FxRndOverflowLoops.out. */
@SuppressWarnings("all")
public class FxRndOverflowLoops {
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
  static void test0() {
    short x1 = (short) (-14);
    for (int i2 = 0; i2 < 170; i2++) {
      x1 *= i2 | 1;
      x1 *= i2 | 1;
    }
    p("3 " + x1);
    float x4 = 3.0e10f;
    for (int i5 = 0; i5 < 418; i5++) {
      x4 += 75065;
      x4 -= i5 / 3;
    }
    p("6 " + x4);
    int u7 = Integer.MAX_VALUE - 3, u8 = 0; do { u8++; } while (++u7 > 0); p("9 " + u7 + " " + u8);
    byte bb = 120; int cc = 0; while (bb++ > 0) cc += bb; p("10 " + bb + " " + cc);
    char ch = 0; ch--; ch += 2; ch -= 5; short sh = (short) ch; p("11 " + (int) ch + " " + sh + " " + (sh >>> 4) + " " + (ch >>> 4) + " " + (byte) ch);
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
