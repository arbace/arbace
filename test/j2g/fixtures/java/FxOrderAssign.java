package j2g.fixtures;

/** The order of an assignment's operands, checks and store (JLS 15.26, 15.14, 15.15). */
public class FxOrderAssign {
  static StringBuilder log = new StringBuilder();
  static int[] a = {1, 2, 3};
  static int s = 1;
  static String str = "p";
  static FxOrderAssign one = new FxOrderAssign();
  int x = 1;
  long lx = 1;
  String sx = "f";
  FxOrderAssign next;
  int[] ia = {1, 2, 3};
  static int i(String n, int v) { log.append(n).append(' '); return v; }
  static int put(String n, int at, int v) { log.append(n).append(' '); a[at] = v; return at; }
  static int[] arr(String n) { i(n, 0); return a; }
  static int[] noarr(String n) { i(n, 0); return null; }
  static FxOrderAssign obj(String n) { i(n, 0); return one; }
  static FxOrderAssign noobj(String n) { i(n, 0); return null; }
  static int boom(String n) { i(n, 0); throw new IllegalStateException(n); }
  static Object val(String n, Object o) { i(n, 0); return o; }
  static void reset() { a = new int[] {1, 2, 3}; s = 1; one = new FxOrderAssign(); str = "p"; }
  static String end() { String r = log.toString(); log.setLength(0); return r; }
  static String all() { return end() + a[0] + a[1] + a[2] + "," + s + "," + one.x + "," + one.sx + "," + str; }

