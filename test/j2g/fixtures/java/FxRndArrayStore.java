package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndArrayStore --families array_store 265: a random program (doc/core/SPEC.md §24.29), its answers in FxRndArrayStore.out. */
@SuppressWarnings("all")
public class FxRndArrayStore {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Stop extends Error { }
  interface D0 { default String q() { return "D0"; } }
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
  static byte s_b = (byte) (-16);
  static byte[] a_b = {(byte) (-19), (byte) 0, (byte) 127, (byte) 127};
  static byte k_b(int n, byte v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static short s_s = (short) 0;
  static short k_s(int n, short v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static char s_c = '0';
  static char t_c(int n, char v) { tr("" + n); return v; }
  static char k_c(int n, char v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int s_i = 128;
  static int t_i(int n, int v) { tr("" + n); return v; }
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long s_l = 4294967295L;
  static long t_l(int n, long v) { tr("" + n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float s_f = (-0.0f);
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double s_d = (-0.0);
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static Integer s_I = 0;
  static Long s_L = 2147483648L;
  static class C0 implements D0 {
    int x = (-7);
    long y = t_l(21, (-1355174227L));
    byte w = (byte) 111;
    double g = (-790624.3765);
    String n = "a";
    { FxRndArrayStore.s_c = t_c(22, (s_c--)); }
    { tr("C0{}"); }
    int oC0 = x;
    C0(int a) {
      super();
      tick();
      y |= ((byte) Double.NEGATIVE_INFINITY);
      tr("C0" + m(1));
    }
    C0(int a, long b) {
      super();
      tick();
      s_f += ((short) a);
    }
    int m(int a) {
      tick();
      --s_f;
      String v23 = cut("\t|" + 2L + a);
      return ((w >= y) ? (s_c | x) : ((short) 255 & s_c));
    }
    public String q() { tick(); return cut("C0" + s_d); }
  }
  static class C1 extends C0 {
    { s_I = Integer.valueOf((w >> 1376763661)); }
    { tr("C1{}"); }
    int oC1 = (x = t_i(24, (-14)));
    C1(int a) {
      super((s_s ^ ((char) a)));
      tick();
      --FxRndArrayStore.s_i;
      tr("C1" + m(1));
    }
    C1(int a, long b) {
      super((s_s - a), s_l);
      tick();
      s_f *= (a_b[s_i & 3] %= (s_c | 1));
    }
  }
  static class C2 extends C1 {
    int oC2 = x;
    C2(int a) {
      super((((Character) s_c) + 31));
      tick();
      s_L = ((Long) (--s_l));
      tr("C2" + m(1));
    }
    C2(int a, long b) {
      super((a + s_b), ((long) (s_i >>= s_l)));
      tick();
      a_b[s_i & 3] %= ((s_c / (w | 1)) | 1);
    }
  }
  static void test0() {
    line = -80;
    Object[][] all = {new String[3], new Integer[3], new Object[3], new Number[3], new CharSequence[3], new C0[3], new C1[3], new Object[3][], new String[3][2], new int[3][]};
    for (int i1 = 0; i1 < all.length; i1++) {
      try { all[i1][t_i(2, 1)] = "s"; p("3 " + i1 + " ok"); }
      catch (ArrayStoreException | ArrayIndexOutOfBoundsException e) { p("4 " + i1 + " " + why(e)); }
    }
    for (int i5 = 0; i5 < all.length; i5++) {
      try { all[i5][t_i(6, 0)] = 2.5; p("7 " + i5 + " ok"); }
      catch (ArrayStoreException | ArrayIndexOutOfBoundsException e) { p("8 " + i5 + " " + why(e)); }
    }
    for (int i9 = 0; i9 < all.length; i9++) {
      try { all[i9][t_i(10, 3)] = new int[2]; p("11 " + i9 + " ok"); }
      catch (ArrayStoreException | ArrayIndexOutOfBoundsException e) { p("12 " + i9 + " " + why(e)); }
    }
    for (int i13 = 0; i13 < all.length; i13++) {
      try { all[i13][t_i(14, 1)] = null; p("15 " + i13 + " ok"); }
      catch (ArrayStoreException | ArrayIndexOutOfBoundsException e) { p("16 " + i13 + " " + why(e)); }
    }
    for (int i17 = 0; i17 < all.length; i17++) {
      try { all[i17][t_i(18, 3)] = s_c; p("19 " + i17 + " ok"); }
      catch (ArrayStoreException | ArrayIndexOutOfBoundsException e) { p("20 " + i17 + " " + why(e)); }
    }
    Object[] cl = all[0].clone(); p(cl.getClass().getSimpleName() + (cl instanceof String[]) + (all[8] instanceof Object[]) + (cl.length));
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_b + " " + s_s + " " + (int) s_c + " " + s_i + " " + s_l + " " + s_f + " " + s_d + " " + s_I + " " + s_L);
    p("" + str(a_b));
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(byte[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(String[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(Object[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
