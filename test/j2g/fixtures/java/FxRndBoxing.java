package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndBoxing --families boxing 144: a random program (doc/core/SPEC.md §24.29), its answers in FxRndBoxing.out. */
@SuppressWarnings("all")
public class FxRndBoxing {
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
  static boolean s_z = false;
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static Integer s_I = 2;
  static void test0() {
    Integer a = -129, b = -129; int c = -129; Long l = (long) -129, m = (long) -129; Short s = (short) -129; Byte y = (byte) 127; Character h = (char) 127, h2 = (char) 127; Object o;
    p("1 " + a.equals(b) + " " + a.equals(c) + " " + l.equals(a) + " " + l.equals((long) c) + " " + s.equals(c) + " " + (a == c) + " " + (l == c) + " " + (a <= b && a >= b) + " " + new Object[] {a}[0].equals(-129));
    o = s_z ? a : l; p("2 " + o + " " + o.getClass().getSimpleName());
    o = s_z ? a : (Object) l; p("3 " + o.getClass().getSimpleName());
    o = s_z ? a : 'x'; p("4 " + o + " " + o.getClass().getSimpleName());
    o = s_z ? 1 : 2.0; p("5 " + o);
    a++; ++b; a += b--; h++; y = (byte) (y + 1); s_I = a++ + ++a; p("6 " + a + " " + b + " " + (int) h + " " + y + " " + s_I);
    Integer[] ia = {1, 2, 3}; int i = 0; ia[i++]++; ia[i++] += i; ia[i] = ia[0]--; p("7 " + ia[0] + " " + ia[1] + " " + ia[2] + " " + i);
    try {
      Integer nn = null; long q = s_z ? nn : 5L; p("q" + q);
    } catch (RuntimeException x8) { p("9 " + why(x8)); }
    try {
      Integer nn = null; Object q = s_z ? nn : 5; p("q" + q);
    } catch (RuntimeException x10) { p("11 " + why(x10)); }
    try {
      Integer nn = null; Integer q = s_z ? nn : Integer.valueOf(5); p("q" + q);
    } catch (RuntimeException x12) { p("13 " + why(x12)); }
    try {
    } catch (RuntimeException x14) { p("15 " + why(x14)); }
    try {
      Long k = 4294967295L; k <<= 3; k ^= c; k >>>= a; p("16 " + k); Double e = 1.5; e /= 0; e %= 2; p("17 " + e + " " + e.equals(Double.NaN) + " " + (e == e.doubleValue())); Boolean t = s_z; t ^= true; t |= c > 3; p("18 " + t);
    } catch (RuntimeException x19) { p("20 " + why(x19)); }
    p("21 " + Double.valueOf(0.0).equals(-0.0) + " " + (0.0 == -0.0) + " " + Double.compare(0.0, -0.0) + " " + Float.valueOf(Float.NaN).equals(0f / 0f) + " " + Math.min(-0.0, 0.0) + " " + Math.max(-0.0f, 0.0f));
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_z + " " + s_I);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(Object[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(Integer[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
