package p738;

import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.Modifier;

/* java-probes-1230: the synthetic fields of inner, local and anonymous classes behind their own, the captured locals'
   before the outer instance's; and the constructor of an enum constant's body, its name and ordinal first. */
public class Fields {
  String name = "n";
  class In { int b; String a; Object r() { return name; } }
  Object local(int x, String y) {
    class L { int q; long p; Object r() { return name + x + y; } }
    return new L();
  }
  Object anonymous(int x) { return new Object() { int q; public String toString() { return name + x; } }; }
  static Object captured(int x) { return new Object() { int q; public String toString() { return "" + x; } }; }
  enum Op {
    A { int go() { return 1; } int extra; },
    B(5) { int go() { return n; } };
    int n;
    abstract int go();
    Op() { }
    Op(int n) { this.n = n; }
  }

  static void show(Class<?> c) {
    System.out.println(c.getName());
    for (Field f : c.getDeclaredFields()) {
      if (!Modifier.isStatic(f.getModifiers())) System.out.println("  " + f.getModifiers() + " " + f.getType().getSimpleName() + " " + f.getName());
    }
    for (Constructor<?> k : c.getDeclaredConstructors()) System.out.println("  " + k.getModifiers() + " " + k);
  }

  public static void main(String[] args) {
    Fields f = new Fields();
    show(In.class);
    show(f.local(1, "").getClass());
    show(f.anonymous(1).getClass());
    show(captured(1).getClass());
    show(Op.A.getClass());
    show(Op.B.getClass());
    System.out.println(Op.A.go() + " " + Op.B.go() + " " + f.anonymous(3) + " " + captured(4));
  }
}
