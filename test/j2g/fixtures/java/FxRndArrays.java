package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndArrays --families arrays 112: a random program (doc/core/SPEC.md §24.29), its answers in FxRndArrays.out. */
@SuppressWarnings("all")
public class FxRndArrays {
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
  static int t_i(int n, int v) { tr("" + n); return v; }
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static void test0() {
    try {
      int i = 1; int[][][] a = new int[i++][i++][]; p("1 " + a.length + " " + a[0].length + " " + a[0][1] + " " + i);
      long[][] b = new long[t_i(2, 2)][t_i(3, -1)]; b[1][0]++; p("4 " + b[0][0] + " " + b[1][0]);
    } catch (RuntimeException x5) { p("6 " + why(x5)); }
    try {
      int[][] z = new int[0][-5];
      p("made");
    } catch (RuntimeException x7) { p("8 " + why(x7)); }
    try {
      int[][] a = {{1, 2}, {3}}, c = a.clone(); c[0][1] = 9; c[1] = new int[] {7, 8}; p("9 " + a[0][1] + " " + a[1].length + " " + c[1][1] + " " + (a[0] == c[0]));
      int[] d = a[0].clone(); d[0] = 5; p("10 " + a[0][0] + " " + d[0]);
      boolean[] zs = new boolean[2]; char[] cs = new char[1]; String[] ss = new String[2]; double[] ds = new double[1]; p("11 " + zs[1] + " " + (int) cs[0] + " " + ss[1] + " " + ds[0]);
      int k = 0; int[] e = {k++, k++, k += 5, k}; p("12 " + str(e));
      char[] f = {'a', 98, (char) (cs[0] + 'c')}; byte[] h = {1, -1, 'c'}; p("13 " + String.valueOf(f) + " " + h[2]);
      Object o = a; p("14 " + (o instanceof int[][]) + " " + (o instanceof Object[]) + " " + ((Object[]) o).length + " " + o.getClass().getSimpleName());
      a[1][1]++;
    } catch (RuntimeException x15) { p("16 " + why(x15)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(byte[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(char[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(long[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(double[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(boolean[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(String[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(Object[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
