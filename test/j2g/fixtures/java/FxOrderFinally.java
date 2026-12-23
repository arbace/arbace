package j2g.fixtures;

/** What a finally sees when a jump leaves its try (JLS 14.14.1.3, 14.16, 14.17, 14.20.2). */
public class FxOrderFinally {
  static StringBuilder log = new StringBuilder();
  static int f = 0;
  static void p(Object o) { log.append(o).append(' '); }
  static String end() { String r = log.toString(); log.setLength(0); return r; }
  static int step(String n) { p(n); return 1; }

  public static String tContinue() { for (int i = 0; i < 3; i++) { try { if (i >= 0) continue; p("no"); } finally { p(i); } p("after"); } return end(); }
  public static String tContinueTwo() {
    for (int i = 0, j = 10; i < 3; i++, j--) { try { if (i != 1) continue; p("one"); } finally { p(i + ":" + j); } p("after"); } return end();
  }
  public static String tBreak() { for (int i = 0; i < 3; i++) { try { if (i == 1) break; p("body"); } finally { p(i); } } return end(); }
  public static String tLabelled() {
    outer: for (int i = 0; i < 3; i++) { for (int j = 0; j < 3; j++) { try { if (j == 1) continue outer; if (i == 2) break outer; } finally { p(i + ":" + j); } } p("no"); }
    return end();
  }
  public static String tLabelledOutside() {
    outer: for (int i = 0; i < 3; i++) { try { for (int j = 0; j < 3; j++) { if (j == i) continue outer; p(j); } } finally { p("f" + i); } p("fell"); }
    return end();
  }
  public static String tNested() {
    for (int i = 0; i < 3; i++) { try { try { if (i < 2) continue; } finally { p("in" + i); } p("mid"); } finally { p("out" + i); } } return end();
  }
  public static String tFinallyContinues() {
    for (int i = 0; i < 4; i++) { try { if (i == 1) break; if (i == 2) throw new IllegalStateException(); p("b" + i); } finally { p(i); if (i < 3) continue; } p("end"); } return end();
  }
  public static String tFinallyBreaks() {
    for (int i = 0; i < 4; i++) { try { if (i < 9) continue; p("no"); } finally { p(i); if (i == 1) break; } } return end();
  }
  public static String tFinallyThrows() {
    try { for (int i = 0; i < 4; i++) { try { if (i < 9) continue; p("no"); } finally { p(i); if (i == 1) throw new IllegalStateException("t" + i); } } } catch (IllegalStateException e) { p(e.getMessage()); } return end();
  }
  public static String tContinueInCatch() {
    for (int i = 0; i < 3; i++) { try { throw new IllegalStateException("t" + i); } catch (IllegalStateException e) { p(e.getMessage()); if (i < 2) continue; p("last"); } finally { p(i); } p("after"); } return end();
  }
  public static String tCatchAlone() {
    for (int i = 0; i < 3; i++) { try { if (i == 1) continue; if (i == 2) throw new IllegalStateException(); } catch (IllegalStateException e) { p("c" + i); continue; } p(i); } return end();
  }
  public static String tForEach() { for (int v : new int[] {5, 6, 7}) { try { if (v == 6) continue; p("b"); } finally { p(v); } p("a"); } return end(); }
  static class Words implements Iterable<String> {
    public java.util.Iterator<String> iterator() {
      return new java.util.Iterator<String>() {
        int at = 0;
        public boolean hasNext() { return at < 3; }
        public String next() { return "xyz".substring(at++, at); }
      };
    }
  }
  public static String tForEachList() {
    for (String v : new Words()) { try { if (v.equals("y")) continue; p("b"); } finally { p(v); } p("a"); } return end();
  }
  public static String tWhile() { int i = 0; while (i < 3) { i++; try { if (i == 2) continue; p("b"); } finally { p(i); } p("a"); } return end(); }
  public static String tDoWhile() { int i = 0; do { i++; try { if (i == 2) continue; p("b"); } finally { p(i); } p("a"); } while (i < 3); return end(); }
  public static String tSwitch() {
    for (int i = 0; i < 4; i++) { try { switch (i) { case 0: continue; case 1: break; case 2: p("two"); continue; default: p("d"); } p("s"); } finally { p(i); } } return end();
  }
  public static String tSynchronized() { Object o = new Object(); for (int i = 0; i < 3; i++) { try { synchronized (o) { if (i == 1) continue; p("l"); } } finally { p(i); } } return end(); }
  static class Res implements AutoCloseable { final int n; Res(int n) { this.n = n; p("open" + n); } public void close() { p("close" + n); } }
  public static String tResources() { for (int i = 0; i < 3; i++) { try (Res r = new Res(i); Res q = new Res(i + 10)) { if (i == 1) continue; p("b"); } finally { p(i); } p("a"); } return end(); }

