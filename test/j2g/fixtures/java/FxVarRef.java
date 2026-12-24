package j2g.fixtures;

/** References to methods and constructors of variable arity (JLS 15.13.1, 15.12.2.4): no argument to three of them, a null one, an array passed whole, a fixed
 arity overload beside it, boxing and widening in the variable part, a receiver checked when the reference is made (java-refs-1224). */
@SuppressWarnings("all")
public class FxVarRef {
  interface F0<R> { R g(); } interface F1<A, R> { R g(A a); } interface F2<A, B, R> { R g(A a, B b); } interface F3<A, B, C, R> { R g(A a, B b, C c); }
  interface IG<R> { R g(int a); } interface I0 { int g(); } interface I1 { int g(int a); } interface I2 { long g(int a, byte b); } interface L2 { Object g(long a, char b); } interface V2 { void g(Object a, Object b); } interface Arr<R> { R g(Object[] a); } interface IArr<R> { R g(int[] a); }
  static StringBuilder log = new StringBuilder();
  static String s(Object... o) { return o == null ? "null" : o.length + ts(o); }
  static String ts(Object[] o) { String r = "["; for (Object x : o) r += (x instanceof Object[] y ? "[" + y.length + "]" : x instanceof int[] z ? "[I" + z.length + "]" : "" + x) + ","; return r + "]"; }
  static String t(String a, Object... o) { return a + (o == null ? "null" : o.length + ts(o)); }
  static int i(int... o) { int r = 0; for (int x : o) r = r * 10 + x; return o.length * 1000 + r; }
  static long l(long... o) { long r = 0; for (long x : o) r = r * 10 + x; return r; }
  static Object d(double... o) { String r = ""; for (double x : o) r += x + ","; return r; }
  static String o1(Object a) { return "fixed1"; } static String o1(Object... a) { return "var" + a.length; } static String o1(Object a, Object b) { return "fixed2"; }
  static String o2(int a) { return "int"; } static String o2(Integer... a) { return "Integer.." + a.length; }
  static String o3(long a) { return "long"; } static String o3(Object a) { return "Object"; } static String o3(int... a) { return "int.."; }
  static <T> int len(T... ts) { return ts.length; } static <T> T[] arr(T... ts) { return ts; }
  @SafeVarargs static <T extends Comparable<T>> T mx(T... ts) { T r = ts[0]; for (T x : ts) if (x.compareTo(r) > 0) r = x; return r; }
  final String h; FxVarRef(Object... o) { h = "N" + s(o); } FxVarRef(String a, Integer... o) { h = "A" + a + o.length; }
  String in(Object... o) { return h + "/" + s(o); } String in2(String a, int... o) { return h + a + o.length; }
  class Inn { final String k; Inn(int... z) { k = h + "I" + z.length; } }
  interface Dft { default String dv(Object... o) { return "dv" + s(o); } static String sv(int... o) { return "sv" + o.length; } } static class Dc implements Dft { String sup() { F2<Object, Object, String> f = Dft.super::dv; return f.g(1, null); } }
  static class Sub extends FxVarRef { Sub() { super(1); } String in(Object... o) { return "sub"; } String sup() { F1<Object, String> f = super::in; return f.g("z"); } }
  static FxVarRef mk() { log.append("mk;"); return new FxVarRef("r"); } static FxVarRef nul() { log.append("nul;"); return null; }
  static String e(Throwable t) { return t.getClass().getSimpleName(); }
  static StringBuilder out = new StringBuilder(); static void P(Object o) { out.append(o).append("|"); }
  public static String tAll() {
    F0<String> f0 = FxVarRef::s; F1<Object, String> f1 = FxVarRef::s; F2<Object, Object, String> f2 = FxVarRef::s; F3<Object, Object, Object, String> f3 = FxVarRef::s;
    P(f0.g() + f1.g("a") + f1.g(null) + f2.g(null, 1) + f3.g(1, 2L, 'c') + f1.g(new Object[]{1, 2}) + f1.g(new int[]{1}));
    Arr<String> ar = FxVarRef::s; IArr<String> iar = FxVarRef::s; F1<Object[], String> fa = FxVarRef::s; F1<String[], String> fsa = FxVarRef::s; F1<int[], Integer> fia = FxVarRef::i;
    P(ar.g(new Object[]{1, 2}) + ar.g(null) + iar.g(null) + fa.g(new Object[0]) + fsa.g(new String[]{"q", "r"}) + fia.g(new int[]{4, 5}) + fa.g(null));
    F1<String, String> t1 = FxVarRef::t; F2<String, Object, String> t2 = FxVarRef::t; F3<String, Object, Object, String> t3 = FxVarRef::t; F2<String, Object[], String> t2a = FxVarRef::t; F2<String, Integer, String> t2i = FxVarRef::t;
    P(t1.g("x") + t2.g("x", null) + t2.g("x", 1) + t3.g("x", 1, "2") + t2a.g("x", new Object[]{7, 8, 9}) + t2a.g("x", null) + t2i.g("x", 5) + t2.g("x", new Object[]{7, 8, 9}));
    I0 i0 = FxVarRef::i; I1 i1 = FxVarRef::i; I2 i2 = FxVarRef::i; F2<Integer, Integer, Integer> i2b = FxVarRef::i; F2<Integer, Integer, Integer> ib = FxVarRef::i; F2<Byte, Character, Long> lb = FxVarRef::l; L2 l2 = FxVarRef::l; F2<Integer, Float, Object> dd = FxVarRef::d; L2 so = FxVarRef::s; F1<Integer, Object> ib1 = FxVarRef::i;
    P(i0.g() + " " + i1.g(3) + " " + i2.g(3, (byte) 4) + " " + i2b.g(5, 6) + " " + ib.g(1, 2) + " " + lb.g((byte) 2, (char) 3) + " " + l2.g(4L, (char) 1) + dd.g(1, 2.5f) + so.g(1L, 'q') + ib1.g(9));
    try { i2b.g(5, null); } catch (Throwable t) { P(e(t)); }
    F1<Object, String> p1 = FxVarRef::o1; F0<String> p0 = FxVarRef::o1; F2<Object, Object, String> p2 = FxVarRef::o1; F3<Object, Object, Object, String> p3 = FxVarRef::o1; F1<Integer, String> q1 = FxVarRef::o2; F2<Integer, Integer, String> q2 = FxVarRef::o2; F1<Byte, String> r1 = FxVarRef::o3; IG<String> r2 = FxVarRef::o3; F1<Integer, String> r3 = FxVarRef::o3; F2<Short, Integer, String> r4 = FxVarRef::o3;
    P(p1.g(1) + p0.g() + p2.g(1, 2) + p3.g(1, 2, 3) + q1.g(1) + q2.g(1, 2) + r1.g((byte) 1) + r2.g(3) + r3.g(1) + r4.g((short) 1, 2));
    F2<String, String, Integer> g2 = FxVarRef::len; F2<Integer, Integer, Object[]> g2o = FxVarRef::<Object>arr; F2<String, String, String[]> g2s = FxVarRef::arr; F3<Integer, Integer, Integer, Integer> m3 = FxVarRef::mx; F0<Integer> g0 = FxVarRef::len;
    P(g2.g("a", "b") + s(g2o.g(1, 2)) + s(g2s.g("c", null)) + m3.g(3, 9, 4) + g0.g());
    F0<FxVarRef> n0 = FxVarRef::new; F1<String, FxVarRef> n1 = FxVarRef::new; F2<Object, Object, FxVarRef> n2 = FxVarRef::new; F2<String, Integer, FxVarRef> n2s = FxVarRef::new; F1<Object[], FxVarRef> na = FxVarRef::new; F3<String, Integer, Byte, FxVarRef> n3 = FxVarRef::new; F1<Integer, FxVarRef> n1i = FxVarRef::new;
    P(n0.g().h + n1.g("k").h + n2.g("k", 1).h + n2s.g("k", 1).h + na.g(new Object[]{1, 2, 3}).h + n3.g("k", 1, (byte) 2).h + n1i.g(4).h);
    F1<Object, String> b1 = mk()::in; F0<String> b0 = new FxVarRef(1, 2)::in; F2<String, Integer, String> b2 = mk()::in2; F1<FxVarRef, String> u0 = FxVarRef::in; F2<FxVarRef, Object, String> u1 = FxVarRef::in; F3<FxVarRef, Object, Object, String> u2 = FxVarRef::in; F2<FxVarRef, String, String> u3 = FxVarRef::in2; F2<FxVarRef, Object[], String> ua = FxVarRef::in;
    log.append("after;"); P(b1.g("v") + b1.g(null) + b0.g() + b2.g("w", 1) + u0.g(new FxVarRef()) + u1.g(new Sub(), 1) + u2.g(new FxVarRef(), null, 2) + u3.g(new FxVarRef(), "e") + ua.g(new FxVarRef(), new Object[]{1, 2}) + log);
    try { F1<Object, String> z = nul()::in; P("made"); } catch (NullPointerException x) { P("npe " + log); }
    try { P(u1.g(null, 1)); } catch (NullPointerException x) { P("npe unbound"); }
    V2 v = FxVarRef::s; v.g(1, 2); V2 vl = FxVarRef::len; vl.g(1, 2); F2<Integer, String, FxVarRef.Inn> no; FxVarRef o = new FxVarRef("o"); F0<Inn> in0 = o.mki(); F2<Integer, Integer, Inn> in2 = o.mki2(); P(in0.g().k + in2.g(1, 2).k);
    Dc dc = new Dc(); F2<Object, Object, String> d1 = dc::dv; F2<Dc, Object, String> d2 = Dc::dv; I0 d3 = () -> 0; F2<Integer, Integer, String> d4 = Dft::sv; P(d1.g(1, 2) + d2.g(dc, "p") + d4.g(1, 2) + dc.sup() + new Sub().sup());
    F2<Class<?>, Class<?>, Object> none = FxVarRef::s; F2<Object, Object, String> cond = i0 != null ? FxVarRef::s : FxVarRef::o1; P(none.g(int.class, null) + cond.g(1, 2));
    return out.toString();
  }
  F0<Inn> mki() { return Inn::new; } F2<Integer, Integer, Inn> mki2() { return Inn::new; }
  static class Ge {
  interface G { Object g(int a, char b); }
  static <T> T[] arr(T... ts) { return ts; } static <T extends Comparable<T>> String mx(String p, T... ts) { return p + ts.getClass().getSimpleName() + ts.length; } static <T> String cl(T... t) { return t.getClass().getSimpleName() + t.length; }
  <T> String in(T... t) { return "in" + t.getClass().getSimpleName() + t.length; } final String h; <T> Ge(int i, T... t) { h = t.getClass().getSimpleName() + t.length; } static class Gn<T> { final Object[] a; Gn(T... t) { a = t; } String m(T... t) { return t.getClass().getSimpleName() + a.getClass().getSimpleName(); } } static class Sb extends Ge { Sb() { super(1); } String z() { F2<Long, Long, String> f = super::in; return f.g(1L, 2L); } }
  static String ov(Object a) { return "one"; } static <T extends CharSequence> String ov(T... t) { return "var" + t.getClass().getSimpleName(); }
  static String c(Object o) { return o.getClass().getSimpleName() + " "; }
  }
  /** The array has the element inferred, or written. */
  public static String tElements() {
    StringBuilder r = new StringBuilder();
    F2<String, String, String[]> g2 = Ge::arr; F2<Integer, Integer, Integer[]> g3 = Ge::arr; F2<int[], int[], int[][]> g4 = Ge::arr; F2<String, Integer, Object[]> g5 = Ge::arr; Ge.G g6 = Ge::arr; Ge.G g7 = Ge::<Object>arr; F2<String, String, Object[]> g10 = Ge::<CharSequence>arr;  F1<String[], String[]> g8 = Ge::arr; F2<String[], String[], String[][]> g9 = Ge::arr;
    r.append(Ge.c(g2.g("a", null)) + Ge.c(g3.g(1, 2)) + Ge.c(g4.g(null, new int[1])) + Ge.c(g5.g("a", 1)) + Ge.c(g6.g(1, 'c')) + Ge.c(g7.g(1, 'c')) + Ge.c(g10.g("a", "b")) + Ge.c(g8.g(new String[]{"x"})) + Ge.c(g9.g(null, null)));
    F2<String, Long, String> m1 = Ge::mx; F1<String, String> m0 = Ge::mx; F3<String, Character, Character, String> m2 = Ge::mx; F2<F0<String>, F0<String>, String> l2 = Ge::cl; F1<F0<String>, String> e1 = Ge::cl; F2<Ge, Ge, String> v2 = Ge::cl;
    r.append(m1.g("p", 1L) + m0.g("p") + m2.g("p", 'a', 'b') + l2.g(null, null) + e1.g(null) + v2.g(null, null));
    Ge v = new Ge(1); F2<String, String, String> i2 = v::in; F2<Ge, String, String> u1 = Ge::in; F2<Integer, Double, Ge> n2 = Ge::new; F2<String, String, Ge.Gn<String>> gn = Ge.Gn::new; F2<String, String, String> gm = new Ge.Gn<String>("q")::m;
    r.append(i2.g("a", "b") + u1.g(v, "c") + n2.g(1, 2.0).h + Ge.c(gn.g("a", "b").a) + gm.g("a", "b") + new Ge.Sb().z());
    F2<String, String, String> o2 = Ge::ov; F1<String, String> o1 = Ge::ov; r.append(o2.g("a", "b") + o1.g("a"));
    return r.toString();
  }

