// A try whose finally always leaves, comparisons a float cast decides, a string literal cast through Object, a local class with a $.
package lay;
class Tr {
  static int n; static StringBuilder t = new StringBuilder();
  static char a(int k) { try { if (k == 1) return 'q'; n++; } catch (RuntimeException e) { n += 5; t.append(n); } finally { throw new IllegalStateException("f"); } }
  static int b(int k) { try { t.append(k); } finally { if (k > 1) return n; else return -k; } }
  static int b2(int k) { try { try { t.append(k); } finally { n++; } } finally { return k; } }
  static int b3(int k) { try { return 7 / k; } finally { return k; } }
  static int b4(int k) { try { return t.length(); } finally { n++; } }
  static Object c(int k) { try { java.util.function.IntSupplier s = () -> n++; new Tr(); return s.getAsInt(); } finally { return new Object() { int z() { return n++; } }.z(); } }
  static java.util.function.IntSupplier d(int k) { try { return () -> n++; } finally { throw new Error(); } }
  static String e() { try { return "" + (Integer) (Object) "s"; } catch (ClassCastException x) { return "cce"; } }
  static String f(String s) { try { return "" + (Integer) (Object) s + (Integer) (Object) (s + "a"); } catch (ClassCastException x) { return "cce"; } }
  static Object g() { return (Comparable<String>) "a"; }
  static double p; static double dd() { return 7; } static long ll() { return 16777217L; } static float ff() { return 16777216f; }
  static boolean cmp(double d, long l) { return (float) d == ff() || (float) dd() == ff() || ff() == (float) p || (float) dd() < (float) l || l == ff() || ll() == ff() || (float) ll() > (float) l || (float) l == l; }
  static String h(int k) { record D$E(int z) {} return new D$E(k).toString(); }
}
