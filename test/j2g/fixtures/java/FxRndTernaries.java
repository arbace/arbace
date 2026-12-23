package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndTernaries --families ternaries 129: a random program (doc/core/SPEC.md §24.29), its answers in FxRndTernaries.out. */
@SuppressWarnings("all")
public class FxRndTernaries {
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
  static byte s_b = (byte) 92;
  static byte k_b(int n, byte v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static short k_s(int n, short v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static char s_c = (char) 65535;
  static char k_c(int n, char v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static int s_i = 7;
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long s_l = 2147483648L;
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float s_f = 2147483647f;
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean s_z = true;
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static Integer s_I = 3;
  static Character s_C = (char) 65535;
  static void test0() {
    s_z = true; s_I = 141; s_C = 'k';
    try { p("1 " + (switch (s_i & 1) { case 0 -> 1; default -> 2.5; })); } catch (NullPointerException e) { p("npe"); }
    try { p("2 " + (s_z ? s_b : 'a')); } catch (NullPointerException e) { p("npe"); }
    try { p("3 " + (s_z ? 1 : "s")); } catch (NullPointerException e) { p("npe"); }
    try { p("4 " + (s_z ? 1 : 2f)); } catch (NullPointerException e) { p("npe"); }
    try { p("5 " + (s_z ? s_b : 5)); } catch (NullPointerException e) { p("npe"); }
    try { p("6 " + (s_z ? s_c : (byte) 1)); } catch (NullPointerException e) { p("npe"); }
    try { p("7 " + (s_z ? 'b' : 1)); } catch (NullPointerException e) { p("npe"); }
    s_z = false; s_I = 195; s_C = 'k';
    try { p("8 " + (s_z ? 1 : 'a')); } catch (NullPointerException e) { p("npe"); }
    try { p("9 " + (false ? 1.0 : 'c')); } catch (NullPointerException e) { p("npe"); }
    try { p("10 " + (s_z ? 100000 : 'a')); } catch (NullPointerException e) { p("npe"); }
    try { p("11 " + (s_z ? (Object) 1 : "s")); } catch (NullPointerException e) { p("npe"); }
    try { p("12 " + (s_z ? s_l : s_f)); } catch (NullPointerException e) { p("npe"); }
    try { p("13 " + (true ? 65 : s_c)); } catch (NullPointerException e) { p("npe"); }
    try { p("14 " + (s_z ? s_I : s_C)); } catch (NullPointerException e) { p("npe"); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    p("" + s_b + " " + (int) s_c + " " + s_i + " " + s_l + " " + s_f + " " + s_z + " " + s_I + " " + s_C);
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
