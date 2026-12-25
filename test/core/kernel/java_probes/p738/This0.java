package p738;

import java.lang.reflect.*;
import java.util.*;

/* Fields the source names this$0, this$1 and val$x, which javac's synthetic ones of a class below them are named too: javac's Lower names its
   own apart (this$0$) from the class's own members alone, and the JVM finds each by its name and type (JVMS 5.4.3.2). */
public class This0 {
  String name = "This0";
  static class Ints { int this$0 = 7; int this$1 = 71; long val$x = 9; int m() { return this$0; } }
  static class Strings { static String this$0 = "static"; }

  class A extends Ints {
    String read() { return this$0 + " " + super.this$0 + " " + ((Ints) this).this$0 + " " + this.this$0 + " " + m() + " " + This0.this.name; }
    String write() { this$0 = 8; this$0 += 2; this$0++; return this$0 + " " + m() + " " + name; }
    class Deep extends Ints {
      String read() { return this$0 + " " + this$1 + " " + A.this.this$0 + " " + name; }
      String write() { this$1 = 5; this$1 <<= 1; --this$1; return this$1 + " " + ((Ints) this).this$1 + " " + name + A.this.write(); }
    }
  }
  /* a member of the class's own of the name: javac's field is this$0$ */
  class Own extends Ints { int this$0 = 70; String read() { return this$0 + " " + super.this$0 + " " + m() + " " + name; } }
  class OwnMethod { void this$0() { } String read() { return name; } }
  class Stat extends Strings { String read() { return this$0 + " " + name; } }

  static String local(int x) {
    class L extends Ints { String read() { return x + " " + val$x + " " + ((Ints) this).val$x; } String write() { val$x = 90; return x + " " + val$x; } }
    L l = new L();
    return l.read() + " " + l.write();
  }
  String anonymous() {
    return new Ints() { @Override public String toString() { return this$0 + " " + name; } }.toString();
  }
  static String fields(Class<?> c) {
    List<String> l = new ArrayList<>();
    for (Field f : c.getDeclaredFields()) l.add(f.getName() + ":" + f.getType().getSimpleName());
    return l.toString();
  }
  public static void main(String[] args) {
    This0 t = new This0();
    A a = t.new A();
    System.out.println("A " + a.read() + " | " + a.write() + " | " + a.this$0 + " " + ((Ints) a).this$0);
    A.Deep d = t.new A().new Deep();
    System.out.println("Deep " + d.read() + " | " + d.write());
    System.out.println("Own " + t.new Own().read() + " | OwnMethod " + t.new OwnMethod().read());
    System.out.println("Stat " + t.new Stat().read());
    System.out.println("local " + local(3));
    System.out.println("anonymous " + t.anonymous());
    for (Class<?> c : new Class<?>[] {Ints.class, A.class, A.Deep.class, Own.class, OwnMethod.class, Stat.class}) System.out.println(c.getSimpleName() + " " + fields(c));
  }
}
