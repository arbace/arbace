package j2g.fixtures;

/** The order of a class's initialization among the operands (JLS 12.4.1, 15.9.4, 15.12.4, 15.26): each class once. */
public class FxOrderInit {
  static StringBuilder log = new StringBuilder();
  static int seen = 1;
  static int[] cell = {1};
  static int i(String n, int v) { log.append(n).append(' '); return v; }
  static String end() { String s = log.toString(); log.setLength(0); return s; }

  static class A1 { static { i("A1!", 0); } final int v; A1(int v) { this.v = v; i("A1()", 0); } }
  public static String tNewArg() { A1 a = new A1(i("arg", 3)); return end() + a.v; }

  static class A2 { static { i("A2!", 0); seen = 7; } final int v; A2(int v) { this.v = v; } }
  public static String tNewArgReadsStatic() { seen = 1; A2 a = new A2(seen); return end() + a.v; }

  static class A3 { static { i("A3!", 0); cell[0] = 7; } final int v; A3(int v) { this.v = v; } }
  public static String tNewArgReadsElement() { cell[0] = 1; int[] c = cell; A3 a = new A3(c[0] + 1); return end() + a.v; }

  static class A4 { static int z = 1 / (seen - seen); A4(int v) { } }
  public static String tNewInitThrows() {
    try { new A4(i("arg", 3)); } catch (ExceptionInInitializerError e) { i("EIIE", 0); }
    try { new A4(i("again", 3)); } catch (NoClassDefFoundError e) { i("NCDFE", 0); }
    return end();
  }

  static class B5 { static { i("B5!", 0); } B5(int v) { i("B5()", 0); } }
  static class A5 extends B5 { static { i("A5!", 0); } A5(int v) { super(i("super-arg", v)); i("A5()", 0); } }
  public static String tNewSuper() { new A5(i("arg", 1)); return end(); }

  class A6 { static int s = i("A6!", 0); A6(int v) { i("A6()", 0); } }
  static FxOrderInit outer(String n) { i(n, 0); return new FxOrderInit(); }
  public static String tNewInner() { outer("outer").new A6(i("arg", 1)); return end(); }
  class A7 { static int s = i("A7!", 0); A7(int v) { i("A7()", 0); } }
  static FxOrderInit none(String n) { i(n, 0); return null; }
  public static String tNewInnerNull() {
    try { none("none").new A7(i("arg", 1)); } catch (NullPointerException e) { i("NPE", 0); }
    return end();
  }

  static class A8 { static { i("A8!", 0); } A8(int a, int b) { } }
  public static String tNewAmongOperands() {
    int x = i("left", 1) + new A8(i("a", 1), i("b", 2)).hashCode() * 0 + i("right", 1);
    return end() + x;
  }
  static class A9 { static { i("A9!", 0); } A9(int a) { } int m(int b) { return b; } }
  public static String tNewReceiver() { int x = new A9(i("arg", 1)).m(i("m-arg", 2)); return end() + x; }

  static class A10 { static { i("A10!", 0); } A10(Object o) { } }
  static class C10 { static { i("C10!", 0); } C10(int v) { } }
  public static String tNewNested() { new A10(new C10(i("arg", 1))); return end(); }

  static class A11 { static { i("A11!", 0); } A11(Integer v) { } }
  public static String tNewArgThrows() {
    try { new A11((Integer) (Object) "s"); } catch (ClassCastException e) { i("CCE", 0); }
    return end();
  }
  static class A12 { static { i("A12!", 0); } A12(int v) { } }
  public static String tNewArgConditional() { new A12(seen > 0 ? i("yes", 1) : i("no", 2)); return end(); }
  static class A13 { static { i("A13!", 0); } final int[] v; A13(int... v) { this.v = v; } }
  public static String tNewVarargs() { new A13(i("a", 1), i("b", 2)); return end(); }

  static class S1 { static { i("S1!", 0); } static int m(int v) { return i("m", v); } }
  public static String tStaticCall() { S1.m(i("arg", 1)); return end(); }
  static class S2 { static { i("S2!", 0); } static int f = 5; }
  public static String tStaticStore() { S2.f = i("val", 1); return end() + S2.f; }
  static class S3 { static { i("S3!", 0); } static int f = 5; }
  public static String tStaticCompound() { S3.f += i("val", 1); return end() + S3.f; }
  static class S4 { static { i("S4!", 0); } static int f = 5; }
  public static String tStaticReadRight() { int x = i("left", 1) + S4.f; return end() + x; }
  static class S5 { static { i("S5!", 0); } static int f = 5; }
  public static String tStaticReadLeft() { int x = S5.f + i("right", 1); return end() + x; }
  static class S6 { static { i("S6!", 0); } static int f = 5; }
  static S6 s6(String n) { i(n, 0); return null; }
  public static String tStaticThroughExpression() { int x = s6("expr").f + i("right", 1); return end() + x; }
  static class S7 { static { i("S7!", 0); } static int m(int v) { return i("m", v); } }
  static S7 s7(String n) { i(n, 0); return null; }
  public static String tStaticCallThroughExpression() { int x = s7("expr").m(i("arg", 1)); return end() + x; }
  static class S8 { static { i("S8!", 0); seen = 9; } static int f = 5; }
  public static String tStaticReadAfterRead() { seen = 1; int x = seen * 10 + S8.f; return end() + x; }
  static class S9 { static { i("S9!", 0); seen = 9; } static int m(int v) { return v; } }
  public static String tStaticCallArgRead() { seen = 1; int x = S9.m(seen); return end() + x; }
  static class S10 { static { i("S10!", 0); } static int f = 5; }
  public static String tStaticIncrement() { int x = i("left", 1) + S10.f++; return end() + x + S10.f; }
  static class S11 { static { i("S11!", 0); } static int[] f = {5, 6}; }
  public static String tStaticArrayStore() { S11.f[i("index", 1)] = i("val", 1); return end() + S11.f[1]; }
  static class S12 { static { i("S12!", 0); } static int f = 5; }
  public static String tStaticStoreValue() { int x = S12.f = i("val", 1); return end() + x; }

