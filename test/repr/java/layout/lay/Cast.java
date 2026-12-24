package lay;

import java.util.*;

/** Constants and other values cast to a supertype, which chooses the overload their local is given to; a var of a generic class that a for-each goes over. */
public class Cast {
  static String f(Object o) { return "O"; } static String f(CharSequence o) { return "C"; } static String f(String o) { return "S"; }
  static String g(Object o) { return "O"; } static String g(Number o) { return "N"; } static String g(Integer o) { return "I"; } static String g(int i) { return "i"; }
  static String h(Comparable<?> o) { return "c"; } static String h(String o) { return "S"; }
  static String k(Collection<?> o) { return "C"; } static String k(List<?> o) { return "L"; } static String k(ArrayList<?> o) { return "A"; }
  static final String K = "k"; static String nk = "nk"; static ArrayList<String> al = new ArrayList<>(); static ArrayList<String> al() { return al; }
  static String z(Class<?> c) { return "K"; } static String z(Object c) { return "O"; }
  public static void main(String[] a) {
    boolean y = a.length == 0; int i = 5; ArrayList<String> l = al; String s = "s";
    var w = (CharSequence) "v"; CharSequence w2 = (CharSequence) "v"; CharSequence w3 = "v"; var x = (Comparable<String>) "x"; var n = (Number) 5; Number n2 = (Number) 5; Number n3 = 5; var n4 = (Object) 5;
    var c1 = (CharSequence) K; var c2 = (CharSequence) nk; var c3 = (CharSequence) s; var c4 = (CharSequence) (y ? "a" : "b"); var c6 = (CharSequence) (s + 1); var c7 = (CharSequence) s.trim();
    var l1 = (Collection<String>) l; var l2 = (List<String>) al(); var l3 = (Collection<String>) new ArrayList<String>(); List<String> l4 = (List<String>) al; var l5 = (List<String>) al; var l6 = (Collection<String>) (List<String>) l;
    var m1 = (Number) i; var m2 = (Number) Integer.valueOf(3); var m3 = (Object) i; final var m4 = (CharSequence) "q"; var q = (Object) String.class; var ch = (Object) 'c'; var by = (Number) (byte) 1; var nu = (CharSequence) null;
    System.out.println(f(w) + f(w2) + f(w3) + h(x) + g(n) + g(n2) + g(n3) + g(n4));
    System.out.println(f(c1) + f(c2) + f(c3) + f(c4) + f(c6) + f(c7));
    System.out.println(k(l1) + k(l2) + k(l3) + k(l4) + k(l5) + k(l6));
    System.out.println(g(m1) + g(m2) + g(m3) + f(m4) + z(q) + g(ch) + g(by) + f(nu));
    for (var e = (CharSequence) "e"; y; y = false) System.out.print(f(e));
    var li = new ArrayList<String>(); li.add("z"); for (var e : li) System.out.print(f(e)); var mm = new TreeMap<String, Integer>(); mm.put("a", 1); for (var e : mm.entrySet()) System.out.println(f(e.getKey()) + g(e.getValue()));
    try (var r = (AutoCloseable) new java.io.StringReader("r")) { System.out.println(r instanceof java.io.StringReader); } catch (Exception e) { }
    var cs = (CharSequence) "cap"; Runnable ru = () -> System.out.println(f(cs)); ru.run();
  }
}
