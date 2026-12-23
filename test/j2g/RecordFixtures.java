import java.lang.reflect.*;
import java.util.*;
/** Prints NAME<TAB>VALUE of each public static no-argument method t* of the classes ARGS, in name order (bin/j2g-check --record-java). */
public class RecordFixtures {
  public static void main(String[] args) throws Exception {
    for (String c : args) {
      try (var out = new java.io.PrintStream(c + ".out", "UTF-8")) {
        Method[] ms = Class.forName("j2g.fixtures." + c).getMethods();
        Arrays.sort(ms, Comparator.comparing(Method::getName));
        for (Method m : ms) if (m.getName().matches("t[A-Z].*") && m.getParameterCount() == 0) out.print(m.getName() + "\t" + m.invoke(null) + "\n");
      }
    }
  }
}
