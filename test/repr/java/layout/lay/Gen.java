package lay;

/** Constructors of generic and local classes: a type variable's parameter takes no cast to its erasure, and a long keeps its L. */
public class Gen {
  static class G<T extends CharSequence> {
    final String v;
    G(T t, int k) { v = "Ti "; }
    G(T t, long k) { v = "Tl "; }
    G(Object o, double k) { v = "Od "; }
  }

  static class H extends G<String> {
    H() { super("x", 1); }
    H(int i) { super("x", 1L); }
  }

  static class S<T> {
    final String v;
    S(T t, int k) { v = "Ti "; }
    S(T t, long k) { v = "Tl "; }
    class In<U> {
      final String w;
      In(U u, int k) { w = "Ui "; }
      In(U u, long k) { w = "Ul "; }
    }
  }

  static class C extends S<Class<?>> {
    C() { super(String.class, 1); }
    C(int i) { super(String.class, 1L); }
  }

  static class B extends S<Integer> {
    B() { super(5, 1); }
    B(int i) { super(i, 1L); }
  }

  enum E {
    A("x", 1), B("x", 1L);
    final String v;
    <T extends CharSequence & Comparable<T>> E(T t, int k) { v = "Ei "; }
    <T extends CharSequence & Comparable<T>> E(T t, long k) { v = "El "; }
  }

  static class P {
    final String v;
    P(int k) { v = "i "; }
    P(long k) { v = "l "; }
  }

  static String m(Object o) { return "O "; }
  static String m(String s) { return "S "; }

  public static void main(String[] a) {
    boolean y = a.length == 0;
    class Loc extends P {
      Loc(int l) { super(1); }
      Loc(long l) { super(1L); }
      Loc() { this(1L); }
    }
    S<String> s = new S<>("s", 1L);
    var v1 = (Object) "v";
    var v2 = y ? (Object) "v" : "w";
    System.out.println(new H().v + new H(1).v + new C().v + new C(1).v + new B().v + new B(1).v + E.A.v + E.B.v);
    System.out.println(new G<String>("x", 1L) { }.v + new S<>("x", 1L) { }.v + s.v + s.new In<String>("x", 1L).w + new P(1L) { }.v);
    System.out.println(new Loc(1L).v + new Loc(1).v + new Loc().v + new Loc(1L) { }.v + m(v1) + m(v2));
  }
}
