package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndBridges --families bridges 113: a random program (doc/core/SPEC.md §24.29), its answers in FxRndBridges.out. */
@SuppressWarnings("all")
public class FxRndBridges {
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
  interface Function<A, B> { B apply(A a); }
  static abstract class Br1<T> { T last; T id(T t) { tr("base"); return last = t; } abstract Number size(T t); T twice(T t) { return id(id(t)); } }
  static class Br1S extends Br1<String> implements Comparable<Br1S>, Function<String, Integer> { String id(String s) { tr("str"); return super.id(s + "'"); } Integer size(String s) { return s.length(); } public int compareTo(Br1S o) { return last.compareTo(o.last); } public Integer apply(String s) { return size(s) * 2; } }
  static class Br1I extends Br1<Integer> { Integer id(Integer i) { return last = i + 1; } Long size(Integer i) { return (long) i << 33; } }
  static <T extends Comparable<? super T>> T topBr1(T a, T... r) { for (T x : r) if (x.compareTo(a) > 0) a = x; return a; }
  @SuppressWarnings("unchecked") static <T> T unBr1(Object o) { tr("un"); return (T) o; }
  static void test0() {
    try {
      Br1S s = new Br1S(); Br1<String> q = s; Br1I i = new Br1I();
      p("2 " + q.twice("a") + " " + q.size("four") + " " + i.twice(33) + " " + ((Br1<Integer>) i).size(3) + " " + s.apply("xy"));
      p("3 " + topBr1(3, 33, 5) + " " + topBr1("b", "abc") + " " + topBr1('c'));
      Function raw = s; raw.apply(null);
    } catch (RuntimeException x4) { p("5 " + why(x4)); }
    try {
      Br1 raw = new Br1S(); raw.id(Integer.valueOf(3)); tr("no");
    } catch (RuntimeException x6) { p("7 " + why(x6)); }
    try {
    } catch (RuntimeException x8) { p("9 " + why(x8)); }
    try {
      Object o = unBr1("x"); tr("ok"); int k = FxRndBridges.<Integer>unBr1("x"); tr("no");
    } catch (RuntimeException x10) { p("11 " + why(x10)); }
    try {
      Comparable c = "s"; c.compareTo(4);
    } catch (RuntimeException x12) { p("13 " + why(x12)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }

}
