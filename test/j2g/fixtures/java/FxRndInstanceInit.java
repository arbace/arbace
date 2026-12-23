package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndInstanceInit --families instance_init 153: a random program (doc/core/SPEC.md §24.29), its answers in FxRndInstanceInit.out. */
@SuppressWarnings("all")
public class FxRndInstanceInit {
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
  static abstract class Ia1 { int n = 1; Ia1(int v) { tr("A" + v); n += v; init(v); } abstract void init(int v); int sup(String s) { tr(s + n); return n++; } int w0() { return n * 2; } }
  static class Ib2 extends Ia1 { int y; { y = sup("y"); } long l = (-1042054865L); String s = "s" + sup("s"); int w = this.w0() + 1; final int k = 1; int z = 5; int set; final String fs; { tr("{" + z + n + set); }
    Ib2() { this(7); tr("B()" + z); }
    Ib2(int v) { super(v++ + v); fs = "f" + v; tr("Bv" + v + z + set); }
    void init(int v) { set = 9; z = v; tr("init" + z + fs); } public String toString() { return fs + z + "," + set + "," + n; } }
  static void test0() {
    try {
      p("3 " + new Ib2());
      p("4 " + new Ib2(((short) 1 / ((char) 44313 | 1))));
      Ib2 q = new Ib2(3) { int z = 7; { tr("an" + z + super.z); } void init(int v) { tr("anon" + z); super.init(v + 1); } };
      p("5 " + q + " " + q.z + " " + ((Ib2) q).z);
    } catch (RuntimeException x6) { p("7 " + why(x6)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
