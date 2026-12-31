package pbridge;

import java.io.Serializable;
import java.lang.invoke.SerializedLambda;
import java.lang.reflect.Method;
import java.util.function.IntSupplier;
import java.util.function.ToIntFunction;

/* java-probes-1230: a method reference to a method that a class not accessible here declares (AbstractStringBuilder's) is
   a lambda to javac, one to a method of an accessible class a handle on it: unbound, bound, serializable. The first's SerializedLambda is not
   printed: an evaluator on jrt, whose AbstractStringBuilder lists no methods, finds CharSequence's length (j2g.unit holds it). */
public class Refs {
  interface SB extends ToIntFunction<StringBuilder>, Serializable { }
  interface St extends ToIntFunction<String>, Serializable { }

  static String impl(Object o) throws Exception {
    Method m = o.getClass().getDeclaredMethod("writeReplace");
    m.setAccessible(true);
    SerializedLambda s = (SerializedLambda) m.invoke(o);
    return s.getImplClass() + " " + s.getImplMethodName() + " " + s.getImplMethodKind();
  }

  public static void main(String[] args) throws Exception {
    StringBuilder b = new StringBuilder("hello");
    ToIntFunction<StringBuilder> unbound = StringBuilder::length;
    IntSupplier bound = b::length;
    System.out.println(unbound.applyAsInt(b) + " " + bound.getAsInt());
    b.append("!");
    System.out.println(unbound.applyAsInt(b) + " " + bound.getAsInt());
    SB sb = StringBuilder::length;
    St st = String::length;
    System.out.println(sb.applyAsInt(b));
    System.out.println(st.applyAsInt("abc") + " " + impl(st));
    try { IntSupplier none = ((StringBuilder) null)::length; System.out.println("made " + none); }
    catch (NullPointerException e) { System.out.println("NPE"); }
  }
}
