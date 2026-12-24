package lay;

import java.util.Optional;
import java.util.function.Function;
import java.util.function.LongSupplier;
import java.util.function.Supplier;

/** A long literal in a chain of ?:, after a pattern, beside an overload of int, and as a lambda's value; a float beside a double. */
class Lit {
  static String t(int a) { return "i"; }
  static String t(long a) { return "l"; }
  static String m(int a, int b) { return "ii"; }
  static String m(long a, int b) { return "li"; }
  static Object ob(boolean a, boolean c) { return a ? null : c ? 2 : 3L; }
  static <T> String k(Supplier<T> s) { return s.get().getClass().getName(); }

  static String chain(boolean a, boolean c, Object o, int i) {
    String r = t(a ? 1 : c ? 2 : 3L) + t(o instanceof String s && s.length() > 1 ? 1 : 2L) + t(a ? c ? 1 : 2 : 3L)
        + t(!a ? 1 : 2L) + m(a ? 1 : 2L, 1) + m(a ? 1 : c ? 2 : 3L, 1) + m(1L, 1) + t(a ? 1 : c ? 2 : 3);
    long shifted = (a ? 1 : c ? 2 : 3L) << 40;
    long negated = -(a ? -2147483648 : c ? 1 : 3L);
    long sum = (a ? 2147483647 : c ? 2 : 3L) + i;
    var v = a ? 1 : c ? 2 : 3L;
    v += 2147483647;
    return r + shifted + negated + sum + v + ob(a, c);
  }

  static String lambdas(boolean a) {
    Supplier<Long> s = () -> 1L;
    Supplier<Long> b = () -> { return 2L; };
    Supplier<Long> c = () -> a ? 1L : 2L;
    Supplier<Object> o = () -> 3L;
    LongSupplier p = () -> 4;
    Function<Integer, Long> f = x -> 5L;
    return k(() -> 1L) + k(() -> { return 2L; }) + k(() -> 1) + Optional.of(1).map(x -> 2L).get()
        + s.get() + b.get() + c.get() + o.get() + p.getAsLong() + f.apply(1);
  }

  static boolean floats(double d, float g, int i) {
    return d == (float) 16777217 | (float) 16777217 < d | d == (float) i | g == (float) 16777217 | g == 16777217
        | (float) 16777217 == 16777217.0 | g < i;
  }

  public static void main(String[] args) {
    System.out.println(chain(true, false, "abc", 1) + chain(false, false, 1, 1) + lambdas(true) + floats(16777217, 1, 2));
  }
}
