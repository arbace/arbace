package j2g.fixtures;

/** rv-java-left, row 10: null receivers, null arrays and class initialization, each step's answer from the JLS (15.12.4, 15.13.3,
 *  15.11.1, 15.10.4, 15.26.1, 15.26.2, 12.4.1) and JVMS 5.5 (invokestatic and putstatic initialize the declaring class). */
public class RvNull {
  static StringBuilder log = new StringBuilder();
  static int seen = 1;
  static int zero = 0;
  static int i(String n, int v) { log.append(n).append(' '); return v; }
  static String end() { String s = log.toString(); log.setLength(0); return s; }

  static class O {
    int f = 1; volatile int vf = 1;
    long lm(int a) { return a; } double dm(int a) { return a; } Object om(int a, int b) { return a; } int im(int a) { return a; }
  }
  static O nul(String n) { i(n, 0); return null; }
  static Integer nulInt() { i("ni", 0); return null; }

  // 15.12.4.2, then 15.12.4.4: the arguments, then the null receiver
  public static String tNullLongCall() { try { long x = nul("r").lm(i("a", 1)); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullDoubleCall() { try { double x = nul("r").dm(i("a", 1)); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullTwoArgs() { try { nul("r").om(i("a", 1), i("b", 2)); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullCallArgThrows() {
    try { nul("r").im(i("a", 1) / zero); } catch (ArithmeticException e) { i("AE", 0); } catch (NullPointerException e) { i("NPE", 0); } return end();
  }
  // the first argument's unboxing throws (5.1.8) before the second is evaluated
  public static String tNullUnboxArg() { try { nul("r").om(nulInt(), i("b", 2)); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullHostCall() { String s = null; try { s.indexOf(i("a", 1)); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullInterfaceCall() {
    java.util.function.IntUnaryOperator f = null; try { f.applyAsInt(i("a", 1)); } catch (NullPointerException e) { i("NPE", 0); } return end();
  }
  // 15.13.3: a bound method reference's null receiver throws when the reference is evaluated
  public static String tNullMethodRef() {
    try { java.util.function.IntSupplier s = nul("r")::hashCode; i("made", 0); } catch (NullPointerException e) { i("NPE", 0); } return end();
  }
  // 15.26.2: a compound store's field read throws before the right side; 15.26.1: a simple store's after it
  public static String tNullFieldCompound() { try { nul("r").f += i("v", 1); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullFieldStore() { try { nul("r").f = i("v", 1); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullVolatileStore() { try { nul("r").vf = i("v", 1); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullHostFieldStore() {
    java.io.StreamTokenizer t = null; try { t.ttype = i("v", 1); } catch (NullPointerException e) { i("NPE", 0); } return end();
  }
  public static String tNullHostFieldRead() {
    java.io.StreamTokenizer t = null; try { int x = t.ttype + i("v", 1); } catch (NullPointerException e) { i("NPE", 0); } return end();
  }
  // 15.10.4: the index, then the null array
  public static String tNullLongArray() { long[] a = null; try { long x = a[i("i", 0)]; } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullDoubleArray() { double[] a = null; try { double x = a[i("i", 0)]; } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullObjectArray() { String[] a = null; try { String x = a[i("i", 0)]; } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullArrayIndexThrows() {
    int[] a = null; try { int x = a[i("i", 1) / zero]; } catch (ArithmeticException e) { i("AE", 0); } catch (NullPointerException e) { i("NPE", 0); } return end();
  }
  // 15.26.2: the array, the index, then the null check, before the right side
  public static String tNullArrayCompound() { int[] a = null; try { a[i("i", 0)] += i("v", 1); } catch (NullPointerException e) { i("NPE", 0); } return end(); }
  public static String tNullArrayIncrement() { int[] a = null; try { a[i("i", 0)]++; } catch (NullPointerException e) { i("NPE", 0); } return end(); }

  // 12.4.1 and JVMS 5.5: putstatic and invokestatic initialize after the value and the arguments
  static class V1 { static { i("V1!", 0); seen = 9; } static volatile int f = 5; }
  public static String tStaticVolatileStore() { seen = 1; V1.f = seen; return end() + V1.f; }
  static class V2 { static { i("V2!", 0); } static volatile int f = 5; }
  public static String tStaticVolatileRead() { int x = i("left", 1) + V2.f; return end() + x; }
  static class T1 { static { i("T1!", 0); } static int m(int v) { return v; } static int f = 5; }
  public static String tStaticCallArgThrows() { try { T1.m(i("a", 1) / zero); } catch (ArithmeticException e) { i("AE", 0); } int x = T1.f; return end() + x; }
  static class T2 { static { i("T2!", 0); } static int f = 5; }
  public static String tStaticStoreValueThrows() { try { T2.f = i("v", 1) / zero; } catch (ArithmeticException e) { i("AE", 0); } int x = T2.f; return end() + x; }
  static class T3 { static { i("T3!", 0); } static long m(int v) { return v; } }
  public static String tStaticLongCall() { long x = T3.m(i("a", 1)); return end() + x; }
  static class T4 { static { i("T4!", 0); } static double d(int v) { return v; } }
  public static String tStaticDoubleCall() { double x = T4.d(i("a", 1)); return end() + x; }
  static class T5 { static { i("T5!", 0); seen = 9; } static long f = 5; }
  public static String tStaticLongStore() { seen = 1; T5.f = seen; return end() + T5.f; }
  static class T6 { static { i("T6!", 0); seen = 9; } static double f = 5; }
  public static String tStaticDoubleStore() { seen = 1; T6.f = seen; return end() + T6.f; }
  static class T7 { static { i("T7!", 0); seen = 9; } static int f = 5; }
  public static String tStaticStoreReadsStatic() { seen = 1; T7.f = seen; return end() + T7.f; }
  // invokestatic initializes the class that declares the method resolved (JVMS 5.5), not the class named
  static class B8 { static { i("B8!", 0); } static int m(int v) { return v; } }
  static class T8 extends B8 { static { i("T8!", 0); } }
  public static String tStaticInherited() { int x = T8.m(i("a", 1)); return end() + x; }
}
