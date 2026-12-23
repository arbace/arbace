package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndRecords --families records 113: a random program (doc/core/SPEC.md §24.29), its answers in FxRndRecords.out. */
@SuppressWarnings("all")
public class FxRndRecords {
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
  static float s_f = Float.MIN_VALUE;
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  record Rec1(float c0, int[] c1) implements Comparable<Rec1> {
    static int made = 65535;
    Rec1 { made++;  tr("rec" + made); }
    static Rec1 none() { return new Rec1(Float.NaN, null); }
    public int compareTo(Rec1 o) { return hashCode() < o.hashCode() ? -1 : hashCode() == o.hashCode() ? 0 : 1; }
  }
  static void test0() {
    try {
      Rec1 a = Rec1.none(), b = Rec1.none(), c = new Rec1(((short) 14948 - s_f), null);
      p("2 " + a + " " + c + " " + c.c0());
      p("3 " + a.equals(b) + " " + a.equals(c) + " " + (a.hashCode() == b.hashCode()) + " " + a.compareTo(b) + " " + a.equals(null) + " " + Rec1.made);
      p("4 " + a.hashCode());
    } catch (RuntimeException x5) { p("6 " + why(x5)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_f);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