  public static String tIndexThenElement() { reset(); a[put("i", 0, 9)] = a[0] + i("v", 1); return all(); }
  public static String tIndexThenElementAlone() { reset(); a[put("i", 0, 9)] = a[0]; return all(); }
  public static String tIndexThenField() { reset(); a[setx("i", 1)] = one.x; return all(); }
  static int setx(String n, int v) { i(n, 0); one.x = 8; s = 8; return v; }
  public static String tIndexThenStatic() { reset(); a[setx("i", 1)] = s; return all(); }
  public static String tOperandsInOrder() { reset(); arr("a")[i("i", 1)] = i("v", 5); return all(); }
  public static String tArrayReassignedByIndex() { reset(); int[] old = a; a[swap("i")] = 5; return all() + old[1]; }
  static int swap(String n) { i(n, 0); a = new int[] {7, 7, 7}; return 1; }
  public static String tArrayReassignedByValue() { reset(); int[] old = a; a[1] = swap("v"); return all() + old[1]; }
  public static String tNullArrayValueRuns() {
    reset(); try { noarr("a")[i("i", 1)] = i("v", 5); } catch (NullPointerException e) { i("NPE", 0); } return all();
  }
  public static String tNullArrayValueThrows() {
    reset(); try { noarr("a")[i("i", 1)] = boom("v"); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tNullLocalArrayValueThrows() {
    reset(); int[] n = null; try { n[0] = boom("v"); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tNullLocalArrayValueRuns() {
    reset(); int[] n = null; try { n[0] = i("v", 1); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tBoundsValueThrows() {
    reset(); try { arr("a")[i("i", 9)] = boom("v"); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tBoundsValueRuns() {
    reset(); try { arr("a")[i("i", 9)] = i("v", 1); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tBoundsLocalValueRuns() {
    reset(); int[] b = a; int k = 9; try { b[k] = i("v", 1); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tBoundsAsValue() {
    reset(); int q = 0; try { q = arr("a")[i("i", 9)] = i("v", 1); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all() + q;
  }
  public static String tCastBeforeNullStore() {
    reset(); String[] n = null; try { n[i("i", 0)] = (String) val("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tStoreCheckLast() {
    reset(); Object[] n = new String[1]; try { n[i("i", 0)] = val("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); }
    try { n[i("i", 3)] = val("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tUnboxBeforeStore() {
    reset(); try { noarr("a")[i("i", 0)] = (Integer) val("v", null); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tChained() { reset(); a[put("i", 1, 4)] = arr("b")[put("j", 2, 6)] = i("v", 5); return all(); }
  public static String tDivideBeforeStore() {
    reset(); try { noarr("a")[i("i", 0)] = i("v", 1) / i("w", 0); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }

  public static String tCompoundReadsFirst() { reset(); a[i("i", 1)] += put("v", 1, 9); return all(); }
  public static String tCompoundNullArray() {
    reset(); try { noarr("a")[i("i", 1)] += i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tCompoundNullLocalArray() {
    reset(); int[] n = null; try { n[1] += i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tCompoundBounds() {
    reset(); try { arr("a")[i("i", 9)] += i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tCompoundValueThrows() {
    reset(); try { a[i("i", 1)] += boom("v"); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tCompoundString() {
    reset(); String[] t = {"p", "q"}; t[i("i", 1)] += i("v", 5) + t[1]; return all() + t[1];
  }
  static String sets(String[] t, String n) { i(n, 0); t[0] = "changed"; return n; }
  public static String tCompoundStringReadsFirst() { reset(); String[] t = {"p", "q"}; t[0] += sets(t, "v"); return all() + t[0]; }
  static StringBuilder sb = new StringBuilder();
  static Object more(String n) { i(n, 0); sb.append("+"); return n; }
  public static String tCompoundStringOfObject() { reset(); Object[] t = {sb = new StringBuilder("b")}; String r = "" + t[0] + more("v"); return all() + r; }
  public static String tCompoundNarrow() { reset(); byte[] b = {120}; b[i("i", 0)] += i("v", 10); short h = 1; h += i("w", 70000); return all() + b[0] + "," + h; }
  public static String tCompoundShift() { reset(); a[i("i", 1)] <<= i("v", 33); long l = 1; l <<= i("w", 33); return all() + l; }
  public static String tElementIncrement() { reset(); int r = arr("a")[i("i", 1)]++ + a[1]; int q = ++arr("b")[i("j", 1)] + a[1]; return all() + r + "," + q; }
  public static String tIncrementNull() {
    reset(); try { noarr("a")[i("i", 1)]++; } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }

  public static String tCompoundArrayFirst() { reset(); int[] old = a; a[swap("i")] += 5; return all() + old[1]; }
  public static String tIncrementArrayFirst() { reset(); int[] old = a; a[swap("i")]++; return all() + old[1]; }
  public static String tCompoundFieldArrayFirst() { reset(); FxOrderAssign old = one; one.ia[swapia("i")] += 5; return all() + old.ia[1] + one.ia[1]; }
  static int swapia(String n) { i(n, 0); one = new FxOrderAssign(); return 1; }

  static int setone(String n, int v) { i(n, 0); one.x = v; return v; }
  public static String tFieldStore() { reset(); obj("o").x = i("v", 5); return all(); }
  static FxOrderAssign swapone(String n) { i(n, 0); one = new FxOrderAssign(); one.x = 77; return one; }
  public static String tFieldStoreTargetFirst() { reset(); FxOrderAssign old = one; one.x = swapone("v").x + 1; return all() + old.x; }
  public static String tFieldStoreNullValueRuns() {
    reset(); try { noobj("o").x = i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tFieldStoreNullValueThrows() {
    reset(); try { noobj("o").x = boom("v"); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tFieldStoreNullPathValueRuns() {
    reset(); try { one.next.x = i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tFieldStoreNullPathDeep() {
    reset(); try { one.next.next.x = i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tFieldCompoundReadsFirst() { reset(); obj("o").x += setone("v", 9); return all(); }
  public static String tFieldCompoundNull() {
    reset(); try { noobj("o").x += i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  public static String tFieldCompoundString() { reset(); obj("o").sx += i("v", 5); return all(); }
  public static String tFieldIncrement() { reset(); int r = obj("o").x++ + one.x; return all() + r; }
  public static String tFieldAsValue() { reset(); int r = obj("o").x = i("v", 5); return all() + r; }
  public static String tFieldAsValueNull() {
    reset(); int r = 0; try { r = noobj("o").x = i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all() + r;
  }
  public static String tFieldArrayStore() { reset(); obj("o").ia[i("i", 1)] = i("v", 5); return all() + one.ia[1]; }
  public static String tFieldArrayStoreNull() {
    reset(); try { noobj("o").ia[i("i", 1)] = i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all();
  }
  static int sets(String n, int v) { i(n, 0); s = v; return v; }
  public static String tStaticCompoundReadsFirst() { reset(); s += sets("v", 9); return all(); }
  static String setstr(String n) { i(n, 0); str = "changed"; return n; }
  public static String tStaticStringCompound() { reset(); str += setstr("v"); return all(); }

  public static String tLocals() {
    reset(); int k = 0; int[] b = {0, 0, 0, 0}; b[k++] = k; b[k] = k = 2; k = k++ + k; b[k = 3] = k; int z = k; z += (z = 10) + z;
    return all() + b[0] + b[1] + b[2] + b[3] + "," + k + "," + z;
  }
  public static String tLocalArrayReassigned() {
    reset(); int[] b = {1, 1}, c = b; b[0] = (b = new int[] {5, 5})[1] + 1; return all() + b[0] + c[0];
  }
  public static String tLocalObjectReassigned() {
    reset(); FxOrderAssign p = one, q = p; p.x = (p = new FxOrderAssign()).x + 41; return all() + p.x + "," + q.x;
  }
  public static String tLocalCompoundCall() { reset(); int k = 1; k += i("v", (k = 5) + k); return all() + k; }
  static class Open { int f = 1; volatile int vf = 1; }
  static class Sub extends Open { int g; }
  public static String tFieldStoreNullOpen() {
    reset(); Open p = s > 0 ? null : new Sub(); try { p.f = i("v", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); }
    int r = 0; try { r = p.f = i("w", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); }
    try { p.vf = i("x", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); }
    try { p.f += i("y", 5); } catch (RuntimeException e) { i(e.getClass().getSimpleName(), 0); } return all() + r;
  }

  // the array is read before an index that reassigns it without a call, new or = of its own (15.26.2): a class's initialization, a
  // string made of an object, a record pattern's accessor
  static int[] other = {10, 20, 30};
  static void takeother() { a = other; }
  static class First { static int at; static { at = 1; takeother(); } }
  static class Second { static int at; static { at = 1; takeother(); } }
  static class Third { static final int AT = 1; static { takeother(); } }
  static class Named { public String toString() { takeother(); return "t"; } }
  record Point(int x) { public int x() { takeother(); return x; } }
  static String both(int[] old) { String r = old[0] + "" + old[1] + old[2] + " " + other[0] + other[1] + other[2]; other = new int[] {10, 20, 30}; return end() + r; }
  public static String tIndexInitializes() { reset(); int[] old = a; a[First.at] += 5; return both(old); }
  public static String tIndexInitializesInc() { reset(); int[] old = a; int v = a[Second.at]++; return v + " " + both(old); }
  public static String tIndexConstant() { reset(); a[Third.AT] += 5; return all(); }
  public static String tIndexToString() { reset(); int[] old = a; Named t = new Named(); a[("" + t) == null ? 1 : 0] += 5; return both(old); }
  public static String tIndexToStringAssigned() { reset(); int[] old = a; Named t = new Named(); String q = "q"; a[(q += t) == null ? 1 : 0] -= 5; return q + both(old); }
  public static String tIndexRecordPattern() { reset(); int[] old = a; Object x = new Point(2); a[x instanceof Point(int y) ? y : 0] += 5; return both(old); }
  public static String tIndexOfLiterals() {
    reset(); Object x = null; int y = 2; a[x == null ? 1 : 0] += 5; a[x != null ? 1 : y]++; int v = a[x == null ? 0 : 1]--; --a[x == null ? y > 1 ? 2 : 1 : 0]; return all() + v;
  }
  // an array no index can change is read in its place
  static final int[] kept = {1, 2, 3};
  public static String tIndexOfKept() { kept[i("i", 1)] += i("v", 4); int[] b = {1, 2}; b[i("j", 1)]++; return end() + kept[1] + b[1]; }
  // an int shifted by a long: the distance's low five bits (15.19)
  static int shifted;
  public static String tShiftByLong() {
    shifted = -8; shifted >>>= 1L << 32 | 1; int l = 3; long d = (1L << 33) + 2; l <<= d; int r = -100 >> d; short h = -9; h >>= d; long q = 1L << d;
    return shifted + " " + l + " " + r + " " + h + " " + q + " " + (5 << 0x100000001L);
  }
}
