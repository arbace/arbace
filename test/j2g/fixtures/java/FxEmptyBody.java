package j2g.fixtures;

/** A class body with nothing in it is a body still (JLS 8.9.1, 15.9.5): the constant or the object is of a class of its own, whose
 superclass the declared one is (java-refs-1224: the reader dropped an enum constant's). */
@SuppressWarnings("all")
public class FxEmptyBody {
  enum E {
    A(1L) { }, B(1), C { }, D, F("s") { ; }, G() { ; }, H(2, "v") { int q; }, I(new int[]{1, 2}) {};
    final String how;
    E() { how = "none"; } E(long l) { how = "long" + l; } E(int i) { how = "int" + i; } E(String s) { how = s; }
    E(int i, String... r) { how = i + "/" + r.length; } E(int[] a) { how = "arr" + a.length; }
  }
  enum V { P() { }, Q(1) { }, R(), S; final String how; V(int... a) { how = "ints" + a.length; } V(int a, long... b) { how = "one" + a; } }
  static class C { final int n; C() { n = 0; } C(long l) { n = 2; } C(int i) { n = 1; } }
  interface I { }

  static String of(Enum<?> v, String how) {
    Class<?> c = v.getClass();
    return v + ":" + how + ":" + c.getName().replace("j2g.fixtures.FxEmptyBody$", "") + (c == v.getDeclaringClass()) + c.isEnum() + c.isAnonymousClass() + " ";
  }
  static String of(Object o) { return o.getClass().getName().replace("j2g.fixtures.FxEmptyBody", "") + o.getClass().isAnonymousClass() + (o instanceof C c ? "" + c.n : "") + " "; }

  public static String tConstants() { String r = ""; for (E e : E.values()) r += of(e, e.how); return r; }
  public static String tVariableArity() { String r = ""; for (V v : V.values()) r += of(v, v.how); return r; }
  public static String tObjects() {
    return of(new C()) + of(new C() { }) + of(new C(1L) { }) + of(new C(1L)) + of(new C(1) { ; }) + of(new I() { }) + of(new I() { ; }) + of(new Object() { }) + of(new Object());
  }
  public static String tSwitch() { return switch (E.A) { case A -> "A"; case B -> "B"; default -> "other"; }; }
}
