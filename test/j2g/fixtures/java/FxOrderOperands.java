package j2g.fixtures;

/** Operands left to right, each evaluated wholly (its exceptions too) before the next (JLS 15.7, 15.10, 15.12.4, 15.13). */
public class FxOrderOperands {
  static StringBuilder log = new StringBuilder();
  static int[] a = {1, 2, 3};
  static int s = 1;
  static long ls = 1;
  static Integer box = 1;
  static String st = "s";
  static FxOrderOperands one = new FxOrderOperands();
  int x = 1;
  volatile int vx = 1;
  FxOrderOperands next;
  static int i(String n, int v) { log.append(n).append(' '); return v; }
  static boolean b(String n, boolean v) { log.append(n).append(' '); return v; }
  static int change(String n, int v) { i(n, 0); a[0] = 50; s = 50; ls = 50; one.x = 50; one.vx = 50; box = 50; st = "changed"; return v; }
  static int[] noarr(String n) { i(n, 0); return null; }
  static Object val(String n, Object o) { i(n, 0); return o; }
  static FxOrderOperands noobj(String n) { i(n, 0); return null; }
  static FxOrderOperands obj(String n) { i(n, 0); return one; }
  static void reset() { a = new int[] {1, 2, 3}; s = 1; ls = 1; one = new FxOrderOperands(); box = 1; st = "s"; }
  static String end() { String r = log.toString(); log.setLength(0); return r; }
  static String name(Throwable t) { return t.getClass().getSimpleName(); }

