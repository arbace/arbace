package j2g.fixtures;

/** Pattern variables in scope past a loop or in a case's body (JLS 6.3.2, 6.3.4) where the value tested is a call's, a field's or
 an assignment's: it is evaluated once a test, in the condition's order, and what the statements after it read is what was tested
 last. (java-refs-1224; the printed text is the source's loop: test/repr/java/layout.bash.) */
@SuppressWarnings("all")
public class FxFlowScope {
  interface G { Object g(Object o) throws Exception; }
  interface Supplier<T> { T get(); }
  static int n;
  static Object sf;
  static class F { Object f = 1; }
  record P(Object x, Object y) { }
  record B(Object p, Object q) { }
  static Object next() { n++; return n % 3 == 0 ? (Object) ("n" + n) : (Object) n; }
  static Object mk() { n++; return n % 2 == 0 ? new P("r" + n, n) : new P(n, n); }
  static String at(G g) throws Exception { n = 0; sf = "sfield"; String a = "" + g.g("abc") + n; n = 0; sf = "sfield"; return a + " " + g.g(7) + n; }

  static Object gIfOr3(Object o) throws Exception { if (!(o instanceof Comparable<?> c) || !(c instanceof String s) || s.isEmpty()) return "x"; return s + c; }
  public static String tIfOr3() throws Exception { return at(FxFlowScope::gIfOr3); }
  static Object gIfCall(Object o) throws Exception { if (!(next() instanceof String s)) return "nx" + n; return s; }
  public static String tIfCall() throws Exception { return at(FxFlowScope::gIfCall); }
  static Object gIfCallOr(Object o) throws Exception { if (!(next() instanceof String s) || s.length() > 9) return "nx" + n; return s; }
  public static String tIfCallOr() throws Exception { return at(FxFlowScope::gIfCallOr); }
  static Object gIfDeMorgan2(Object o) throws Exception { if (!(o instanceof String s) || !(sf instanceof String z && z.length() > 1)) return 1; return s + z; }
  public static String tIfDeMorgan2() throws Exception { return at(FxFlowScope::gIfDeMorgan2); }
  static Object gWhile(Object o) throws Exception { Object q = o; while (!(q instanceof String s)) { q = "w"; } return s; }
  public static String tWhile() throws Exception { return at(FxFlowScope::gWhile); }
  static Object gWhileBody(Object o) throws Exception { Object q = o; int r = 0; while (q instanceof String s && r < 3) { r += s.length(); } return r; }
  public static String tWhileBody() throws Exception { return at(FxFlowScope::gWhileBody); }
  static Object gWhileCall(Object o) throws Exception { while (!(next() instanceof String s)) { } return s; }
  public static String tWhileCall() throws Exception { return at(FxFlowScope::gWhileCall); }
  static Object gWhileCallSemi(Object o) throws Exception { while (!(next() instanceof String s)); return s + s; }
  public static String tWhileCallSemi() throws Exception { return at(FxFlowScope::gWhileCallSemi); }
  static Object gWhileCallOr(Object o) throws Exception { while (!(next() instanceof String s) || s.length() < 2) { n++; } return s; }
  public static String tWhileCallOr() throws Exception { return at(FxFlowScope::gWhileCallOr); }
  static Object gWhileCallOr2(Object o) throws Exception { while (!(next() instanceof Comparable<?> c) || !(c instanceof String s)) { n++; } return s + c; }
  public static String tWhileCallOr2() throws Exception { return at(FxFlowScope::gWhileCallOr2); }
  static Object gWhileField(Object o) throws Exception { sf = 1; while (!(sf instanceof String s)) { sf = "sf"; } return s; }
  public static String tWhileField() throws Exception { return at(FxFlowScope::gWhileField); }
  static Object gForField(Object o) throws Exception { F it = new F(); for (; !(it.f instanceof String t); ) { it.f = "ff"; } return t; }
  public static String tForField() throws Exception { return at(FxFlowScope::gForField); }
  static Object gForUpd(Object o) throws Exception { Object q = o; for (int i = 0; !(q instanceof String s); i++) { q = i > 2 ? "u" + i : q; } return s; }
  public static String tForUpd() throws Exception { return at(FxFlowScope::gForUpd); }
  static Object gForCall(Object o) throws Exception { for (int i = 0; !(next() instanceof String s); i++) n += i * 3; return s; }
  public static String tForCall() throws Exception { return at(FxFlowScope::gForCall); }
  static Object gDoCall(Object o) throws Exception { do { n++; } while (!(next() instanceof String s)); return s; }
  public static String tDoCall() throws Exception { return at(FxFlowScope::gDoCall); }
  static Object gDoLocal(Object o) throws Exception { Object q = o; do { q = next(); } while (!(q instanceof String s)); return s; }
  public static String tDoLocal() throws Exception { return at(FxFlowScope::gDoLocal); }
  static Object gLabLoop(Object o) throws Exception { Object q = o; l: while (!(q instanceof String s)) { for (;;) { q = "z"; continue l; } } return s; }
  public static String tLabLoop() throws Exception { return at(FxFlowScope::gLabLoop); }
  static Object gLabLoopCall(Object o) throws Exception { l: while (!(next() instanceof String s)) { for (;;) { if (n > 100) return 1; continue l; } } return s; }
  public static String tLabLoopCall() throws Exception { return at(FxFlowScope::gLabLoopCall); }
  static Object gLoopTestAssigned(Object o) throws Exception { Object q = o; while (!(q instanceof String s) || (q = 5) == null) { q = "kk"; } return s + q; }
  public static String tLoopTestAssigned() throws Exception { return at(FxFlowScope::gLoopTestAssigned); }
  static Object gLoopCap(Object o) throws Exception { while (!(next() instanceof String s)) { } Supplier<String> f = () -> s; return f.get(); }
  public static String tLoopCap() throws Exception { return at(FxFlowScope::gLoopCap); }
  static Object gLoopMut(Object o) throws Exception { while (!(next() instanceof String s)) { } s = s + 1; return s; }
  public static String tLoopMut() throws Exception { return at(FxFlowScope::gLoopMut); }
  static Object gLoopTwice(Object o) throws Exception { while (!(next() instanceof String s)) { } n = s.length(); while (!(next() instanceof Integer i)) { } return s + i; }
  public static String tLoopTwice() throws Exception { return at(FxFlowScope::gLoopTwice); }
  static Object gLoopTwiceName(Object o) throws Exception { { while (!(next() instanceof String s)) { } n = s.length(); } while (!(next() instanceof Integer s)) { } return s; }
  public static String tLoopTwiceName() throws Exception { return at(FxFlowScope::gLoopTwiceName); }
  static Object gLoopRec(Object o) throws Exception { Object q = o; while (!(q instanceof P(String a, Object b))) { q = new P("a", n); } return a + b; }
  public static String tLoopRec() throws Exception { return at(FxFlowScope::gLoopRec); }
  static Object gLoopRecCall(Object o) throws Exception { while (!(mk() instanceof P(String a, var b))) { } return a + b; }
  public static String tLoopRecCall() throws Exception { return at(FxFlowScope::gLoopRecCall); }
  static Object gLoopArr(Object o) throws Exception { Object[] q = {1, "s"}; int i = 0; while (!(q[i++] instanceof String s)) { } return s + i; }
  public static String tLoopArr() throws Exception { return at(FxFlowScope::gLoopArr); }
  static Object gLoopAsg(Object o) throws Exception { Object q = o; while (!((q = next()) instanceof String s)) { } return s + q; }
  public static String tLoopAsg() throws Exception { return at(FxFlowScope::gLoopAsg); }
  static Object gLoopCast(Object o) throws Exception { while (!((Object) next() instanceof String s)) { } return s; }
  public static String tLoopCast() throws Exception { return at(FxFlowScope::gLoopCast); }
  static Object gLoopCond(Object o) throws Exception { while (!((n++ > 3 ? "c" : (Object) 1) instanceof String s)) { } return s; }
  public static String tLoopCond() throws Exception { return at(FxFlowScope::gLoopCond); }
  static Object gLoopNestIf(Object o) throws Exception { if (o != null) { while (!(next() instanceof String s)) { } n += s.length(); } return n; }
  public static String tLoopNestIf() throws Exception { return at(FxFlowScope::gLoopNestIf); }
  static Object gLoopInCase(Object o) throws Exception { switch (1) { case 1: while (!(next() instanceof String s)) { } return s; default: return 0; } }
  public static String tLoopInCase() throws Exception { return at(FxFlowScope::gLoopInCase); }
  static Object gLoopInLambda(Object o) throws Exception { Supplier<Object> f = () -> { while (!(next() instanceof String s)) { } return s; }; return f.get(); }
  public static String tLoopInLambda() throws Exception { return at(FxFlowScope::gLoopInLambda); }
  static Object gLoopThenIf(Object o) throws Exception { while (!(next() instanceof String s)) { } if (!(o instanceof String z)) return s; return s + z; }
  public static String tLoopThenIf() throws Exception { return at(FxFlowScope::gLoopThenIf); }
  static Object gLoopTry(Object o) throws Exception { try { while (!(next() instanceof String s)) { } return s; } finally { n = 0; } }
  public static String tLoopTry() throws Exception { return at(FxFlowScope::gLoopTry); }
  static Object gLoopVoid(Object o) throws Exception { StringBuilder b = new StringBuilder(); while (!(next() instanceof String s)) { b.append("."); } b.append(s); return b.toString(); }
  public static String tLoopVoid() throws Exception { return at(FxFlowScope::gLoopVoid); }
  static Object gLoopAndNot(Object o) throws Exception { Object q = o; int i = 0; while (i < 9 && !(q instanceof String s)) { i++; q = i > 3 ? "ss" : q; } return q; }
  public static String tLoopAndNot() throws Exception { return at(FxFlowScope::gLoopAndNot); }
  static Object gSwGuardPat(Object o) throws Exception { return switch (sf) { case String s when o instanceof String z && z.length() == 3 -> s + z; default -> "d"; }; }
  public static String tSwGuardPat() throws Exception { return at(FxFlowScope::gSwGuardPat); }
  static Object gSwGuardOr(Object o) throws Exception { return switch (sf) { case String s when !(o instanceof String z) || z.isEmpty() -> s; default -> "d2"; }; }
  public static String tSwGuardOr() throws Exception { return at(FxFlowScope::gSwGuardOr); }
  static Object gSwRec(Object o) throws Exception { Object q = new B(new P(1, "k"), new P(o, 2)); return switch (q) { case B(P(Integer a, String b), P(var c, Object d)) when c instanceof String e -> a + b + c + d + e; case B(var a, var b) -> a + "" + b; default -> 0; }; }
  public static String tSwRec() throws Exception { return at(FxFlowScope::gSwRec); }
  static Object gForCondPat(Object o) throws Exception { int r = 0; for (Object q = o; q instanceof String s; q = r) { r += s.length(); } return r; }
  public static String tForCondPat() throws Exception { return at(FxFlowScope::gForCondPat); }
  static Object gForUpdPat(Object o) throws Exception { int r = 0; for (Object q = o; q instanceof String s && r < 9; r += s.length()) { } return r; }
  public static String tForUpdPat() throws Exception { return at(FxFlowScope::gForUpdPat); }
  static Object gSwGuardCall(Object o) throws Exception { return switch (o) { case String s when next() instanceof Integer z -> s + z; case Integer i when next() instanceof String z && z.length() > 1 -> z + i; default -> "d" + n; }; }
  public static String tSwGuardCall() throws Exception { return at(FxFlowScope::gSwGuardCall); }
  static Object gSwGuardCallStmt(Object o) throws Exception { switch (o) { case String s when next() instanceof Integer z && z > 0: n = s.length() + z; break; case Integer s: n = s; break; default: } return n; }
  public static String tSwGuardCallStmt() throws Exception { return at(FxFlowScope::gSwGuardCallStmt); }
  static Object gSwGuardDep(Object o) throws Exception { Object q = new P(o, "k"); return switch (q) { case P(var a, var b) when a instanceof Comparable<?> c && c instanceof String s && !(b instanceof Integer k) -> s + b + c; default -> "no"; }; }
  public static String tSwGuardDep() throws Exception { return at(FxFlowScope::gSwGuardDep); }
  static Object gSwGuardBind(Object o) throws Exception { return switch (o) { case CharSequence s when s instanceof String z -> z + s.length(); default -> 0; }; }
  public static String tSwGuardBind() throws Exception { return at(FxFlowScope::gSwGuardBind); }
  static Object gLoopTwoHeld(Object o) throws Exception { while (!(next() instanceof String s) || !(next() instanceof Integer i)) { if (n > 50) return 0; } return s + i; }
  public static String tLoopTwoHeld() throws Exception { return at(FxFlowScope::gLoopTwoHeld); }
  static Object gLoopNested(Object o) throws Exception { int k = 0; for (Object q : new Object[]{1, 2}) { while (!(next() instanceof String s)) { k++; } k += s.length(); } return k; }
  public static String tLoopNested() throws Exception { return at(FxFlowScope::gLoopNested); }
  static Object gLoopBodyIf(Object o) throws Exception { while (!(next() instanceof String s)) { if (n > 40) { throw new IllegalStateException(); } } if (s.isEmpty()) { return 1; } else { return s; } }
  public static String tLoopBodyIf() throws Exception { return at(FxFlowScope::gLoopBodyIf); }
  static Object gLoopThenVar(Object o) throws Exception { while (!(next() instanceof String s)) { } String u = s + "u"; int len = u.length(); return u + len; }
  public static String tLoopThenVar() throws Exception { return at(FxFlowScope::gLoopThenVar); }
  static Object gLoopThenSame(Object o) throws Exception { { while (!(next() instanceof String s)) { } n = s.length(); } String s = "k"; return s + n; }
  public static String tLoopThenSame() throws Exception { return at(FxFlowScope::gLoopThenSame); }
  static Object gLoopVoidEnd(Object o) throws Exception { StringBuilder l = new StringBuilder(); Runnable r = () -> { while (!(next() instanceof String s)) { } l.append(s); }; r.run(); r.run(); return l; }
  public static String tLoopVoidEnd() throws Exception { return at(FxFlowScope::gLoopVoidEnd); }
}
