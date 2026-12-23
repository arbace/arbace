package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndEnums --families enums 282: a random program (doc/core/SPEC.md §24.29), its answers in FxRndEnums.out. */
@SuppressWarnings("all")
public class FxRndEnums {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Stop extends Error { }
  interface Fii { int ap(int v); }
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
  static int s_i = 2;
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  interface IEn1 { int op(int a); default int tw(int a) { return op(op(a)); } }
  enum En1 implements IEn1 {
    K0(127), K1(32) { public int op(int a) { return a - v; } }, K2(2147483647);
    static int cnt = 7; static final int KON = 9;
    static { for (En1 e : values()) cnt += e.v; tr("clinit" + cnt); }
    final int v; int w = KON;
    En1(int v) { this.v = v + ordinal(); }
    public int op(int a) { return a - v; }
    En1 next() { return values()[(ordinal() + 1) % values().length]; }
  }
  static void test0() {
    try {
      p("" + En1.KON);
      for (En1 e : En1.values()) {
        p("5 " + e + e.op(((Fii) q4 -> { tick(); return s_i; }).ap(((int) (switch (3 & 3) { case 0 -> 1000003; case 1 -> s_i; default -> s_i; })))) + " " + e.tw(3) + e.next() + e.w + e.compareTo(En1.K1) + e.getDeclaringClass().getSimpleName());
        switch (e) {
          case K2: p("2 is K2"); break;
          case K0: p("3 is K0"); break;
        }
      }
      p("7 " + switch (En1.K1) { case K0 -> { tr("y"); yield 1; } case K1 -> 'c'; default -> 2.5f; });
      En1.valueOf("K9");
    } catch (RuntimeException x8) { p("9 " + why(x8)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_i);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