  public static String tArith() { int r = i("a", 1) + i("b", 2) * i("c", 3) - i("d", 4); return end() + r; }
  public static String tElementThenCall() { reset(); int r = a[0] + change("c", 1); return end() + r; }
  public static String tCallThenElement() { reset(); int r = change("c", 1) + a[0]; return end() + r; }
  public static String tStaticThenCall() { reset(); int r = s + change("c", 1); long q = change("d", 1) + ls; return end() + r + q; }
  public static String tCallThenStatic() { reset(); int r = change("c", 1) + s; return end() + r; }
  public static String tFieldThenCall() { reset(); int r = one.x + change("c", 1) + one.x; return end() + r; }
  public static String tVolatileThenCall() { reset(); int r = one.vx + change("c", 1) + one.vx; return end() + r; }
  public static String tBoxThenCall() { reset(); int r = box + change("c", 1) + box; return end() + r; }
  public static String tCompareThenCall() { reset(); boolean r = s < change("c", 2), q = a[0] == change("d", 1); return end() + r + q; }
  public static String tCallBetween() { reset(); int r = i("l", 1) + s + change("c", 1) + s; return end() + r; }
  public static String tConversionThenCall() { reset(); double r = (double) s + change("c", 1); long q = (long) a[0] << change("d", 1); return end() + r + q; }
  public static String tConditional() { reset(); int r = s + (b("t", true) ? change("c", 1) : i("e", 2)) + s; return end() + r; }
  public static String tShortCircuit() { reset(); boolean r = b("a", false) && b("b", true) || b("c", true) && s < change("d", 9) | b("e", false) & b("f", true); return end() + r; }
  public static String tLocals() { int k = 1; int r = k + (k = 5) + k++ * k + --k; return end() + r + k; }
  public static String tDivideThenCall() {
    reset(); try { int r = i("l", 1) / (s - s) + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tBoundsThenCall() {
    reset(); int k = 9; try { int r = a[k] + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullFieldThenCall() {
    reset(); try { int r = one.next.x + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullLocalFieldThenCall() {
    reset(); FxOrderOperands p = one.next; try { int r = p.x + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tCallThenNullField() {
    reset(); FxOrderOperands p = one.next; try { int r = i("c", 1) + p.x + i("d", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullLengthThenCall() {
    reset(); int[] n = null; try { int r = n.length + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tCastThenCall() {
    reset(); Object o = "s"; try { int r = (Integer) o + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tUnboxNullThenCall() {
    reset(); Integer o = null; try { int r = o + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tCallThenThrowThenCall() {
    reset(); try { int r = i("a", 1) + a[i("b", 9)] + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }

  // 15.10, 15.13
  public static String tElementIndexThenArray() {
    reset(); int[] n = a; int r = n[(n = new int[] {8, 8})[0] - 8]; return end() + r;
  }
  public static String tElementArrayFirst() { reset(); int r = a[swap("i")]; return end() + r; }
  static int swap(String n) { i(n, 0); a = new int[] {70, 70, 70}; return 1; }
  public static String tElementNullIndexRuns() {
    reset(); try { int r = noarr("a")[i("i", 0)]; i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNewArrayDims() {
    reset(); try { int[][] r = new int[i("a", -1)][i("b", 1)]; i("r" + r.length, 0); } catch (RuntimeException e) { i(name(e), 0); }
    int[][] q = new int[s][change("c", 2)]; return end() + q.length + q[0].length;
  }
  public static String tArrayInitializer() { reset(); int[] r = {s, i("a", 1), a[0], change("c", 1), a[0], s}; return end() + r[0] + r[1] + r[2] + r[3] + r[4] + r[5]; }
  public static String tObjectInitializer() { reset(); Object[] r = {st, val("a", "A"), box, change("c", 1), st, box}; return end() + r[0] + r[1] + r[2] + r[3] + r[4] + r[5]; }

  // 15.12.4
  static int three(int p, int q, int r) { return p * 10000 + q * 100 + r; }
  int id(int v) { return v; }
  Object id(Object o) { return o; }
  Object two(int v, Object o) { return o == null ? "null" + v : o; }
  double wide(int v, double d) { return v + d; }
  int me(int p, int q) { return x * 10000 + p * 100 + q; }
  private int mine(int p) { i("mine", 0); return p; }
  int len() { return 1; }
  static class Open { int m(int p) { i("m", 0); return p; } int f = 1; }
  static class Sub extends Open { int m(int p) { return p + 1; } }
  interface Shape { int area(int p); }
  static class Square implements Shape { public int area(int p) { return p; } }
  public static String tArguments() { reset(); int r = three(s, change("c", 1), s); return end() + r; }
  public static String tReceiverThenArguments() { reset(); int r = obj("o").me(i("a", 2), i("b", 3)); return end() + r; }
  public static String tReceiverRead() { reset(); int r = one.me(swapone("a"), 3); return end() + r; }
  static int swapone(String n) { i(n, 0); one = new FxOrderOperands(); one.x = 7; return 2; }
  public static String tNullReceiver() {
    reset(); try { noobj("o").me(i("a", 2), i("b", 3)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullLocalReceiver() {
    reset(); FxOrderOperands p = one.next; try { p.me(i("a", 2), i("b", 3)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullReceiverArgThrows() {
    reset(); FxOrderOperands p = one.next; try { p.me(i("a", 2), a[9]); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  // the first argument throws where it stands, not in a call; the last is quiet, and the null check stands in it
  public static String tNullReceiverReadAhead() {
    reset(); FxOrderOperands p = one.next; try { p.me(a[9], 3); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  // the null check in the last argument: what an argument before it reads is read before a later one changes it (JLS 15.12.4.2)
  public static String tLocalReceiverReadsFirst() {
    reset(); FxOrderOperands p = one; int r = p.me(a[0], change("a", 2));
    reset(); FxOrderOperands q = one; int f = q.me(q.x, change("f", 2));
    reset(); FxOrderOperands t = one; int g = t.me(s, change("s", 2));
    reset(); FxOrderOperands u = one; int h = u.me(u.vx, change("v", 2));
    reset(); FxOrderOperands w = one; int j = w.me(box, change("b", 2));
    return end() + r + ' ' + f + ' ' + g + ' ' + h + ' ' + j;
  }
  public static String tNullReceiverConstant() {
    reset(); FxOrderOperands p = one.next; try { p.id(3); } catch (RuntimeException e) { i(name(e), 0); }
    try { p.id(null); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullReceiverLastConstant() {
    reset(); FxOrderOperands p = one.next; try { p.two(i("a", 1), null); } catch (RuntimeException e) { i(name(e), 0); }
    try { p.two(i("b", 1), "s"); } catch (RuntimeException e) { i(name(e), 0); }
    try { p.wide(i("c", 1), 3); } catch (RuntimeException e) { i(name(e), 0); }
    FxOrderOperands q = one; return end() + q.two(i("d", 1), null) + q.wide(i("e", 1), 3) + end();
  }
  public static String tNullPrivateReceiver() {
    reset(); FxOrderOperands p = one.next; try { p.mine(i("a", 2)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullOpenReceiver() {
    reset(); Open p = s > 0 ? null : new Sub(); try { p.m(i("a", 2)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullInterfaceReceiver() {
    reset(); Shape p = s > 0 ? null : new Square(); try { p.area(i("a", 2)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullStringReceiver() {
    reset(); String p = s > 0 ? null : "x"; try { p.charAt(i("a", 2)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullObjectReceiver() {
    reset(); Object p = s > 0 ? null : "x"; try { boolean r = p.equals(val("a", 2)); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullReceiverThenRight() {
    reset(); FxOrderOperands p = one.next; try { int r = p.len() + i("c", 1); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullReceiverConditionalArg() {
    reset(); String p = s > 0 ? null : "x"; try { p.charAt(b("t", true) ? i("a", 2) : 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tUnboxArgument() {
    reset(); Integer n = null; try { three(n, i("b", 1), 2); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tCastArgument() {
    reset(); Object o = "s"; try { three((Integer) o, i("b", 1), 2); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  static String sum(String p, Object... r) { return p + r.length + r[0]; }
  public static String tVarargs() { reset(); String r = sum(st, st, change("c", 1), st); return end() + r; }
  static final StringBuilder fsb = new StringBuilder("T");
  public static String tCallReceiverStatic() { reset(); String r = "" + change("c", 1) + st.concat(st); int q = i("d", 1) + st.length(); return end() + r + q; }
  public static String tCallThenStaticReceiver() { reset(); int q = change("d", 1) + st.length() + st.length(); return end() + q; }
  public static String tInstanceOf() { reset(); boolean r = val("a", box) instanceof Integer & val("b", st) instanceof String & s == change("c", 1); return end() + r; }

  // the string of an operand is made when it is evaluated (15.18.1; JDK-8273914)
  static StringBuilder sb = new StringBuilder();
  static String more(String n) { i(n, 0); sb.append("+"); return n; }
  public static String tConcatObject() { sb = new StringBuilder("b"); String r = "" + sb + more("m") + sb; return end() + r; }
  public static String tConcatConditional() { sb = new StringBuilder("b"); String r = "" + sb + (b("t", true) ? more("m") : "") + sb; return end() + r; }
  public static String tConcatLocal() { StringBuilder l = new StringBuilder("l"); String r = "" + l + l.append("+") + l; return end() + r; }
  static class Loud { final String n; Loud(String n) { this.n = n; } public String toString() { i("str-" + n, 0); return n; } }
  public static String tConcatToString() { Loud p = new Loud("p"), q = new Loud("q"); String r = "" + p + i("c", 1) + q + (b("t", true) ? i("d", 2) : 0); return end() + r; }
  public static String tConcatThrows() {
    reset(); String r = ""; try { r = "" + new Loud("p") + a[9] + i("c", 1); } catch (RuntimeException e) { i(name(e), 0); } return end() + r;
  }

  // 15.13 (method references), 15.27
  interface Get { int get(int p); }
  public static String tBoundReference() {
    reset(); Get g = obj("o")::len2; one = null; int r = g.get(i("a", 1)); return end() + r;
  }
  int len2(int p) { return p + x; }
  public static String tBoundReferenceNull() {
    reset(); try { Get g = noobj("o")::len2; i("made", 0); g.get(i("a", 1)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  static int with(Get g, int v) { return g.get(v); }
  public static String tReferenceArgument() { reset(); int r = with(one::len2, swapone("a")); return end() + r; }
  // an operand whose own operands need temporaries, to the right of another
  public static String tRightNested() { reset(); int r = change("l", 1) + (s + change("c", 1)); return end() + r; }
  public static String tRightNestedElement() { reset(); int r = change("l", 1) + (a[0] + i("c", 1)); return end() + r; }
  public static String tRightNestedArgument() { reset(); int r = three(change("l", 1), s + i("c", 1), i("d", 2)); return end() + r; }
  public static String tRightNestedIndex() { reset(); int[] n = {0, 0}; n[change("i", 1)] = s + i("v", 1); return end() + n[1]; }
  public static String tRightNestedReceiver() { reset(); int r = obj2("o").me(s + i("a", 1), 3); return end() + r; }
  static FxOrderOperands obj2(String n) { change(n, 0); return one; }
  public static String tRightNestedConcat() { reset(); String r = "" + change("l", 1) + (st + i("c", 1)); return end() + r; }
  public static String tRightNestedThrows() {
    reset(); int z = 0; try { int r = i("l", 1) + (7 / z + i("c", 1)); i("r" + r, 0); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tLeftReadRightNested() { reset(); int r = s * (i("l", 2) + (a[1] + change("c", 1))); return end() + r; }

  interface Priv { private int hidden(int p) { i("hidden", 0); return p; } static int call(Priv p) { return p.hidden(i("a", 1)); } }
  static class PrivImpl implements Priv { }
  public static String tNullPrivateInterfaceReceiver() {
    reset(); Priv p = s > 0 ? null : new PrivImpl(); try { Priv.call(p); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  static class OpenP { private int pm(int p) { i("pm", 0); return p; } static int call(OpenP p) { return p.pm(i("a", 1)); } }
  static class SubP extends OpenP { }
  static OpenP nop(String n) { i(n, 0); return null; }
  static int callp() { return nop("o").pm(i("a", 1)); }
  public static String tNullOpenPrivateReceiver() {
    reset(); OpenP p = s > 0 ? null : new SubP(); try { OpenP.call(p); } catch (RuntimeException e) { i(name(e), 0); }
    try { callp(); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullBuilderReceiver() {
    reset(); StringBuilder p = s > 0 ? null : new StringBuilder(); try { p.append(i("a", 1)); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tNullReceiverArgConcat() {
    reset(); FxOrderOperands p = one.next; try { p.me(("" + i("a", 2)).length(), s); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  static class Point { final int v; Point(int v) { this.v = v; } }
  public static String tNullReceiverArgCast() {
    reset(); FxOrderOperands p = one.next; Object o = "s"; try { p.me((Integer) o, 1); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  FxOrderOperands self(String n) { i(n, 0); return this; }
  public static String tReceiverChain() { reset(); int r = one.self("s1").self("s2").me(change("a", 2), s); return end() + r; }
  public static String tReceiverReassigned() { reset(); FxOrderOperands p = one; int r = p.me((p = null) == null ? 4 : 5, 3); return end() + r + p; }
  public static String tFieldTargetReassigned() { reset(); one.x = 5; int r = one.x * 10 + (one = new FxOrderOperands()).x + one.x; return end() + r; }
  static class Loud2 { public String toString() { change("str", 0); return "L"; } }
  public static String tConcatReadThenToString() { reset(); String r = "" + s + st + new Loud2() + s + st; return end() + r; }
  public static String tConcatFieldThenToString() { reset(); Object o = new Loud2(); String r = one.x + ":" + o + one.x; return end() + r; }
  static class Two { final int v; Two(int p, int q) { v = p * 10 + q; } Two(int p) { this(s + change("this-a", 1), s); } }
  static class Three extends Two { Three(int p) { super(change("super-a", p), s + i("super-b", 1)); } }
  public static String tConstructorArguments() { reset(); int r = new Two(1).v; reset(); int q = new Three(2).v; return end() + r + "," + q; }
  public static String tVolatileStoreNull() {
    reset(); try { noobj("o").vx = i("v", 1); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
  public static String tReturnRead() { reset(); int r = ret(); return end() + r; }
  static int ret() { return s + change("c", 1) * s; }

  // an index that throws, of a null array: the index is evaluated first (15.10.4)
  static int[] none(String n) { i(n, 0); return null; }
  public static String tNullArrayIndexThrows() {
    reset(); int[] n = null; int r = 0; try { r = n[a[9]]; } catch (RuntimeException e) { i(name(e), 0); }
    try { r = none("n")[1 / (s - s)]; } catch (RuntimeException e) { i(name(e), 0); }
    try { r = n[i("j", 4) / (s - s) + 1]; } catch (RuntimeException e) { i(name(e), 0); } return end() + r;
  }
  // an interface's receiver that gc knows to be null or of one class
  interface Only { int only(int p); }
  static class One implements Only { public int only(int p) { return p; } }
  public static String tNullDevirtualized() {
    reset(); Only q = s > 0 ? null : new One(); try { q.only(i("a", 1)); } catch (RuntimeException e) { i(name(e), 0); }
    try { q.only(a[9]); } catch (RuntimeException e) { i(name(e), 0); } return end();
  }
}
