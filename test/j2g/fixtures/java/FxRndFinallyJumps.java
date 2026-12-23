package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndFinallyJumps --families finally_jumps 15: a random program (doc/core/SPEC.md §24.29), its answers in FxRndFinallyJumps.out. */
@SuppressWarnings("all")
public class FxRndFinallyJumps {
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
  static int fj6(int n) {
    int t5 = n;
    L1: for (int i3 = 0; i3 < 3; i3++) {
      tick();
      try {
        M2: for (int j4 = 0; j4 < 4; j4++, t5 += i3) {
          tick();
          try {
            if ((i3 + t5) % 3 == 0) continue L1;
            try { if ((i3 + t5) % 4 == 2) break; } finally { t5 += i3;  }
            if ((i3 + j4) % 3 == 0) continue;
          } catch (X x) { tr("x" + x.k); if ((i3 + j4) % 4 == 0) continue; } finally {
            j4++; 
          }
          t5 += 10;
        }
      } finally {
        { int j4 = -1; j4++; if ((i3 + t5) % 4 == 2) continue L1; }
      }
      t5 += 100;
    }
    return t5;
  }
  static void test0() {
    try {
      p("10 " + fj6(0));
    } catch (RuntimeException x11) { p("12 " + why(x11)); }
    try {
      p("13 " + fj6(1));
    } catch (RuntimeException x14) { p("15 " + why(x14)); }
    try {
      p("16 " + fj6(2));
    } catch (RuntimeException x17) { p("18 " + why(x17)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
