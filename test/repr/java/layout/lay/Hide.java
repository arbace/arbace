package lay;

/** A static of a superclass or an interface, after a statement whose value is of the class that hides it. */
class Hide {
  static class C {
    static String f(int k) { return "C.f"; }
    static final String K = "C.K";
    static String g() { return "C.g"; }
  }
  static class D extends C {
    static String f(int k) { return "D.f"; }
    static final String K = "D.K";
  }
  interface I { static String s() { return "I.s"; } }
  static class J implements I { static String s() { return "J.s"; } }
  static class H implements I { }
  static D d() { return new D(); }

  static String at(int i) {
    D y = null;
    J j = null;
    H h = null;
    return switch (i) {
      case 0 -> { y = d(); yield C.f(1); }
      case 1 -> { y = d(); yield C.K; }
      case 2 -> { d(); yield C.f(1); }
      case 3 -> { j = new J(); yield I.s(); }
      case 4 -> { h = new H(); yield I.s(); }
      case 5 -> d().f(2);
      case 6 -> d().g();
      default -> { y = d(); yield y.g() + y.K; }
    };
  }

  public static void main(String[] args) {
    for (int i = 0; i < 8; i++) System.out.println(at(i));
  }
}
