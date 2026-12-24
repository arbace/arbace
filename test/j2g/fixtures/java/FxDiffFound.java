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

  static String over(Object o) { return "O"; }
  static String over(Integer o) { return "I"; }
  static String over(String o) { return "S"; }
  static final boolean YES = true;
  /** true ? 1 : "s" is no Integer: its type is both branches' (JLS 15.25.3), which chooses the overload. */
  public static String tConstantConditionReference() {
    final boolean no = false; var v = true ? "a" : new StringBuilder("b");
    return over(true ? 1 : "s") + over(YES ? "a" : new Object()) + over(no ? 1 : (Object) "x") + over(true ? "a" : null) + over(!YES ? 2 : Integer.valueOf(3)) + v.length();
  }

  /** A branch not taken that breaks out: the statement's label has no break of its. */
  public static String tDeadBreak() {
    StringBuilder b = new StringBuilder(); char c = 'x';
    out: { b.append("in "); if (YES) b.append("on "); else break out; }
    while (b.length() < 9) if (YES) b.append(c); else break;
    top: while (b.length() < 14) { b.append('.'); while (b.length() % 3 > 0) if (YES) b.append(c); else break top; }
    return b.toString();
  }

  /** A floating constant narrows by int, which saturates. */
  public static String tNarrowedConstants() {
    return (int) 1e10 + " " + (byte) 1e10 + " " + (short) -1e10f + " " + (int) (char) 1e10 + " " + (int) Double.NaN + " " + (long) (1.0 / 0) + " " + (long) (-1f / 0);
  }
  static final byte LOW = (byte) 1e10;
  static final long ENDLESS = (long) (1.0 / 0);
  static final int NEAR = (int) (float) 9007199791611905L == 0 ? 1 : 2;
  /** The same of a field's constant, a switch's label and a narrowing the constant's value allows. */
  public static String tNarrowedLabels() {
    byte b = (int) -1e10 + Integer.MAX_VALUE + 7;
    switch (n * 0 + Integer.MAX_VALUE) {
      case (int) 1e10: return LOW + " " + ENDLESS + " " + NEAR + " " + b + " " + (n < 0 ? (int) 1e10 : 'a');
      default: return "none";
    }
  }
  /** A long constant is rounded to a float once. */
  public static String tLongToFloatConstant() { return (float) 9007199791611905L + " " + (double) (float) 9007199791611905L; }

  static class Drawn { static { t.append("init "); } static int h() { return 9; } static final int K = true ? 65 : h(), L = 3; }
  /** An operand that is no constant, though it is not taken: no constant expression (JLS 15.29). */
  public static String tConditionalNoConstant() { return Drawn.L + take() + Drawn.K + take(); }

  static String two(int i, String s) { return i + s; }
  /** A switch expression in a conditional that is an argument: of its yields' type, alone. */
  public static String tSwitchInArgument() {
    String s = "";
    for (int x = 0; x < 3; x++) s += two(x, x > 1 ? "w" : x > 0 ? switch (x & 3) { case 0 -> ""; default -> s; } : (vc > 0 ? "p" : s));
    return s;
  }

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

  interface Mine { default String mine() { return "mine"; } }
  /** A lambda of the JDK's interface and one of the program's: its class names both. */
  public static String tIntersectionLambda() {
    int k = n;
    Object o = (java.util.function.Supplier<String> & Mine) () -> "s" + (k - k);
    return ((java.util.function.Supplier<?>) o).get() + ((Mine) o).mine();
  }

  enum Never { A, B }
  static String of(int i) { return "i" + i; }
  static String of(long i) { return "l" + i; }
  static long g = 7;
  /** A switch expression is a long when one of its values is, a literal, one in a branch not taken or one that leaves by a break too. */
  public static String tLongSwitch() {
    String s = "";
    for (int k = 1; k < 3; k++) {
      s += of(switch (k) { case 1 -> 1; default -> 2L; }) + of(switch (k) { case 1 -> 1; default -> 2; });
      s += of(switch (k) { case 1 -> { if (YES) yield 1; else yield g; } default -> 3; });
      s += of(switch (k) { case 1 -> { if (s.length() > 90) { s += "!"; yield g; } yield 1; } default -> -3; });
      var v = switch (k) { case 1 -> 2147483647; default -> 2L; };
      s += of(switch (k) { case 1 -> 1; default -> +2L; });
      s += v + 1;
    }
    return s;
  }

  static int up(Object o) { return 1; }
  static int up(String s) { return 2; }
  /** An anonymous class has no name to pin its method's overload by: the cast the source chose it with stays. */
  public static String tAnonymousOverload() {
    String s = "";
    var x = new Object() {
      int n = 1;
      int in(Object o) { return n += 1; }
      int in(String t) { return n += 10; }
      String own() { return in((Object) "s") + " " + in("s") + " " + in((String) null) + " " + in((Object) 5) + " "; }
    };
    var y = new Object() {
      int in(int i) { return i + 1; }
      int in(long l) { return (int) l + 10; }
      int in(Integer b) { return b + 100; }
      int in(double d) { return (int) (d * 1000); }
      String own() { return in(1) + " " + in(1L) + " " + in((long) 2) + " " + in((Integer) 1) + " " + in(0.5f) + " " + in('a') + " "; }
    };
    s += y.own() + y.in(3) + " " + y.in(3L) + " ";
    s += x.own() + x.in((Object) "s") + " " + x.in("s") + " " + up((Object) "s") + up("s");
    return s;
  }

  @interface SameText {
    boolean eq() default "p" == "q";
    boolean ne() default "p" != "q";
    String text() default "a" + "b" == "ab" ? "yes" : "no";
  }
  /** == and != of constant strings are constants: a case label, an annotation's value. */
  public static String tConstantStringLabel() {
    String s = "";
    for (int i = 4; i < 8; i++)
      switch (i) { case ("k" == "k" ? 5 : 6): s += "five "; break; case "k" != "k" ? 5 : 7: s += "seven "; break; default: s += i + " "; }
    return s + "end";
  }

  /** A switch of null over an enum no constant of which is ever made: a NullPointerException, as over any other. */
  public static String tNeverMade() {
    Never e = null; int j = 0;
    try { switch (e) { case A: j = 1; default: j = 2; } } catch (NullPointerException x) { return "null " + j; }
    return "no " + j;
  }
}
