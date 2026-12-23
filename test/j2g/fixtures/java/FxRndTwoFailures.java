package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndTwoFailures --families two_failures 136: a random program (doc/core/SPEC.md §24.29), its answers in FxRndTwoFailures.out. */
@SuppressWarnings("all")
public class FxRndTwoFailures {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Y extends X { Y(int k) { super(-k); } }
  static class Stop extends Error { }
  interface D0 { default String q() { return "D0"; } }
  interface Fil { long ap(int v); }
  static int fuel = 500;
  static int line = 0;
  static StringBuilder trace = new StringBuilder();
  static void tick() { if (--fuel < 0) throw new Stop(); }
  static void tr(String s) { if (trace.length() < 200) trace.append(s).append(' '); }
  static StringBuilder out = new StringBuilder();
  static void p(String s) { if (line++ < 60) out.append(s.replace('\n', '/')).append("; "); }
  static String cut(String s) { return s != null && s.length() > 40 ? s.substring(0, 12) + s.hashCode() : s; }
  static String why(Throwable e) {
    String c = e.getClass().getSimpleName();
    for (Throwable x : e.getSuppressed()) c += " suppressed " + why(x);
    if (e instanceof NullPointerException || e instanceof ClassCastException || e instanceof LinkageError) return c;
    return c + " " + e.getMessage();
  }
  static byte s_b = (byte) (-128);
  static byte k_b(int n, byte v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static short s_s = (short) 0;
  static short k_s(int n, short v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static char s_c = (char) 33533;
  static char k_c(int n, char v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int s_i = (-17);
  static int[] a_i = {65535, (-1331223554), (-2147483648), (-7)};
  static int t_i(int n, int v) { tr("" + n); return v; }
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long s_l = 11L;
  static long t_l(int n, long v) { tr("" + n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float s_f = Float.MAX_VALUE;
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean s_z = false;
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static String[] a_t = {"\u00e9x", "null", "", "0"};
  static String t_t(int n, String v) { tr("" + n); return v; }
  static Integer s_I = 1;
  static Long s_L = 2L;
  static Character s_C = 'A';
  static C0 mk(int k, int v) {
    try { return k == 0 ? new C0(v) : k == 1 ? new C1(v) : new C2(v); } catch (Throwable e) { tr(why(e)); return null; }
  }
  static C0 s_o = mk(0, 3);
  static class C0 implements D0 {
    int x = 1;
    long y = t_l(27, Long.MIN_VALUE);
    byte w = (byte) (-128);
    double g = 4294967296.5;
    String n = "";
    { s_I = (s_I = Integer.valueOf(3)); }
    { tr("C0{}"); }
    int oC0 = k_i(28, ((int) Character.valueOf((char) 2557)));
    C0(int a) {
      super();
      tick();
      s_o.n = cut(cut(t_t(29, "Zq") + (s_z ? null : s_L) + (s_s & x)));
      tr("C0" + m(1));
    }
    C0(int a, long b) {
      super();
      tick();
      w += ((byte) w);
    }
    int m(int a) {
      tick();
      final Integer v30 = Integer.valueOf(s_i);
      return ((s_c % (s_c | 1)) >>> (s_c /= ((char) 49749 | 1)));
    }
    public String q() { tick(); return cut("C0" + ((s_z ? false : true) ? cut("" + n + s_c + Float.MIN_VALUE) : (n = cut(n)))); }
  }
  static class C1 extends C0 {
    int oC1 = (+t_i(31, x));
    C1(int a) {
      super(((int) Character.valueOf(s_c)));
      tick();
      s_c += (s_f % (byte) 65);
      tr("C1" + m(1));
    }
    C1(int a, long b) {
      super((a_i[257435822 & 3] -= (a + b)));
      tick();
      g *= ((int) s_C);
    }
    public String q() { tick(); return cut("C1" + super.q() + (a_i[x & 3] = s_o.m(x))); }
  }
  static class C2 extends C1 {
    { t_t(33, (a_t[x] += (y << w))); }
    { tr("C2{}"); }
    int oC2 = ((int) g);
    C2(int a) {
      this(a, ((Fil) q34 -> { tick(); return s_l; }).ap(s_o.m(a)));
      tick();
      s_C = Character.valueOf(((char) (char) 127));
      tr("C2" + m(1));
    }
    C2(int a, long b) {
      super(((int) (switch (a & 3) { case 2 -> a; case 3 -> s_i; case 1 -> 1; default -> (-9); })), t_l(35, (++b)));
      tick();
      s_b = s_b;
    }
    public String q() { tick(); return cut("C2" + super.q() + ((int) (s_l & 1L))); }
  }
  static int ki(int n) { tr("!" + n); throw new Y(n); }
  static void at(String s, int i, int j) { tr("at"); }
  static void test0() {
    int[] na = null; int[] ok = {1, 2, 3}; String ns = null; int zero = s_i & 0; C0 no = null; Object[] sa = new String[2]; int j = 0; long[][] ll = {null, {1, 2}};
    try {
      { ok[j = -1] = ok[j = 8]; }
    } catch (RuntimeException x1) { p("2 " + why(x1)); }
    p("3 " + j + " " + ok[0] + " " + ns);
    try {
      { ok[j = 7] = 1 / zero; }
    } catch (RuntimeException x4) { p("5 " + why(x4)); }
    p("6 " + j + " " + ok[0] + " " + ns);
    try {
      { no.x = ki(7); }
    } catch (RuntimeException x8) { p("9 " + why(x8)); }
    p("10 " + j + " " + ok[0] + " " + ns);
    try {
      { s_b /= (byte) zero; }
    } catch (RuntimeException x11) { p("12 " + why(x11)); }
    p("13 " + j + " " + ok[0] + " " + ns);
    try {
      if (j < 99) throw (RuntimeException) null;
    } catch (RuntimeException x14) { p("15 " + why(x14)); }
    p("16 " + j + " " + ok[0] + " " + ns);
    try {
      { ((int[]) (Object) ns)[j++] = 1 / zero; }
    } catch (RuntimeException x17) { p("18 " + why(x17)); }
    p("19 " + j + " " + ok[0] + " " + ns);
    try {
      { sa[j++] = Integer.valueOf(3); }
    } catch (RuntimeException x20) { p("21 " + why(x20)); }
    p("22 " + j + " " + ok[0] + " " + ns);
    try {
      { j = (1 / zero) << ki(23); }
    } catch (RuntimeException x24) { p("25 " + why(x24)); }
    p("26 " + j + " " + ok[0] + " " + ns);
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_b + " " + s_s + " " + (int) s_c + " " + s_i + " " + s_l + " " + s_f + " " + s_z + " " + s_I + " " + s_L + " " + s_C);
    p("" + str(a_i) + str(a_t));
    p(s_o == null ? "-" : s_o.x + " " + s_o.y + " " + s_o.w + " " + s_o.g + " " + s_o.n);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(long[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(String[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(Object[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
