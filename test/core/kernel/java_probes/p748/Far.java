package p748;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.Serializable;
import java.lang.invoke.SerializedLambda;
import java.util.function.Supplier;

/* java-probes-1230: serializable method references of a class nothing has initialized yet, read back from bytes: the
   capturing class's $deserializeLambda$ is there, and calling it initializes the class, once. */
public class Far {
  interface Sup extends Supplier<Object>, Serializable { }

  static class Site {
    static { System.out.println("Site initialized"); }
    static Object stat() { return "made"; }
    static Sup unused() { return Site::stat; }
    static Sup bound(String s) { return s::length; }
  }

  static Object roundTrip(Object o) throws Exception {
    ByteArrayOutputStream b = new ByteArrayOutputStream();
    ObjectOutputStream out = new ObjectOutputStream(b);
    out.writeObject(o);
    out.flush();
    return new ObjectInputStream(new ByteArrayInputStream(b.toByteArray())).readObject();
  }

  static void attempt(String what, int kind, String cls, String name, String sig, Object... caps) {
    try {
      Sup f = (Sup) roundTrip(new SerializedLambda(Site.class, "p748/Far$Sup", "get", "()Ljava/lang/Object;", kind,
          cls, name, sig, "()Ljava/lang/Object;", caps));
      System.out.println(what + " " + f.get());
    } catch (Exception e) {
      System.out.println(what + " " + e);
    }
  }

  public static void main(String[] args) throws Exception {
    System.out.println("start");
    attempt("static", 6, "p748/Far$Site", "stat", "()Ljava/lang/Object;");
    attempt("bound", 5, "java/lang/String", "length", "()I", "four");
    attempt("absent", 6, "p748/Far$Site", "none", "()Ljava/lang/String;");
    System.out.println("again " + ((Sup) roundTrip(Site.bound("abc"))).get() + " " + ((Sup) roundTrip(Site.unused())).get());
  }
}
