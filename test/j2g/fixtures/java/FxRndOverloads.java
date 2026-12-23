package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndOverloads --families overloads 117: a random program (doc/core/SPEC.md §24.29), its answers in FxRndOverloads.out. */
@SuppressWarnings("all")
public class FxRndOverloads {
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
  static byte s_b = (byte) 1;
  static byte k_b(int n, byte v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static short k_s(int n, short v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static char s_c = 'A';
  static char k_c(int n, char v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean s_z = true;
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static Integer s_I = (-1);
  static String ov1(long... a) { return "long... "; }
  static String ov1(String a) { return "String "; }
  static String ov1(int... a) { return "int... "; }
  static String ov1(int a) { return "int "; }
  static String ov1(Object a) { return "Object "; }
  static String twoov1(int a, long b) { return "il" + a + b; }
  static String twoov1(long a, Integer b) { return "lI" + a + b; }
  static String twoov1(Object a, Object... b) { return "Ov" + a + b.length; }
  static String twoov1(double a, double b) { return "dd" + a + b; }
  static void test0() {
    String r = "";
    r += ov1(new int[2]);
    r += ov1(1.0);
    r += ov1(s_b += 1);
    r += ov1(1L);
    r += ov1(s_c++);
    r += ov1((byte) 1);
    r += ov1((Object) "s");
    r += ov1(Character.valueOf('c'));
    r += ov1(1f);
    r += ov1(true ? 1 : 2L);
    r += ov1(s_z ? null : 1);
    r += ov1('a');
    p(r); r = "";
    try { r += twoov1(1L, 2L) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1("a", 1, 2) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1("a", new Object[3]) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1(1, 2, 3) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1("a") + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1("a", new int[3]) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1(1, s_I) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    try { r += twoov1(1, 2L) + ";"; } catch (NullPointerException e) { r += "npe;"; }
    p(r);
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_b + " " + (int) s_c + " " + s_z + " " + s_I);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
