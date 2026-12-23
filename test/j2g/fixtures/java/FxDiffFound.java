package j2g.fixtures;

/** What bin/core-kernel java-diff's random programs found, reduced (doc/core/SPEC.md §24.29): constants (JLS 15.29), the type of a
 conditional with a constant condition (15.25), narrowings (5.1.3), an update that assigns its own variable, and a finally that is
 not left at its end (14.22). */
@SuppressWarnings("all")
public class FxDiffFound {
  static StringBuilder t = new StringBuilder();
  static char vc = 'r';
  static int n;
  static String take() { String s = t.toString(); t.setLength(0); return s; }

  static class Xor { static { t.append("init "); } static final int A = 4; static final boolean X = A / 3 > 3 ^ A % 2 == 0, S = A == 4 == true; }
  static class AndOr { static { t.append("init "); } static final int A = 4; static final boolean X = !(A > 3) | A != 5 & true; }
  static class Same { static { t.append("init "); } static final boolean X = "a" == "a", N = "a" + 1 != "a1"; }

  /** Reading a constant initializes nothing (JLS 12.4.1). */
  public static String tConstantXor() { return t.append(Xor.X).append(Xor.S) + take(); }
  public static String tConstantAndOr() { return t.append(AndOr.X) + take(); }
  public static String tConstantSameStrings() { return t.append(Same.X).append(Same.N) + take(); }

  /** true ? 65 : c is a char, whichever branch the constant leaves. */
  public static String tConstantConditionChar() {
    final byte b = 66; Object o = true ? 1 : vc;
    return "" + (true ? 65 : vc) + (false ? vc : 66) + (true ? b : 'a') + (true ? 65 : 100000) + o.getClass().getSimpleName();
  }

  /** A floating constant narrows by int, which saturates. */
  public static String tNarrowedConstants() {
    return (int) 1e10 + " " + (byte) 1e10 + " " + (short) -1e10f + " " + (int) (char) 1e10 + " " + (int) Double.NaN + " " + (long) (1.0 / 0) + " " + (long) (-1f / 0);
  }
  /** A long constant is rounded to a float once. */
  public static String tLongToFloatConstant() { return (float) 9007199791611905L + " " + (double) (float) 9007199791611905L; }

  /** An update whose right side assigns the variable again. */
  public static String tUpdateAssigns() {
    String s = "";
    for (int i = 0, j = 1; i < 4; i++, j = ++j) s += i + j + " ";
    for (int j = 9; j > 0; j -= (j = j - 1) > 4 ? 1 : 2) s += j + ";";
    return s;
  }

  static char leaves(int a) {
    try { if (a == 1) return 'q'; n++; } catch (RuntimeException e) { n += 5; } finally { n += 100; throw new IllegalStateException("f" + a); }
  }
  static int noValue(int a) {
    try { t.append(a); } finally { return a > 1 ? n : -a; }
  }
  static Integer boxed(long a) {
    try { a += 5; } catch (ArithmeticException e) { a = 'c'; } finally { return Integer.valueOf(65535); }
  }
  /** A method that ends in a try whose finally throws or returns: what the try's body says last is no value of the method. */
  public static String tFinallyLeaves() {
    String s = "";
    n = 0;
    for (int a = 0; a < 3; a++) try { s += leaves(a); } catch (IllegalStateException e) { s += e.getMessage() + n + " "; }
    return s + noValue(1) + noValue(2) + boxed(3) + take();
  }
}
