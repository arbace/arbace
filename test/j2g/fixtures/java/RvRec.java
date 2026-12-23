package j2g.fixtures;

/** rv-java-left, row 16: a record's toString is its class's simple name, then its components (java.lang.Record, ObjectMethods),
 *  local classes are named Outer$NName (JLS 13.1), getSimpleName is the declaration's (Class.getSimpleName). */
public class RvRec {
  record Top(int x) {}
  public static String tMember() { return new Top(4).toString() + " " + Top.class.getSimpleName(); }
  public static String tLocalRecord() { record P(int x) {} return new P(1).toString(); }
  public static String tTwoLocalA() { record R(int a) {} return new R(2).toString() + " " + R.class.getName(); }
  public static String tTwoLocalB() { record R(String b) {} return new R("q").toString() + " " + R.class.getName(); }
  public static String tLocalSimpleName() { record S(int x) {} return S.class.getSimpleName(); }
  public static String tRecordInLocalClass() {
    class L { record Q(int y) {} }
    return new L.Q(3).toString() + " " + L.Q.class.getName() + " " + L.Q.class.getSimpleName();
  }
  public static String tLocalClass() { class L2 {} return L2.class.getSimpleName() + " " + L2.class.getName() + " " + L2.class.isLocalClass(); }
  public static String tAnonymous() { Object o = new Object() {}; return "[" + o.getClass().getSimpleName() + "] " + o.getClass().getName() + " " + o.getClass().isAnonymousClass(); }
  public static String tLocalRecordEquals() { record E(int x, String s) {} return new E(1, "a").equals(new E(1, "a")) + " " + (new E(1, "a").hashCode() == new E(1, "a").hashCode()) + " " + new E(2, null); }
}
