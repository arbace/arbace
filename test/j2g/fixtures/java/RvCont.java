package j2g.fixtures;

/** rv-java-left, row 11: a continue out of a try with a finally, the finally seeing the turn's own values (JLS 14.20.2, 14.14.1.3),
 *  read by this branch's repr/java (the update inside the try, as (continue ARG)). */
public class RvCont {
  static StringBuilder log = new StringBuilder();
  static void p(Object o) { log.append(o).append(' '); }
  static String end() { String r = log.toString(); log.setLength(0); return r; }

  // the finally's own continue replaces the try's: its values are the loop's next ones
  public static String tFinallyContinueOverrides() {
    for (int i = 0; i < 30; i++) { try { if (i >= 0) continue; } finally { p(i); i += 10; continue; } } return end();
  }
  public static String tFinallyThrowDropsContinue() {
    try { for (int i = 0; i < 3; i++) { try { if (i >= 0) continue; } finally { if (i == 1) throw new IllegalStateException("x" + i); p(i); } } }
    catch (IllegalStateException e) { p(e.getMessage()); } return end();
  }
  public static String tContinueInCatch() {
    for (int i = 0; i < 3; i++) { try { throw new IllegalStateException(); } catch (IllegalStateException e) { continue; } finally { p(i); } } return end();
  }
  public static String tContinueInSwitch() {
    for (int i = 0; i < 3; i++) { try { switch (i) { case 1: continue; default: p("d" + i); } } finally { p(i); } } return end();
  }
  public static String tLabelledOuterRead() {
    o: for (int i = 0; i < 2; i++) { try { for (int j = 0; j < 2; j++) { try { if (j >= 0) continue o; } finally { p("in" + i + j); } } } finally { p("out" + i); } }
    return end();
  }
  public static String tNestedBothRead() {
    for (int i = 0; i < 2; i++) { try { try { if (i >= 0) continue; } finally { p("a" + i); } } finally { p("b" + i); } } return end();
  }
  public static String tFinallyBreak() { for (int i = 0; i < 5; i++) { try { if (i >= 0) continue; } finally { if (i == 2) break; p(i); } } return end(); }
  public static String tLongAndString() {
    String s = "a"; for (long k = 0; k < 3; k++, s = s + k) { try { if (k >= 0) continue; } finally { p(k + s); } } return end();
  }
  // one try leaves by the inner loop's continue and by the outer's
  public static String tPlainAndLabelled() {
    o: for (int i = 0; i < 2; i++) { for (int j = 0; j < 3; j++) { try { if (j == 0) continue; if (j == 1) continue o; } finally { p(i + ":" + j); } } } return end();
  }
  public static String tInnerFinallyContinue() {
    for (int i = 0; i < 3; i++) { try { try { p("t" + i); } finally { if (i >= 0) continue; } } finally { p("f" + i); } } return end();
  }
}
