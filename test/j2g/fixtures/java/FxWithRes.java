package j2g.fixtures;

/** try with resources (JLS 14.20.3): the order of closing, a null resource, one named by a variable or a field, what close throws with and without an exception
 of the body (the suppressed ones), and return, break, continue and yield out of the body (java-refs-1224). */
@SuppressWarnings("all")
public class FxWithRes {
  static StringBuilder log = new StringBuilder();
  static class R implements AutoCloseable {
    final String n; final RuntimeException t; R(String n) { this(n, null); } R(String n, RuntimeException t) { this.n = n; this.t = t; log.append("open " + n + ";"); }
    public void close() { log.append("close " + n + ";"); if (t != null) throw t; } int v() { return n.length(); } }
  static class X extends RuntimeException { X(String m) { super(m); } }
  static R boom(String n) { log.append("boom " + n + ";"); throw new X("open " + n); }
  static String sup(Throwable t) { StringBuilder s = new StringBuilder(t.getMessage()); s.append("["); for (Throwable x : t.getSuppressed()) s.append(sup(x)); return s.append("]").toString(); }
  interface S { Object r(); }
  static String t(String n, S s) { log.setLength(0); String r; try { r = "= " + s.r(); } catch (Throwable x) { r = "! " + x.getClass().getSimpleName() + " " + (x.getMessage() == null ? "" : sup(x)); } return n + " " + r + " " + log + "|"; }
  static Object one() { try (R a = new R("a")) { log.append("body;"); return a.v(); } }
  static void stm() { try (R a = new R("a")) { log.append("body;"); } log.append("past;"); }
  static Object nul() { try (R a = null) { log.append("body;"); return a == null; } }
  static Object nulThrow() { try (R a = null) { throw new X("b"); } }
  static Object order() { try (R a = new R("a"); R b = new R("b"); R c = new R("c")) { log.append("body;"); return a.n + b.n + c.n; } }
  static Object nulMid() { try (R a = new R("a"); R b = null; R c = new R("c")) { log.append("body;"); return 1; } }
  static Object twoClose() { try (R a = new R("a", new X("ca")); R b = new R("b", new X("cb"))) { log.append("body;"); return 1; } }
  static Object twoCloseBody() { try (R a = new R("a", new X("ca")); R b = new R("b", new X("cb"))) { log.append("body;"); throw new X("body"); } }
  static Object closeOnly() { try (R a = new R("a", new X("ca"))) { log.append("body;"); return 1; } }
  static Object bodyClose() { try (R a = new R("a", new X("ca"))) { throw new X("b"); } }
  static Object openFails() { try (R a = new R("a", new X("ca")); R b = boom("b")) { return 1; } }
  static Object same() { X x = new X("s"); try (R a = new R("a", x)) { throw x; } }
  static Object var() { R a = new R("a"); try (a) { log.append("body;"); return a.v(); } }
  static Object var2(R a) { final R b = new R("b", new X("cb")); try (a; b; R c = new R("c")) { log.append("body;"); throw new X("v"); } }
  final R f = new R("f"); Object fld() { try (this.f) { return f.v(); } } Object fld2() { try (f; R g = f) { return g.v(); } }
  static Object varNull() { R a = null; try (a) { return "n"; } }
  static Object brk() { int i = 0; for (; i < 5; i++) { try (R a = new R("" + i)) { if (i == 1) continue; if (i == 3) break; log.append("b" + i + ";"); } log.append("e" + i + ";"); } return i; }
  static Object lbl() { int n = 0; o: for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) try (R a = new R(i + "" + j); R b = new R("z")) { if (j == 1) continue o; if (i == 2) break o; n++; } return n; }
  static Object brkClose() { int i = 0; while (true) { i++; try (R a = new R("" + i, i == 2 ? new X("c") : null)) { if (i < 3) continue; break; } catch (X x) { log.append("caught " + sup(x) + ";"); } } return i; }
  static Object pat(Object o) { try (R a = new R("a")) { if (o instanceof String s && s.length() > 1) return s + a.n; if (!(o instanceof Integer k)) return "none"; return k + 1; } }
  static Object pat2(Object o) { try (R a = new R("a")) { while (!(o instanceof String s)) { o = o.toString(); log.append("again;"); } return s.length(); } }
  static Object pat3(Object o) { if (!(o instanceof String s)) return 0; try (R a = new R(s)) { log.append(s); return s; } }
  record P(Object x, Object y) {}
  static Object pat4(Object o) { try (R a = new R("a")) { return switch (o) { case P(String s, Integer i) when i > 0 -> s + i; case P(var q, P(var w, var e)) -> "" + q + w + e; case String s -> s; default -> "d"; }; } }
  static Object pat5(Object o, Object q) { String r = ""; try (R a = new R("a"); R b = o instanceof String s ? new R(s) : new R("no")) { if (q instanceof String t) r += t; r += b.n; } return r; }
  static Object sw(int k) { try (R a = new R("a")) { switch (k) { case 0: return "zero"; case 1: log.append("one;"); case 2: log.append("two;"); break; default: throw new X("k"); } log.append("after;"); } return "end"; }
  static Object yl(int k) { return switch (k) { case 0 -> { try (R a = new R("a")) { yield a.v() + 10; } } default -> { try (R a = new R("a", new X("y"))) { yield 1; } catch (X x) { yield 2; } } }; }
  static Object fin() { try (R a = new R("a", new X("ca"))) { log.append("body;"); return 1; } catch (X x) { log.append("catch " + sup(x) + ";"); return 2; } finally { log.append("fin;"); } }
  static Object finRet() { try (R a = new R("a", new X("ca"))) { return 1; } finally { log.append("fin;"); } }
  static Object nest() { try (R a = new R("a")) { try (R b = new R("b", new X("cb"))) { log.append("in;"); } log.append("no;"); } catch (X x) { log.append(sup(x) + ";"); } return 1; }
  static Object lam() { S s; try (R a = new R("a")) { s = () -> a.n + log; } return s.r(); }
  static Object loopIn() { int n = 0; try (R a = new R("a")) { for (int i = 0; i < 4; i++) { if (i == 2) continue; n += i; } for (String s : new String[]{"x", "y"}) n += s.length(); do { n++; } while (n < 9); } return n; }
  static Object loc() { try (R a = new R("a")) { int x; if (a.v() > 0) x = 1; else x = 2; long y = x; x += 3; y += x; double d = y; final int z = x; S s = () -> z; return s.r() + "" + d + (a.v() > 0 && y > 1 ? "t" : "f"); } }
  static Object sync() { try (R a = new R("a")) { synchronized (a) { return a.n; } } }
  static Object empty() { try (R a = new R("a"); R b = new R("b")) { } return 1; }
  static Object io() throws Exception { try (AutoCloseable c = () -> { log.append("lam;"); throw new Exception("chk"); }) { return 1; } }
  static Object io2() { try { return io(); } catch (Exception e) { return "io " + e.getMessage(); } }
  static Object sneakyVoid() { try (R a = new R("a")) { if (a.v() == 1) return null; } return 5; }
  static long lng() { try (R a = new R("a")) { return 1L << 40; } } static boolean bl() { try (R a = new R("a")) { return a.v() == 1; } } static char chr() { try (R a = new R("a")) { return 'q'; } }
  static <T extends R> Object gen(T t) { try (t) { return t.v(); } }
  static int sfe; static Object asg() { int x = 0; try (R a = new R("a")) { x = 5; sfe = x++; } return x + sfe; }
  static Object thr() { try (R a = new R("a")) { try { throw new X("in"); } finally { log.append("f;"); } } }
  FxWithRes() { try (R a = new R("ctor")) { log.append(a.n + ";"); } } static String init; static { try (R a = new R("clinit")) { init = a.n + log; } }
  public static String tOne() { return t("one", FxWithRes::one); }
  public static String tStm() { return t("stm", () -> { stm(); return 0; }); }
  public static String tNul() { return t("nul", FxWithRes::nul); }
  public static String tNulThrow() { return t("nulThrow", FxWithRes::nulThrow); }
  public static String tOrder() { return t("order", FxWithRes::order); }
  public static String tNulMid() { return t("nulMid", FxWithRes::nulMid); }
  public static String tTwoClose() { return t("twoClose", FxWithRes::twoClose); }
  public static String tTwoCloseBody() { return t("twoCloseBody", FxWithRes::twoCloseBody); }
  public static String tCloseOnly() { return t("closeOnly", FxWithRes::closeOnly); }
  public static String tBodyClose() { return t("bodyClose", FxWithRes::bodyClose); }
  public static String tOpenFails() { return t("openFails", FxWithRes::openFails); }
  public static String tSame() { return t("same", FxWithRes::same); }
  public static String tVar() { return t("var", FxWithRes::var); }
  public static String tVar2() { return t("var2", () -> var2(new R("p", new X("cp")))); }
  public static String tVar2n() { return t("var2n", () -> var2(null)); }
  public static String tFld() { return t("fld", () -> new FxWithRes().fld()); }
  public static String tFld2() { return t("fld2", () -> new FxWithRes().fld2()); }
  public static String tVarNull() { return t("varNull", FxWithRes::varNull); }
  public static String tBrk() { return t("brk", FxWithRes::brk); }
  public static String tLbl() { return t("lbl", FxWithRes::lbl); }
  public static String tBrkClose() { return t("brkClose", FxWithRes::brkClose); }
  public static String tPattern() { String r = ""; for (Object o : new Object[]{"a", "ab", 4, 'c'}) r += t("pat", () -> pat(o)) + t("pat2", () -> pat2(o)) + t("pat3", () -> pat3(o)) + t("pat5", () -> pat5(o, "q")); return r; }
  public static String tRecord() { String r = ""; for (Object o : new Object[]{new P("s", 1), new P("s", 0), new P(1, new P(2, 3)), "z", 5}) r += t("pat4", () -> pat4(o)); return r; }
  public static String tSwitch() { String r = ""; for (int k = 0; k < 4; k++) { int q = k; r += t("sw", () -> sw(q)); } return r; }
  public static String tYl0() { return t("yl0", () -> yl(0)); }
  public static String tYl1() { return t("yl1", () -> yl(1)); }
  public static String tFin() { return t("fin", FxWithRes::fin); }
  public static String tFinRet() { return t("finRet", FxWithRes::finRet); }
  public static String tNest() { return t("nest", FxWithRes::nest); }
  public static String tLam() { return t("lam", FxWithRes::lam); }
  public static String tLoopIn() { return t("loopIn", FxWithRes::loopIn); }
  public static String tLoc() { return t("loc", FxWithRes::loc); }
  public static String tSync() { return t("sync", FxWithRes::sync); }
  public static String tEmpty() { return t("empty", FxWithRes::empty); }
  public static String tIo() { return t("io", FxWithRes::io2); }
  public static String tSv() { return t("sv", FxWithRes::sneakyVoid); }
  public static String tLng() { return t("lng", FxWithRes::lng); }
  public static String tBl() { return t("bl", FxWithRes::bl); }
  public static String tChr() { return t("chr", FxWithRes::chr); }
  public static String tGen() { return t("gen", () -> gen(new R("g"))); }
  public static String tAsg() { return t("asg", FxWithRes::asg); }
  public static String tThr() { return t("thr", FxWithRes::thr); }
  public static String tInit() { return init + new FxWithRes().f.n; }
}