  static int ret() { int x = 1; try { return x; } finally { x = 2; p(x); } }
  static int retField() { f = 1; try { return f; } finally { f = 2; } }
  static int retCall() { try { return step("value"); } finally { p("fin"); } }
  static int retLoop() { for (int i = 0; ; i++) { try { if (i == 2) return i; continue; } finally { p(i); } } }
  static int retOver() { for (int i = 0; ; i++) { try { return i; } finally { p(i); if (i < 2) continue; } } }
  public static String tReturn() { int r = ret() * 10000 + retField() * 1000 + retCall() * 100 + retLoop() * 10 + retOver(); return end() + r + f; }

  // the update of the loop runs after the finally (14.14.1.3)
  public static String tUpdateCalls() { for (int i = 0; i < 3; i += step("step")) { try { if (i < 9) continue; p("no"); } finally { p(i); } } return end(); }
  public static String tUpdateReadsField() { f = 1; int n = 0; for (int i = 0; i < 6; i += f) { try { if (n++ > 9) break; if (n < 99) continue; p("no"); } finally { p(i); f = 2; } } return end(); }
  public static String tUpdateThrows() {
    int z = 0; try { for (int i = 1; i < 6; i = i / z) { try { if (i < 9) continue; p("no"); } finally { p("f" + i); } } } catch (ArithmeticException e) { p("AE"); } return end();
  }
  public static String tVariableAssigned() { for (int i = 0; i < 6; i++) { if (i == 1) i++; try { if (i < 9) continue; p("no"); } finally { p(i); } } return end(); }
  public static String tVariableAssignedByFinally() { for (int i = 0; i < 6; i++) { try { if (i < 9) continue; p("no"); } finally { p(i); i++; } } return end(); }
  public static String tUpdateField() { for (f = 0; f < 3; f++) { try { if (f < 9) continue; p("no"); } finally { p(f); } } return end(); }
  public static String tUpdateFieldLabelled() { outer: for (f = 0; f < 3; f++) { try { for (;;) { if (f < 9) continue outer; p("no"); } } finally { p(f); } } return end(); }
  public static String tUpdateFieldTwo() { for (f = 0; f < 4; f++, p("u")) { try { if (f == 1) continue; p("b"); } finally { p(f); } p("a"); } return end(); }

  // the value of a jump is computed before the finally
  static int yields(int k) { return switch (k) { case 0 -> { f = 1; try { yield f; } finally { f = 2; } } default -> 9; }; }
  public static String tYield() { int r = yields(0) * 10 + yields(1); return end() + r + f; }
  static boolean lost() { while (true) { try { throw new IllegalStateException(); } finally { break; } } return true; }
  public static String tExceptionLost() { boolean r = lost(); return end() + r; }
  public static String tTwoLoopsTwoFinallies() {
    outer: for (int i = 0; i < 3; i++) { try { for (int j = 0; j < 3; j++) { try { if (j == i) continue outer; if (j < 5) continue; p("no"); } finally { p(i + ":" + j); } } } finally { p("f" + i); } p("fell"); }
    return end();
  }
  public static String tFinallyLoops() {
    for (int i = 0; i < 2; i++) { try { if (i < 9) continue; p("no"); } finally { for (int j = 0; j < 3; j++) { try { if (j == 1) continue; p("b"); } finally { p(i + ":" + j); } } } } return end();
  }

