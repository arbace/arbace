package j2g.fixtures;

import java.lang.reflect.*;
import java.util.*;
/** The bridges a class file of the library already has (java-bridges-1224): javac's TransTypes adds none where the method's
 erasure is implemented by a library class that has its own bridge (binaryImplementation), Enum's compareTo(Object) and
 Date's, and Op is not abstract for it (markAbstractIfNeeded finds Enum's compareTo); and it adds one where the library's
 method implements an interface the library class is not (Ad's add(String) from ArrayList's add(E)). Its answers written
 by hand, javac's bridges. */
@SuppressWarnings("all")
public class FxJdkBridges {
  enum Op { A { int k() { return 1; } }, B; int k() { return 0; } }
  enum Pl { X, Y }
  static class D2 extends Date { D2(long t) { super(t); } }
  interface Adder { boolean add(String s); }
  static class Ad extends ArrayList<String> implements Adder { }
  static String bridges(Class<?> c) {
    List<String> l = new ArrayList<>();
    for (Method m : c.getDeclaredMethods()) if (m.isBridge()) l.add(m.getName() + Arrays.toString(m.getParameterTypes()));
    Collections.sort(l);
    return l.toString();
  }
  public static String tEnums() {
    return bridges(Op.class) + " " + bridges(Op.A.getClass()) + " " + bridges(Pl.class) + " " + Op.A.compareTo(Op.B) + " "
      + ((Comparable) Op.B).compareTo(Op.A) + " " + ((Comparable) Pl.Y).compareTo(Pl.X) + " " + Modifier.isAbstract(Op.class.getModifiers());
  }
  public static String tDate() {
    D2 a = new D2(5), b = new D2(7);
    return bridges(D2.class) + " " + a.compareTo(b) + " " + ((Comparable) b).compareTo(a);
  }
  public static String tInherited() {
    Ad a = new Ad();
    return bridges(Ad.class) + " " + ((Adder) a).add("q") + " " + a.add("r") + " " + a;
  }
}
