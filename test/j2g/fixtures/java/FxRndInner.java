package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndInner --families inner 93: a random program (doc/core/SPEC.md §24.29), its answers in FxRndInner.out. */
@SuppressWarnings("all")
public class FxRndInner {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Y extends X { Y(int k) { super(-k); } }
  static class Stop extends Error { }
  interface D0 { default String q() { return "D0"; } }
  interface Fid { double ap(int v); }
  static int fuel = 500;
  static int line = 0;
  static StringBuilder trace = new StringBuilder();
  static void tick() { if (--fuel < 0) throw new Stop(); }
  static void tr(String s) { if (trace.length() < 200) trace.append(s).append(' '); }
  static StringBuilder out = new StringBuilder();
  static void p(String s) { if (line++ < 60) out.append(s.replace('\n', '/')).append("; "); }
  static String cut(String s) { return s != null && s.length() > 40 ? s.substring(0, 12) + s.hashCode() : s; }
  static int h(String s) { return s == null ? -1 : s.hashCode(); }
  static String why(Throwable e) {
    String c = e.getClass().getSimpleName();
    for (Throwable x : e.getSuppressed()) c += " suppressed " + why(x);
    if (e instanceof NullPointerException || e instanceof ClassCastException || e instanceof LinkageError) return c;
    return c + " " + e.getMessage();
  }
  static C0 ob(int n, C0 v) { tr("o" + n); return v; }
  static byte s_b = (byte) (-2);
  static byte[] a_b = {(byte) (-2), (byte) 0, (byte) (-23), (byte) (-1)};
  static byte k_b(int n, byte v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static short s_s = (short) (-3);
  static short k_s(int n, short v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static char s_c = (char) 350;
  static char k_c(int n, char v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int s_i = 1607589910;
  static int[] a_i = {(-7), (-12), 255, 127};
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long s_l = 64L;
  static long[] a_l = {1000000007L, 11L, (-2146960866L), (-165663869L)};
  static long t_l(int n, long v) { tr("" + n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float s_f = 2147483647f;
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double s_d = Double.NEGATIVE_INFINITY;
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static String t_t(int n, String v) { tr("" + n); return v; }
  static C0 mk(int k, int v) {
    try { return k == 0 ? new C0(v) : k == 1 ? new C1(v) : new C2(v); } catch (Throwable e) { tr(why(e)); return null; }
  }
  static C0 s_o = mk(0, (-18));
  static C0 s_p = mk(1, (-11789923));
  static class C0 implements D0 {
    int x = (-6);
    long y = t_l(16, 1978946350L);
    byte w = (byte) 0;
    double g = (-1e-310);
    String n = "";
    { --ob(17, s_o).w; }
    { tr("C0{}"); }
    int oC0 = (((short) (-154204576)) - ((short) s_f));
    C0(int a) {
      super();
      tick();
      --a_i[(s_i += y) & 3];
      tr("C0" + m(1));
    }
    C0(int a, long b) {
      super();
      tick();
      --s_c;
    }
    int m(int a) {
      tick();
      if ((s_p != null)) throw new Y(18);
      a_b[(a -= w) & 3]++;
      return (((short) g) >> (++w));
    }
    public String q() { tick(); return cut("C0" + s_d); }
  }
  static class C1 extends C0 {
    int oC1 = s_o.m((a_i[s_i] >>= x));
    C1(int a) {
      this(a, (a_l[2 & 3] = s_l));
      tick();
      t_t(19, t_t(20, cut(n + 'A')));
      tr("C1" + m(1));
    }
    C1(int a, long b) {
      super((-152299141), ((long) h(String.valueOf((byte) 15))));
      tick();
      s_o = s_o;
    }
  }
  static class C2 extends C1 {
    { a_l[x & 3] >>= (y = Long.MIN_VALUE); }
    { tr("C2{}"); }
    int oC2 = (- -((byte) 15 >>> s_b));
    C2(int a) {
      super((-1188530740));
      tick();
      s_s = ((short) ((short) s_c));
      tr("C2" + m(1));
    }
    C2(int a, long b) {
      super((s_b % s_b), (b = (b = b)));
      tick();
      s_o = s_o;
    }
    public String q() { tick(); return cut("C2" + super.q() + ((Fid) q22 -> { tick(); return (s_l * g); }).ap((s_o.x++))); }
  }
  static class Ou1 {
    int v = 32; static int made;
    class In { int v = 0; int sum(int v) { made++; return v + this.v + Ou1.this.v; } class Deep { int all() { return v + Ou1.this.v++ + ++In.this.v; } } }
    class Sub extends In { int v = 3; int sum(int a) { return super.sum(a) * 2 + super.v + ((In) this).v; } }
    In mk() { tr("mk"); return new In(); }
    IntSupplier cnt(final int st) { int loc = st * 3; class Lo implements IntSupplier { int c = st; public int getAsInt() { c += loc; v += c; return c; } } return new Lo() { public int getAsInt() { return super.getAsInt() - 1; } }; }
  }
  static Ou1 ou(int n, Ou1 o) { tr("ou" + n); return o; }
  static class Ou1X extends Ou1.In { Ou1X(Ou1 o, int k) { o.super(); tr("X" + (k + v)); } }
  static int ki2(int n) { tr("!" + n); throw new Y(n); }
  static void test0() {
    try {
      Ou1 o = new Ou1(); Ou1.In a = o.new In(), b = o.new Sub(), c = ou(1, o).mk(); Ou1.In.Deep e = a.new Deep();
      p("2 " + a.sum(s_o.m(s_i)) + " " + b.sum(2) + " " + c.v + " " + e.all() + " " + e.all() + " " + o.v + " " + a.v + " " + Ou1.made);
      IntSupplier s1 = o.cnt(0), s2 = o.cnt(2); s1.getAsInt(); s2.getAsInt();
      p("3 " + s1.getAsInt() + " " + s2.getAsInt() + " " + o.v);
      p("4 " + new Ou1X(o, 5).sum(1));
    } catch (RuntimeException x5) { p("6 " + why(x5)); }
    try {
      Ou1 o = null; o.new In().sum(ki2(7));
    } catch (RuntimeException x8) { p("9 " + why(x8)); }
    try {
      new Ou1X(null, ki2(10));
    } catch (RuntimeException x11) { p("12 " + why(x11)); }
    try {
      ou(3, null).new Sub();
    } catch (RuntimeException x13) { p("14 " + why(x13)); }
    int[] cap = {4}; Runnable[] rs = new Runnable[3];
    for (int i = 0; i < 3; i++) { int h = i * i; rs[i] = new Runnable() { int own = h; public void run() { cap[0] += own++ + h; tr("run" + own); } }; }
    for (Runnable r : rs) { r.run(); r.run(); }
    p("15 " + cap[0]);
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_b + " " + s_s + " " + (int) s_c + " " + s_i + " " + s_l + " " + s_f + " " + s_d);
    p("" + str(a_b) + str(a_i) + str(a_l));
    p(s_o == null ? "-" : s_o.x + " " + s_o.y + " " + s_o.w + " " + s_o.g + " " + s_o.n);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(byte[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(long[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