  // the update runs after the finally, whatever it reads: the variable the body or the finally assigned, a local, an element, a field
  public static String tMutatedBeforeContinue() { for (int i = 0; i < 6; i++) { try { if (i == 1) { i = 3; continue; } p("b"); } finally { p(i); } p("a"); } return end(); }
  public static String tMutatedInFinally() {
    for (int i = 0, j = 9; i < 6; i += 2, j -= i) { try { if (i == 2) { j++; continue; } p("b"); } finally { p(i + ":" + j); j--; if (i == 2) i--; } p("a"); } return end();
  }
  public static String tUpdateLocalOfFinally() { int k = 0; for (int i = 0; i < 9; i += k) { try { if (i < 9) continue; p("no"); } finally { k++; p(i); } } return end(); }
  public static String tUpdateArray() { int[] b = {0}; for (int i = 0; i < 9; i += b[0]) { try { if (i < 9) continue; p("no"); } finally { b[0]++; p(i); } } return end(); }
  static class Node { final int v; Node next; Node(int v, Node n) { this.v = v; next = n; } }
  public static String tNodesUnlink() {
    Node h = new Node(1, new Node(2, new Node(3, null))); int k = 0;
    for (Node n = h; n != null && k < 9; n = n.next) { k++; try { if (n.v < 9) continue; p("no"); } finally { p(n.v); if (n.v == 1) n.next = n.next.next; } } return end();
  }

  // a continue to an outer loop out of an inner one of the same shape; the finally's own continue; what the update throws, which no
  // catch of the body may take
  public static String tDeepLabels() {
    a: for (int i = 0; i < 3; i++) {
      b: for (int j = 0; j < 3; j++) {
        try {
          for (int k = 0; k < 3; k++) { try { if (k == 1) { if (j == 1) continue a; continue b; } p("k" + k); } finally { p(i + "" + j + "" + k); } }
        } finally { p("j" + j + i); }
      }
      p("no");
    }
    return end();
  }
  public static String tFinallyOverridesContinue() {
    int n = 0;
    a: for (int i = 0; i < 3; i++) { for (int j = 0; j < 3; j++) { try { if (j == 0) continue a; } finally { p(i + ":" + j); if (n++ < 2) continue; } p("x"); } }
    return end() + n;
  }
  public static String tDeepField() {
    a: for (f = 0; f < 3; f++) { for (int j = 0; j < 3; j += f + 1) { try { if (j == f) continue a; if (j < 9) continue; p("no"); } finally { p(f + ":" + j); } } p("fell"); }
    return end();
  }
  public static String tUpdateNotCaught() {
    int z = 0; try { for (int i = 1; i < 6; i = i / z) { try { if (i < 9) continue; p("no"); } catch (ArithmeticException e) { p("caught"); break; } p("no2"); } }
    catch (ArithmeticException e) { p("AE"); } return end();
  }
  public static String tUpdateNotCaughtField() {
    Node h = new Node(1, null); try { for (Node n = h, m = h; n != null || m != null; n = n.next, m = n.next) { try { if (n.v < 9) continue; p("no"); } catch (NullPointerException e) { p("caught"); break; } p("no2"); } }
    catch (NullPointerException e) { p("NPE"); } return end();
  }
  public static String tDoInDo() {
    int i = 0, j; a: do { j = 0; do { try { if (j == 1) continue a; if (j < 9) continue; p("no"); } finally { p(i + ":" + j); } } while (j++ < 2); p("fell"); } while (i++ < 2); return end();
  }
  public static String tPatternFor() {
    Object o = "a"; for (int n = 0; o instanceof String t && n < 4; o = n > 2 ? null : t + n, n++) { try { if (n < 2) continue; p("b" + t); } finally { p(t); } p("a"); } return end();
  }
  public static String tBreakBesideContinue() {
    for (int i = 0; i < 9; i++) { try { if (i == 1) continue; if (i == 3) break; p("b"); } finally { p(i); } switch (i) { case 0: continue; case 2: p("two"); break; default: p("no"); } p("e"); } return end();
  }
  public static String tNoCondition() { for (int i = 0; ; i++) { try { if (i < 2) continue; if (i == 3) break; p("b"); } finally { p(i); } p("e"); } return end(); }