  interface BL { long f(Integer c); }
  interface CD { double f(Character c); }
  interface BF { float f(Short c); }
  interface PO { Object f(char c); }
  interface ToI<A> { int i(A a); }
  interface ToJ<A> { long j(A a); }
  interface ToD<A> { double d(A a); }
  static class Mp<V> { final V v; Mp(V v) { this.v = v; } V get(Object k) { return v; } }
  static long cube(long x) { return x * x * x; }
  static double half(double d) { return d / 2; }
  static int inc(int a) { return a + 1; }
  static String mix(long a, double b, int c) { return a + "/" + b + "/" + c; }
  static <T> T same(T t) { return t; }

  static String thrown(F0<Object> f) {
    try { return f.g() + " "; } catch (ClassCastException e) { return "CCE "; } catch (NullPointerException e) { return "NPE "; }
  }

  /** A wrapper given for a wider primitive, and a generic result as a primitive: a Number's alone, so not a Character's. */
  public static String tWiden() {
    BL a = FxVarRef::cube; CD b = FxVarRef::half; BF c = FxVarRef::inc; PO d = FxVarRef::inc; BL e = FxVarRef::inc;
    F1<Character, Object> g = FxVarRef::inc; F1<Byte, Double> h = FxVarRef::half; F3<Byte, Integer, Character, String> m = FxVarRef::mix;
    Mp<Character> cs = new Mp<>('q'); Mp<Short> ss = new Mp<>((short) 9);
    ToI<String> ci = cs::get, si = ss::get; ToJ<String> cl = cs::get, sl = ss::get; ToD<String> sd = ss::get;
    ToI<Integer> ii = FxVarRef::<Integer>same; ToI<Object> ni = new Mp<Integer>(null)::get;
    return a.f(3) + " " + b.f('b') + " " + c.f((short) 4) + " " + d.f('c') + " " + e.f(6) + " " + g.g('d') + " " + h.g((byte) 5)
        + " " + m.g((byte) 1, 2, 'c') + " " + si.i("a") + sl.j("a") + sd.d("a") + ii.i(8) + " "
        + thrown(() -> ci.i("a")) + thrown(() -> cl.j("a")) + thrown(() -> ni.i("b")) + thrown(() -> a.f(null)) + thrown(() -> g.g(null));
  }

