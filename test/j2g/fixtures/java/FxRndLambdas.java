package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndLambdas --families lambdas 242: a random program (doc/core/SPEC.md §24.29), its answers in FxRndLambdas.out. */
@SuppressWarnings("all")
public class FxRndLambdas {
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
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static <A, B, C> Function<A, C> la1(Function<? super A, ? extends B> f, Function<? super B, ? extends C> h) { return a -> h.apply(f.apply(a)); }
  static int vala1(Object... os) { return os == null ? -1 : os.length; }
  static long widela1(long a, double b) { return a + (long) b; }
  interface Trila1 { long go(int a, char b); }
  interface Obla1 { Object go(int a, Integer b); }
  interface Unla1 { void go(int a); }
  interface Callable2 { E[] go(); }
  static void test0() {
    try {
      Supplier<Runnable> sr = () -> () -> tr("inner"); sr.get().run(); Callable2 k = E::values;
      p("13 " + k.go().length);
    } catch (RuntimeException x15) { p("16 " + why(x15)); }
    try {
      StringBuilder sb = new StringBuilder("q"); Supplier<String> s = sb::toString; sb.append(1); sb = null;
      p("2 " + s.get());
    } catch (RuntimeException x17) { p("18 " + why(x17)); }
    try {
      int[] c = {0}; Supplier<Supplier<Integer>> ss = () -> { int q = ++c[0]; return () -> q + c[0]++; }; Supplier<Integer> a = ss.get(), b = ss.get();
      p("11 " + a.get() + " " + b.get() + " " + a.get() + " " + c[0]);
    } catch (RuntimeException x19) { p("20 " + why(x19)); }
    try {
      Runnable r = () -> { throw new X(3); }; try { r.run(); } finally { tr("fin"); }
    } catch (RuntimeException x21) { p("22 " + why(x21)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(int[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