  // an update that unboxes may throw, and one that runs a call may throw what it does not declare: no catch of the body takes either
  static Integer box = 1;
  public static String tUnboxAssign() {
    Integer b = 1; try { for (int i = 0; i < 3; i = b) { try { b = null; if (i < 9) continue; } catch (NullPointerException e) { p("caught"); break; } } } catch (NullPointerException e) { p("NPE"); } return end();
  }
  public static String tUnboxPlus() {
    Integer b = null; try { for (int i = 0; i < 3; i += b) { try { if (i < 9) continue; } catch (NullPointerException e) { p("caught"); break; } } } catch (NullPointerException e) { p("NPE"); } return end();
  }
  public static String tUnboxField() {
    box = null; try { for (int i = 0; i < 3; i += box) { try { if (i < 9) continue; } catch (NullPointerException e) { p("caught"); break; } } } catch (NullPointerException e) { p("NPE"); } return end();
  }
  static class Checked extends Exception { }
  @SuppressWarnings("unchecked") static <T extends Throwable> void raise(Throwable t) throws T { throw (T) t; }
  static int undeclared() { FxOrderFinally.<RuntimeException>raise(new Checked()); return 1; }
  static void declares(int i) throws Checked { if (i > 9) throw new Checked(); }
  public static String tUpdateThrowsUndeclared() {
    try { for (int i = 0; i < 3; i += undeclared()) { try { declares(i); if (i < 9) continue; } catch (Checked e) { p("caught"); break; } } } catch (Throwable e) { p(e instanceof Checked ? "C" : "no"); } return end();
  }
  // a division by zero of a primitive local alone throws
  public static String tUpdateDividesByZero() {
    int z = 0; try { for (int i = 1; i < 6; i /= z) { try { if (i < 9) continue; } catch (ArithmeticException e) { p("caught"); break; } } } catch (ArithmeticException e) { p("AE"); } return end();
  }
  public static String tUpdateRemainderOfZero() {
    int z = 0; try { for (int i = 1; i < 6; i %= z) { try { if (i < 9) continue; } catch (ArithmeticException e) { p("caught"); break; } } } catch (ArithmeticException e) { p("AE"); } return end();
  }

  // the update runs when the monitor a continue left is free again (14.19)
  static final Object LOCK = new Object();
  public static String tMonitorFree() {
    for (int i = 0; i < 3; p("h" + Thread.holdsLock(LOCK)), i++) { synchronized (LOCK) { if (i < 2) continue; p("in"); } p("e"); } return end();
  }
  public static String tMonitorFreeLabelled() {
    o: for (int i = 0; i < 2; p("h" + Thread.holdsLock(LOCK)), i++) { for (int j = 0; j < 2; j++) { synchronized (LOCK) { if (j == 1) continue o; } } } return end();
  }
  public static String tResourcesAlone() {
    for (int i = 0; i < 3; i += step("u")) { try (Res r = new Res(i); Res q = new Res(i + 10)) { if (i == 1) continue; p("b"); } p("a"); } return end();
  }

  // the program's own labels by the name of the converter's (for_body): around the loop, a block's, within it; two such loops
  static Object nx(Object x, int n) { p("nx" + n); return n < 3 ? x : null; }
  public static String tLabelOfLoop() {
    int n = 0;
    for_body: for (int i = 0; i < 3; i += step("U")) {
      for (Object y = "u"; y instanceof String u; y = nx(u, n), n++) { try { if (n == 1) break for_body; if (n < 9) continue; p("no"); } finally { p("g" + n); } p("t"); }
      p("e");
    }
    return end();
  }
  public static String tLabelOfBlock() {
    int n = 0;
    for_body: { for (Object y = "u"; y instanceof String u; y = nx(u, n), n++) { try { if (n == 1) break for_body; if (n < 9) continue; p("no"); } finally { p("g" + n); } p("t"); } p("no"); }
    return end();
  }
  public static String tLabelWithin() {
    int n = 0;
    o: for (Object x = "s"; x instanceof String t; x = nx(t, n), n++) {
      for_body: for (int i = 0; i < 2; i++) { try { if (n == 1) continue o; if (n == 0) continue for_body; } finally { p("f" + n + i); } p("i"); }
      p("e");
    }
    return end();
  }
  public static String tPatternForInAnother() {
    int n = 0;
    for (Object x = "s"; x instanceof String t; x = nx(t + n, n), n++) {
      int k = 0;
      try { for (Object y = t; y instanceof String u; y = nx(u, k), k++) { try { if (k == 1) continue; p("b" + u); } finally { p("g" + k); } p("i"); } if (n == 1) continue; p("m"); } finally { p("f" + n); }
      p("e");
    }
    return end();
  }
}
