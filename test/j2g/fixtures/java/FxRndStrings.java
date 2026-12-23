package j2g.fixtures;

import java.util.function.*;

/** test/core/javadiff/gen.py --fixture FxRndStrings --families strings 221: a random program (doc/core/SPEC.md §24.29), its answers in FxRndStrings.out. */
@SuppressWarnings("all")
public class FxRndStrings {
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
  static int k_i(int n, int v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static long k_l(int n, long v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static float k_f(int n, float v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static double k_d(int n, double v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static boolean k_z(int n, boolean v) { tr("k" + n); if ((fuel & 3) == 0) throw new X(n); return v; }
  static void test0() {
    String s1 = "0", sn = null; final String kc = "k" + 1 + 'c' + 2.0f + true + 3L; int i = 1; char c = 'x'; StringBuilder sb = new StringBuilder("b");
    p("2 " + (kc == "k1c2.0true3") + " " + (kc == ("k" + i + "c2.0true3")) + " " + (("k" + i + "c2.0true3").intern() == kc) + " " + ("a" + null));
    s1 += i++ + i; s1 += i + "-" + i++ + i; s1 = c + 1 + s1 + c + 1 + (char) (c + 1); p("3 " + s1 + " " + i);
    s1 = 1 + 2 + "q" + 1 + 2 + 'a' + ('a' + 1) + -0.0 + 1.0f + 100000000.0 + 1e-5f + sn + sb;
    p("4 " + s1);
    s1 = "" + sb + sb.append("2") + sb.append("3"); p("5 " + s1);
    s1 = s1 + (s1 = "new") + s1; p("6 " + s1);
    sn += sn; sn += 'c'; sn += 1 + 2; p("7 " + sn);
    String[] ar = {"p", null}; ar[i = 0] += i + (ar[0] = "z") + i++; ar[i] += ar[0]; p("8 " + ar[0] + " " + ar[1] + " " + i);
    char[] cs = {'h', 'i'}; s1 = String.valueOf(cs) + cs.length + cs[1] + (cs[0] + cs[1]) + (char) cs[0]++ + cs[0]; p("9 " + s1);
    Object on = null; CharSequence sq = "seq"; p("10 " + on + " " + (on + "" + sq) + " " + sq.length() + " " + ((Object) 5 + "y"));
    p("11 " + "b".compareTo("abd") + " " + "a,b,,".split(",").length + " " + "abc".substring(2) + " " + "\u00e9\ud83d\ude00".length() + " " + "AaAa".hashCode() + " " + 'a' + 'b' + "" + " " + "" + 'a' + 'b');
    try {
      "abc".substring(1, 2);
    } catch (RuntimeException x12) { p("13 " + why(x12)); }
    try {
      "abc".charAt(2);
    } catch (RuntimeException x14) { p("15 " + why(x14)); }
  }
  static void end(int n) {
    line = 0;
    p(trace.toString());
    trace.setLength(0);
  }
  public static String tA() { out.setLength(0); fuel = 1000; line = 0; try { test0(); } catch (Throwable e) { p("thrown " + why(e)); } end(0); return out.toString(); }
  static String str(char[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
  static String str(String[] a) { String s = "["; for (int i = 0; i < a.length; i++) s += (i == 0 ? "" : ", ") + a[i]; return s + "]"; }
}
