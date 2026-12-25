package j2g.fixtures;

/** What java.lang.runtime.ObjectMethods makes of a record's equals, hashCode and toString: the components' order, a component
 *  equal by its own equals alone, null, the floating types, an exception; each row the answer and the calls made. */
public class FxRecordMethods {
  interface S0 { Object g(); }
  static StringBuilder log = new StringBuilder();
  static class XE extends RuntimeException { XE(String m) { super(m); } }
  static class T { final String n; final boolean eq; T(String n, boolean eq) { this.n = n; this.eq = eq; } public boolean equals(Object o) { log.append("e" + n); return eq; } public int hashCode() { log.append("h" + n); return n.length(); } public String toString() { log.append("s" + n); return n; } }
  static class X { public boolean equals(Object o) { throw new XE("xeq"); } public int hashCode() { throw new XE("xh"); } public String toString() { throw new XE("xs"); } }
  record Two(T a, T b) { } record Three(T a, int i, T b, double d, T c) { }
  record Prim(boolean z, byte b, short s, char c, int i, long l, float f, double d) { }
  record Arr(int[] a, String[] s, Object o) { } record Empty() { } record Self(Object o) { }
  record F(float f) { } record D(double d) { } record FA(float[] f, double[] d) { } record BD(Double d, Float f) { }
  record Acc(int a, String b) { public int a() { log.append("acc"); return a + 1; } public boolean equals(Object o) { return o instanceof Acc x && x.a == a; } public int hashCode() { return 7; } }
  record Thr(X a, X b) { } record ThrL(X a, int i) { } record ThrF(int i, X a) { } enum E { P, Q } record En(E e, E f) { }
  record Many(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, int l, int m, int n, int o, int p, int q, int r, int s, int t) { }
  record Nest(Two t, Prim p, Nest n) { } interface Shape { } record Sq(int s) implements Shape { } record Ci(int s) implements Shape { }
  static String row(S0 s) { log.setLength(0); String r; try { r = String.valueOf(s.g()); } catch (XE t) { r = "threw " + t.getMessage(); } return r + "|" + log; }
  public static String tTwo1() { return row(() -> new Two(new T("a", true), new T("b", true)).equals(new Two(new T("c", true), new T("d", true)))); }
  public static String tTwo2() { return row(() -> new Two(new T("a", true), new T("b", false)).equals(new Two(new T("c", true), new T("d", true)))); }
  public static String tTwo3() { return row(() -> new Two(new T("a", false), new T("b", true)).equals(new Two(new T("c", true), new T("d", true)))); }
  public static String tTwo4() { return row(() -> { var t = new T("a", false); return new Two(t, t).equals(new Two(t, t)); }); }
  public static String tTwo5() { return row(() -> { var t = new Two(new T("a", false), new T("b", false)); return t.equals(t); }); }
  public static String tTwo6() { return row(() -> new Two(null, null).equals(new Two(null, new T("x", true)))); }
  public static String tTwo7() { return row(() -> new Two(null, new T("x", true)).equals(new Two(null, null))); }
  public static String tTwo8() { return row(() -> new Two(null, null).equals(new Two(null, null))); }
  public static String tTwo9() { return row(() -> new Two(new T("aa", true), new T("bbb", true)).hashCode()); }
  public static String tTwo10() { return row(() -> new Two(new T("aa", true), null).hashCode() + " " + new Two(null, new T("q", true))); }
  public static String tThree1() { return row(() -> new Three(new T("a", true), 1, new T("b", true), 0.0, new T("c", true)).equals(new Three(null, 1, null, -0.0, null))); }
  public static String tThree2() { return row(() -> new Three(new T("a", true), 1, new T("b", true), Double.NaN, new T("c", true)).equals(new Three(null, 2, null, Double.NaN, null))); }
  public static String tThree3() { return row(() -> new Three(new T("a", true), 1, new T("b", true), Double.NaN, new T("c", true)).equals(new Three(null, 1, null, Double.NaN, null))); }
  public static String tThree4() { return row(() -> new Three(new T("a", true), 1, new T("bb", true), 1.5, new T("ccc", true)).hashCode() + " " + new Three(new T("a", true), 1, new T("bb", true), 1.5, new T("ccc", true))); }
  public static String tPrim1() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.equals(new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d))); }
  public static String tPrim2() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.equals(new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, -0f, 0d))); }
  public static String tPrim3() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.equals(new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, -0d))); }
  public static String tPrim4() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.equals(new Prim(false, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d))); }
  public static String tPrim5() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.equals(new Prim(true, (byte) 255, (short) 65538, 'c', 3, 4L, 0f, 0d))); }
  public static String tPrim6() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.equals(new Prim(true, (byte) -1, (short) 2, 'c', 3, 1L << 32 | 4, 0f, 0d))); }
  public static String tPrim7() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> p0.hashCode() + " " + p0); }
  public static String tF1() { return row(() -> new F(Float.NaN).equals(new F(Float.intBitsToFloat(0x7fc00001)))); }
  public static String tF2() { return row(() -> new F(Float.intBitsToFloat(0xffc00001)).hashCode() == new F(Float.NaN).hashCode()); }
  public static String tD1() { return row(() -> new D(Double.NaN).equals(new D(Double.longBitsToDouble(0x7ff8000000000001L)))); }
  public static String tD2() { return row(() -> new D(0.0).equals(new D(-0.0)) + " " + new D(-0.0).equals(new D(-0.0))); }
  public static String tFa1() { return row(() -> new FA(new float[]{1}, new double[]{1}).equals(new FA(new float[]{1}, new double[]{1}))); }
  public static String tFa2() { return row(() -> { float[] f = {1}; double[] d = {2}; return new FA(f, d).equals(new FA(f, d)); }); }
  public static String tFa3() { return row(() -> new FA(null, null).equals(new FA(null, null)) + " " + new FA(null, null).hashCode() + new FA(null, null)); }
  public static String tBd1() { return row(() -> new BD(0.0, 0f).equals(new BD(-0.0, 0f)) + " " + new BD(Double.NaN, Float.NaN).equals(new BD(Double.NaN, Float.NaN))); }
  public static String tArr1() { return row(() -> new Arr(new int[]{1}, null, null).equals(new Arr(new int[]{1}, null, null))); }
  public static String tArr2() { return row(() -> { int[] a = {1}; String[] s = {"x"}; return new Arr(a, s, a).equals(new Arr(a, s, a)); }); }
  public static String tArr3() { return row(() -> { int[] a = {1}; return new Arr(a, new String[]{"x"}, 1).equals(new Arr(a, new String[]{"x"}, 1)); }); }
  public static String tEmpty() { return row(() -> new Empty().equals(new Empty()) + " " + new Empty().equals(null) + " " + new Empty().equals("x") + " " + new Empty().hashCode() + new Empty()); }
  public static String tSelf() { return row(() -> new Self(new Self(new Self(null))).equals(new Self(new Self(new Self(null)))) + " " + new Self(new Self(1)).equals(new Self(new Self(1L)))); }
  public static String tAcc() { return row(() -> new Acc(1, "x").equals(new Acc(1, "y")) + " " + new Acc(1, "x") + new Acc(1, "x").hashCode()); }
  public static String tThr1() { return row(() -> new Thr(new X(), new X()).equals(new Thr(null, null))); }
  public static String tThr2() { return row(() -> new Thr(new X(), new X()).hashCode()); }
  public static String tThr3() { return row(() -> new Thr(new X(), new X()).toString()); }
  public static String tThr4() { return row(() -> new ThrL(new X(), 1).equals(new ThrL(new X(), 2))); }
  public static String tThr5() { return row(() -> new ThrF(1, new X()).equals(new ThrF(2, new X()))); }
  public static String tThr6() { return row(() -> { var t = new Thr(new X(), new X()); return t.equals(t); }); }
  public static String tThr7() { return row(() -> new Thr(null, new X()).equals(new Thr(new X(), null))); }
  public static String tEn() { return row(() -> new En(E.P, E.Q).equals(new En(E.P, E.Q)) + " " + new En(E.P, null).equals(new En(E.P, E.Q)) + new En(E.P, E.Q)); }
  public static String tMany() { return row(() -> { var m = new Many(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20); return m.equals(new Many(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20)) + " " + m.equals(new Many(0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20)) + m.equals(new Many(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,0)) + m.hashCode(); }); }
  public static String tNest() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> new Nest(new Two(new T("a", true), null), p0, new Nest(null, null, null)).equals(new Nest(new Two(null, null), p0, new Nest(null, null, null)))); }
  public static String tCls() { return row(() -> { Shape s = new Sq(1), c = new Ci(1); return s.equals(c) + " " + s.equals(new Sq(1)) + (s.hashCode() == c.hashCode()); }); }
  public static String tNullo() { var p0 = new Prim(true, (byte) -1, (short) 2, 'c', 3, 4L, 0f, 0d); return row(() -> ((Object) p0).equals(null) + " " + p0.equals("s") + new Two(null, null).equals(new Empty())); }
  public static String tLoc() { record Loc(int[] a, float f) { } return row(() -> new Loc(null, -0f).equals(new Loc(null, 0f)) + " " + new Loc(null, -0f)); }
  public static String tEqNull() { return row(() -> new Two(new T("a", false), null).equals(new Two(null, null)) + " " + new Two(null, new T("b", true)).equals(new Two(new T("c", true), null))); }
}
