package sample;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collection;
import java.util.Comparator;
import java.util.List;
import java.util.Set;
import java.util.function.Supplier;

// java-print-1211 (Java's print level, test/java/check-print.edn): three things the forms do not
// carry that javac needs back from the printer. 1. A generic method's implicit lambda in a call that
// is a receiver, which no target types, the source's explicit type argument not in the forms
// (Comparator.<Item>comparingInt(i -> i.rank).thenComparing(...), the check's runner, nine framework
// tests): printed implicit, javac infers Object and types i so; the printer types the lambda's
// parameters explicitly. 2. A lambda for overloads that differ in another parameter, not in its own
// (count(Collection, Supplier<Set<String>>), count(String, Supplier<Set<String>>), as
// ModuleDescriptor.read's): no cast, which the tags' erasures (Supplier<Set>) made wrong. 3. The
// converter's array of Arrays.asList(1L, 2L, 3L)'s varargs: its elements printed 1L, which an int
// literal does not box to.
class RecvLambda {
  static class Item {
    final String name;
    final int rank;
    Item(String name, int rank) { this.name = name; this.rank = rank; }
    String getName() { return name; }
  }

  static void sort(List<Item> l) {
    l.sort(Comparator.<Item>comparingInt(i -> i.rank).thenComparing(Item::getName));
  }

  static int count(Collection<String> c, Supplier<Set<String>> s) { return c.size() + s.get().size(); }
  static int count(String c, Supplier<Set<String>> s) { return c.length() + s.get().size(); }
  static int both(Set<String> names) { return count(new ArrayList<String>(), () -> names) + count("x", () -> names); }

  static long sum() { return Arrays.asList(1L, 2L, 3L).stream().mapToLong(i -> (long) i).sum(); }
}
