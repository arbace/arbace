package j2g.fixtures;

/** The type an argument has for the choice of an overload (JLS 15.12.2): a long literal, in constructor calls, beside varargs, for a
 float and in a lambda's body, and a local declared Object whatever it is given (java-layout-2-1224). */
@SuppressWarnings("all")
public class FxOverloadChoice {
  interface IS { int get(); } interface LS { long get(); } interface DS { double get(); } interface FS { float get(); } interface VS { Object get(); } interface RN { void run(); }
  static class A { final String v; A(int a, int b) { v = "ii "; } A(long a, int b) { v = "li "; } A(String s) { this(1L, 1); } A(String s, int i) { this(1, 1); } String v() { return v; } }
  static class B extends A { B() { super(1L, 1); } B(int i) { super(1, 1); } B(LS s) { super(s.get() == 2 ? 1L : 2, 1); } B(IS s) { super("", 1); } }
  static class C extends B { C() { super(() -> 2L); } C(int i) { super(() -> 2); } }
  static class X { final String v; X(float a) { v = "f" + a + " "; } X(int a) { v = "i" + a + " "; } X() { this(16777217L); } X(Object o) { v = o.getClass().getSimpleName() + " "; } X(String s) { this((Object) 1L); } }
  static class O { class N { final String v; N(int a) { v = "i "; } N(long a) { v = "l "; } } }
  static class M extends O.N { M(O g) { g.super(1L); } M(O g, int i) { g.super(1); } }
  enum E { P(1L, 1), Q(1, 1), R(() -> 1L), T(() -> 1), U(1L, 1) { String w() { return "u" + v; } }; final String v; E(int a, int b) { v = "ii "; } E(long a, int b) { v = "li "; } E(IS a) { v = "I "; } E(LS a) { v = "L "; } String w() { return v; } }
  static String g(IS s) { return "I" + s.get() + " "; } static String g(LS s) { return "L" + s.get() + " "; }
  static String h(IS s) { return "I" + s.get() + " "; } static String h(DS s) { return "D" + s.get() + " "; }
  static String j(IS s) { return "I" + s.get() + " "; } static String j(FS s) { return "F" + s.get() + " "; }
  static String c(VS s) { return "V" + s.get() + " "; } static String c(RN s) { s.run(); return "R "; }
  static String s(int a, String... x) { return "i" + x.length + " "; } static String s(long a, String... x) { return "l" + x.length + " "; }
  static String w(String p, int... x) { return "i" + x.length + " "; } static String w(String p, long... x) { return "l" + x.length + " "; }
  static String x(float a) { return "f" + a + " "; } static String x(int a) { return "i" + a + " "; }
  static String y(double a) { return "d" + a + " "; } static String y(int a) { return "i" + a + " "; }
  static String m(Object a) { return "O "; } static String m(String a) { return "S "; } static String m(long a) { return "l "; } static String m(int a) { return "i "; } static String m(Integer a) { return "I "; }
  static String m(int[] a) { return "[ "; } static String m(CharSequence a) { return "C "; } static String m(Class<?> a) { return "K "; } static String m(String[] a) { return "T "; }
  static final String K = "k"; static boolean yes = true; static int n;

  public static String tConstructor() { return new A("").v + new A("", 1).v + new B().v + new B(1).v + new C().v + new C(1).v + new A(1L, 1) { String v() { return "anon " + super.v(); } }.v() + new A(1, 1) { String v() { return "anon " + super.v(); } }.v(); }
  public static String tConstructorFloat() { return new X().v + new X("").v + new X(16777217L).v + new X(16777217).v + new X(16777217L) { int z; }.v; }
  public static String tInner() { O o = new O(); return o.new N(1L).v + o.new N(1).v + new M(o).v + new M(o, 1).v; }
  public static String tEnum() { StringBuilder r = new StringBuilder(); for (E e : E.values()) r.append(e.w()); return r.toString(); }
  public static String tVarargs() { return s(1L) + s(1) + s(1L, "a") + s(1, "a") + s(1L, new String[] {"a", "b"}) + s(yes ? 1L : 2, "a") + w("a", 1L) + w("a", 1) + w("a", 1, 2L); }
  public static String tFloat() { return x(16777217L) + x(-16777217L) + x(-1L) + x(16777217) + x(1L) + x(1) + x(yes ? 16777217L : 1) + x(0x1000001L) + y(-1L) + y(-1) + y(9007199254740993L) + y(yes ? 1L : 2); }
  public static String tLambda() { return g(() -> 1L) + g(() -> 1) + g(() -> yes ? 1 : 2L) + g(() -> { return 1L; }) + g(() -> { n++; return 1L; }) + g(() -> { n++; return 1; }) + g(yes ? () -> 1L : () -> 2L) + g(() -> switch (K.length()) { case 1 -> 1L; default -> 2; }) + g(() -> { if (yes) return -1L; return 2; }); }
  public static String tLambdaFloat() { return h(() -> 1L) + h(() -> 1) + h(() -> -1L) + j(() -> 16777217L) + j(() -> { return 16777217L; }) + j(() -> 16777217); }
  public static String tLambdaVoid() { n = 0; String r = c(() -> { n++; }) + n + c(() -> { K.length(); }) + c(() -> n++) + n + c(() -> K.length()) + c(() -> { m(n = 5); }); return r + n; }
  public static String tObjectLocal() {
    boolean y = yes; long l = 1; Object a; if (y) a = "a"; else a = "b"; Object b; if (y) b = 1L; else b = 2L; Object c; if (y) c = 1; else c = 2L; Integer d; if (y) d = 1; else d = 2; Object e = y ? "a" : "b", f = K, g = String.class, h = "a" + l;
    Object i; if (y) i = null; else i = null; Object j; if (y) j = l; else j = l + 1; CharSequence k; if (y) k = "a"; else k = "b"; Object o = y ? K : "q", p = y ? String.class : Object.class, q = new int[1], r = switch (n) { case 1 -> "a"; default -> K; };
    String t = m(a) + m(b) + m(c) + m(d) + m(e) + m(f) + m(g) + m(h) + m(i) + m(j) + m(k) + m(o) + m(p) + m(q) + m(r); for (Object u : new String[] {"a"}) t += m(u); for (Object u = y ? "a" : "b"; u != null; u = null) t += m(u); return t;
  }
  public static String tObjectArgument() { return m((Object) K) + m((Object) (yes ? "a" : "b")) + m((Object) String.class) + m((Object) "x") + m(yes ? (Object) "a" : "b") + m(yes ? "a" : "b") + m((Object) 1L) + m(1L) + m(1); }
}
