package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndFinallyValues --families finally_values 83: a random program (doc/core/SPEC.md §24.29), its answers in FxRndFinallyValues.out. */
@SuppressWarnings("all")
public class FxRndFinallyValues {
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
  static int s_i = 127;
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double s_d = Double.MIN_VALUE;
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean s_z = false;
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean f0() {
    tick();
    for (int i1 = 0; i1 < 3; i1++) {
      tick();
      s_d /= ((short) i1);
    }
    return ((false || s_z) ? (s_z = s_z) : (s_z && s_z));
  }
  static Integer fv2(int k, Integer v) {
    while (true) {
      try {
        try {
          if (k == 0) return v;
          if (k == 1) throw new X(k);
          if (k == 2) { v = 6; break; }
          if (k == 3) { k = 0; continue; }
          s_i = 1 / (k - 4);
          return v = 6;
        } finally { v++; tr("in" + v); if (k == 5) return v; }
      } catch (Y e) { v++; if (k < 9) throw e; } finally { v++; tr("out" + v); }
      k = 0;
    }
    v++;
    return v;
  }
  static String fv21(int k, String v) {
    while (true) {
      try {
        try {
          if (k == 0) return v;
          if (k == 1) throw new X(k);
          if (k == 2) { v = "BBBB"; break; }
          if (k == 3) { k = 0; continue; }
          s_i = 1 / (k - 4);
          return v = "BBBB";
        } finally { v += "+"; tr("in" + v);  }
      } catch (RuntimeException e) { v += "+";  } finally { v += "+"; tr("out" + v); }
      k = 0;
    }
    v += "+";
    return v;
  }
  static void test0() {
    try {
      p("3 " + fv2(0, 6));
    } catch (RuntimeException x4) { p("5 " + why(x4)); }
    try {
      p("6 " + fv2(1, 6));
    } catch (RuntimeException x7) { p("8 " + why(x7)); }
    try {
      p("9 " + fv2(2, 6));
    } catch (RuntimeException x10) { p("11 " + why(x10)); }
    try {
      p("12 " + fv2(3, 6));
    } catch (RuntimeException x13) { p("14 " + why(x13)); }
    try {
      p("15 " + fv2(4, 6));
    } catch (RuntimeException x16) { p("17 " + why(x16)); }
    try {
      p("18 " + fv2(5, 6));
    } catch (RuntimeException x19) { p("20 " + why(x19)); }
    try {
      p("22 " + fv21(0, "BBBB"));
    } catch (RuntimeException x23) { p("24 " + why(x23)); }
    try {
      p("25 " + fv21(1, "BBBB"));
    } catch (RuntimeException x26) { p("27 " + why(x26)); }
    try {
      p("28 " + fv21(2, "BBBB"));
    } catch (RuntimeException x29) { p("30 " + why(x29)); }
    try {
      p("31 " + fv21(3, "BBBB"));
    } catch (RuntimeException x32) { p("33 " + why(x32)); }
    try {
      p("34 " + fv21(4, "BBBB"));
    } catch (RuntimeException x35) { p("36 " + why(x35)); }
    try {
      p("37 " + fv21(5, "BBBB"));
    } catch (RuntimeException x38) { p("39 " + why(x38)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_i + " " + s_d + " " + s_z);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