  interface N1 { Object make(int v); }
  static class R1 { static { i("R1!", 0); } R1(int v) { i("R1()", 0); } }
  public static String tConstructorReference() { N1 n = R1::new; i("made", 0); n.make(i("arg", 1)); return end(); }
  static class R2 { static { i("R2!", 0); } static Object m(int v) { return i("m", v); } }
  public static String tStaticReference() { N1 n = R2::m; i("made", 0); n.make(i("arg", 1)); return end(); }
  static class R3 { static { i("R3!", 0); } }
  public static String tNoInit() {
    R3[] a = new R3[i("dim", 1)]; Object o = "s"; boolean b = o instanceof R3; R3 r = (R3) null; Class<?> c = R3.class;
    return end() + a.length + b + r;
  }
  static class B20 { static { i("B20!", 0); } }
  static class A20 extends B20 { A20(int v) { } }
  public static String tNewSuperOnly() { new A20(i("arg", 1)); return end(); }
  static class A21 { static { i("A21!", 0); } A21(int v) { } }
  static class S21 { static { i("S21!", 0); } static int f = 5; }
  public static String tNewArgInitializes() { new A21(S21.f); return end(); }
  static class A22 { static { i("A22!", 0); } A22(int[] v) { } }
  public static String tNewArgArray() { new A22(new int[i("n", 1)]); return end(); }
  static class A23 { static { i("A23!", 0); } A23(int v) { } }
  public static String tNewArgDivides() { try { new A23(1 / (seen - seen)); } catch (ArithmeticException e) { i("AE", 0); } return end(); }
  static class P24 { int v; }
  static class A24 { static { i("A24!", 0); } A24(int v) { } }
  static P24 p24;
  public static String tNewArgNullField() { try { new A24(p24.v); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  static class A25 { static { i("A25!", 0); } final int v; A25(int v) { this.v = v; } boolean ok() { return v > 0; } }
  public static String tNewInConditions() {
    int n = 0; if (n > 0 || new A25(i("arg", 1)).ok()) i("then", 0); while (new A25(i("w", 1 - n)).ok() && n < 1) n++; return end();
  }
  static class E26 extends RuntimeException { static { i("E26!", 0); } E26(int v) { super("e" + v, null, false, false); } }
  public static String tThrowNew() { try { throw new E26(i("arg", 1)); } catch (E26 e) { i(e.getMessage(), 0); } return end(); }
  static class A27 { static { i("A27!", 0); } A27(int v) { } static A27 make() { return new A27(i("arg", 1)); } }
  public static String tNewInOwnClass() { A27.make(); return end(); }
  static class A28 { static { i("A28!", 0); } A28(int v) { } }
  static A28 make28() { return new A28(i("arg", 1)); }
  public static String tReturnNew() { make28(); N1 n = v -> new A28(i("lambda", v)); n.make(1); return end(); }
  static class A29 { static { i("A29!", 0); seen = 9; } final int v; A29(int v) { this.v = v; } }
  public static String tNewAfterRead() { seen = 1; int x = seen * 10 + new A29(seen).v; return end() + x; }
  class I30 { I30(int v) { i("I30()", 0); } }
  static class X30 extends I30 { X30(FxOrderInit o) { o.super(i("arg", 1)); } }
  public static String tSuperOuterNull() { try { new X30(null); } catch (NullPointerException e) { i("NPE", 0); } return end(); }

  // a superinterface that declares a default method is initialized with the class (12.4.1)
  interface I31 { int K = i("I31!", 6); default int g() { return 1; } }
  static class A31 implements I31 { A31(int v) { } }
  public static String tNewLoudInterface() { new A31(i("arg", 1)); return end(); }
  interface I32 { int K = i("I32!", 6); default int g() { return 1; } }
  static class A32 implements I32 { static int id(int v) { i("id", 0); return v; } }
  public static String tStaticLoudInterface() { int r = A32.id(i("arg", 1)); return end() + r; }
}