  static String ctorInt(int a) { return "c" + a; }
  final static class Ci { final int a; Ci(int a) { this.a = a; } int plus(int b) { return a + b; } }

  /** A null where a reference unboxes (JLS 15.13.3, 5.1.8): a parameter, a generic result, a constructor's, an unbound call's, an array constructor's; then the
   array constructors' arguments in variables, beside other locals. */
  public static String tNullArg() {
    F1<Integer, String> a = FxVarRef::ctorInt; ToI<Integer> b = FxVarRef::same; ToJ<Integer> c = FxVarRef::same; F1<Integer, Ci> d = Ci::new; F2<Ci, Integer, Integer> e = Ci::plus;
    F1<Integer, String[]> s = String[]::new; F1<Integer, int[]> i = int[]::new; F1<Character, long[][]> l = long[][]::new;
    String r = thrown(() -> a.g(null)) + thrown(() -> b.i(null)) + thrown(() -> c.j(null)) + thrown(() -> d.g(null)) + thrown(() -> e.g(new Ci(1), null)) + thrown(() -> s.g(null)) + thrown(() -> i.g(null));
    long x = 41, y = 42; Integer v = 7, z = null; Character q = 4;
    return r + s.g(v).length + i.g(3).length + i.g(v).length + l.g(q).length + (x + y) + thrown(() -> s.g(z)) + thrown(() -> l.g(null));
  }
}
