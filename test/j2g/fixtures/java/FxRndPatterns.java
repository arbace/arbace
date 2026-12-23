package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndPatterns --families patterns 239: a random program (doc/core/SPEC.md §24.29), its answers in FxRndPatterns.out. */
@SuppressWarnings("all")
public class FxRndPatterns {
  static class X extends RuntimeException { final int k; X(int k) { super("x" + k); this.k = k; } }
  static class Stop extends Error { }
  enum E { A, B, C, D }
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
  static int s_i = (-1);
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long s_l = 1L;
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  sealed interface S1 permits S1A, S1B, S1C {}
  record S1A(int x, String t) implements S1 {}
  record S1B(S1 l, Object r) implements S1 {}
  static final class S1C implements S1 { long v = 65L; public String toString() { return "C" + v; } }
  static boolean gS1(int n, boolean b) { tr("g" + n); return b; }
  static String mS1(S1 o) {
    return switch (o) {
      case S1A(int x, String t) when gS1(2, x > 5) -> "1" + x + t;
      case S1A(var x, var t) when gS1(3, t == null || t.length() > 1) -> "2" + (x + 1);
      case S1B(S1A(int x, var u), Integer i) when gS1(4, x < i) -> "3" + x + i + u;
      case S1B(S1B(var a, var b), var c) -> "4" + a + b + c;
      case S1B(var a, String c) -> "5" + a + c.length();
      case S1B(S1C c, Character r) -> "6" + c.v + r;
      case S1C c when gS1(5, c.v > 5) -> "7" + c.v++;
      default -> "d" + o;
    };
  }
  static String nS1(Object o) {
    String r = "";
    switch (o) {
      case Integer i when i > 104: r += "I" + i; break;
      case Integer i: r += "i" + (i + 1);  break;
      case String q when q.isEmpty(): r += "E"; break;
      case Character c: r += (char) (c + 1); break;
      case int[] a when a.length > 1: r += a[1]; break;
      case E e when e.ordinal() > 1: r += e; break;
      case S1 z: r += mS1(z); break;
      default: r += "D";
    }
    if (o instanceof S1A(int x, String t) && x != 0 | t == null) r += x; else if (!(o instanceof String w)) r += "!"; else r += w.length();
    return r;
  }
  static void test0() {
    S1[] vs = {new S1A(((char) 127 + (byte) (-1)), null), new S1A(((int) s_l), "\t|"), new S1B(new S1A((s_i *= 9), "null"), 33), new S1B(new S1B(null, 'c'), (-624339.49101)), new S1B(null, "xyz"), new S1B(new S1C(), 5), new S1C(), null};
    for (S1 v : vs) {
      try {
        p("6 " + mS1(v));
      } catch (RuntimeException x7) { p("8 " + why(x7)); }
    }
    for (Object v : new Object[] {(-7), "BBBB", 'x', new int[] {1, 2}, new int[0], E.D, E.A, 3L, null, vs[0], vs[2]}) {
      try {
        p("9 " + nS1(v));
      } catch (RuntimeException x10) { p("11 " + why(x10)); }
    }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_i + " " + s_l);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(Object[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
