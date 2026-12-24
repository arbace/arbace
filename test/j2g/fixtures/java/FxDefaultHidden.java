package j2g.fixtures;

import java.util.*;
/** An interface's default method and a superclass's own (JLS 8.4.8, JVMS 5.4.6: the class's method, inherited too, before any interface's), the superclass the
 library's; and an interface that declares equals, hashCode or toString again (jvm-link-loader-1224). */
@SuppressWarnings("all")
public class FxDefaultHidden {
  interface Siz { default int size() { return -1; } default boolean isEmpty() { return true; } default String own() { return "own"; } default void trimToSize() { } }
  static class L extends ArrayList<String> implements Siz { }
  static class L2 extends L { } static class L3 extends ArrayList<String> implements Siz { public int size() { return Siz.super.size() - 5; } }
  interface Nm { default String getName() { return "Nm"; } default long threadId() { return -4; } } static class Th extends Thread implements Nm { }
  interface Eq { boolean equals(Object o); int hashCode(); String toString(); int cmp(); }
  static class E implements Eq { public int cmp() { return 5; } } static abstract class Ab { } static class E2 extends Ab implements Eq { public int cmp() { return 6; } }
  static class Mine { public String m() { return "Mine"; } } interface Im { default String m() { return "Im"; } } static class M2 extends Mine implements Im { }
  static abstract class Abm { public abstract String m(); } static class A3 extends Abm implements Im { public String m() { return "A3" + Im.super.m(); } }
  interface Co<T> extends Comparator<T> { boolean equals(Object o); }
  static <T extends AbstractList<String> & Siz> String both(T t) { return t.size() + t.own(); }
  interface G { Object g() throws Throwable; }
  static String t(G g) { try { return String.valueOf(g.g()); } catch (Throwable e) { return e.getClass().getSimpleName(); } }
  static L list(String... a) { L l = new L(); for (String x : a) l.add(x); return l; }
  public static String tList() { L l = list("q"); return t(() -> l.size() + " " + ((Siz) l).size() + " " + ((List<?>) l).size() + " " + l.isEmpty() + " " + ((Siz) l).isEmpty() + " " + l.own() + " " + l); }
  public static String tListSub() { L2 l = new L2(); l.add("r"); l.add("s"); return t(() -> l.size() + " " + ((Siz) l).size() + " " + l.isEmpty() + " " + both(l) + " " + l); }
  public static String tListOwn() { L3 l = new L3(); return t(() -> l.size() + " " + ((Siz) l).size()); }
  public static String tListRef() { L l = list("a", "b"); java.util.function.Supplier<Integer> s = l::size, i = ((Siz) l)::size; return t(() -> s.get() + " " + i.get()); }
  public static String tThread() { Th h = new Th(); h.setName("nm"); return t(() -> h.getName() + " " + ((Nm) h).getName() + " " + ((Thread) h).getName() + " " + (((Nm) h).threadId() > 0)); }
  public static String tEquals() { E e = new E(); Eq q = e; Object o = e; return t(() -> e.equals(e) + " " + q.equals(q) + " " + o.equals("x") + " " + (q.hashCode() == System.identityHashCode(e)) + " " + q.toString().startsWith("j2g.fixtures.FxDefaultHidden$E@") + " " + new HashSet<Object>(List.of(e)).contains(e)); }
  public static String tEqualsSub() { E2 e = new E2(); return t(() -> e.equals(e) + " " + ((Eq) e).equals("x") + " " + ((Eq) e).toString().startsWith("j2g.fixtures.FxDefaultHidden$E2@")); }
  public static String tEqualsAnonymous() { Eq e = new Eq() { public int cmp() { return 9; } }; return t(() -> e.equals(e) + " " + (e.hashCode() == System.identityHashCode(e))); }
  public static String tEqualsLambda() { Co<String> c = (x, y) -> 0; return t(() -> c.equals(c) + " " + c.equals("x")); }
  public static String tEqualsRef() { Eq q = new E(); java.util.function.Function<Object, Object> f = q::equals; return t(() -> f.apply(q) + " " + f.apply(1)); }
  public static String tOwnSuperclass() { M2 m = new M2(); return t(() -> m.m() + " " + ((Im) m).m() + " " + ((Mine) m).m() + " " + new A3().m() + ((Im) new A3()).m()); }
}
