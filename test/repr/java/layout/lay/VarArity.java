package lay;

/** An argument of a variable arity cast to a supertype: a call's, a constructor's, an enum constant's, an anonymous class's. */
public class VarArity {
  static String m(Object... o) { return "O"; } static String m(String... o) { return "S"; } static String m(Integer... o) { return "I"; }
  static String k(int... o) { return "i"; } static String k(long... o) { return "l"; } static String k(String... o) { return "o"; }
  static String q(CharSequence a, Object... o) { return "CO"; } static String q(String a, String... o) { return "SS"; }
  final String h; VarArity(Object... o) { h = "O"; } VarArity(String... s) { h = "S"; } 
  enum E { A((Object) "a"), B("a"), C((Object) "a") { }, D("a") { }, F((Object) "a", "b"), G("a", "b"), H((Object[]) new String[]{"x"}), I(new String[]{"x"}); final String h; E(Object... o) { h = "O"; } E(String... s) { h = "S"; } }
  static class W extends VarArity { W() { super((Object) "a"); } W(int i) { super("a"); } W(long i) { super("a", (Object) "b"); } }
  public static void main(String[] a) {
    System.out.println(m((Object) "a") + m("a") + m((Object) "a", "b") + m("a", (Object) "b") + m("a", "b") + m((Object) 1) + m(1) + m((Object[]) new String[]{"x"}) + m(new String[]{"x"}));
    System.out.println(k(1) + k(1L) + k((long) 1) + k(1, 2L) + k('c') + k((byte) 1, 2) + k("a") + q("a", "b") + q((CharSequence) "a", "b") + q("a", (Object) "b") + q("a"));
    System.out.println(new VarArity((Object) "a").h + new VarArity("a").h + new VarArity((Object) "a") { }.h + new VarArity("a") { }.h + new W().h + new W(1).h + new W(1L).h);
    for (E e : E.values()) System.out.print(e.h); System.out.println();
  }

  interface F<A, R> { R f(A a); }
  static <T> T[] arr(T... ts) { return ts; }
  /** The element inferred, or written, of a reference's array. */
  static String refs() { F<String, String[]> a = VarArity::arr; F<String, Object[]> b = VarArity::<CharSequence>arr; F<String, Object[]> c = VarArity::<Object>arr; return a.f("x").length + "" + b.f("x").length + c.f("x").length; }

  static class P { String n() { return "n"; } }
  /** A package's method of a type variable of two bounds. */
  static <X extends P & Runnable> String two(X x) { java.util.function.Supplier<String> s = x::n; F<X, String> u = X::n; return x.n() + s.get() + u.f(x); }
}
