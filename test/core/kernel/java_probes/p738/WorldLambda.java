package p738;

import java.util.*;
import java.util.concurrent.Callable;
import java.util.function.*;
import java.util.stream.Stream;

// The program's interfaces that declare a JDK interface's method again, with a body or without one, as javac takes them: lambdas,
// method references and classes of them (ad027's two programs LamNeg and More on world-conflict-1224, and the shapes about them).
public class WorldLambda {
  interface Neg extends Predicate<String> { default boolean test(String s) { return !negate().test(s); } Predicate<String> negate(); }
  interface Rem extends Iterator<String> { default boolean hasNext() { return false; } default String next() { return null; } void remove(); }
  interface P extends Collection<String> { default Stream<String> stream() { return Stream.of("P"); } }
  interface Q extends P { }
  static class L extends AbstractList<String> implements P, Q { public String get(int i) { return "x"; } public int size() { return 1; } }
  static class L2 extends AbstractList<String> implements P {
    public String get(int i) { return "x"; }
    public int size() { return 1; }
    public Stream<String> stream() { return Stream.concat(P.super.stream(), Stream.of("L2")); }
  }
  interface Sp extends List<String> { default boolean isEmpty() { return false; } }
  static class Al extends ArrayList<String> implements Sp { }
  interface Nm extends Comparable<Nm> { default int compareTo(Nm o) { return 7; } String name(); }
  static class NmC implements Nm { public String name() { return "c"; } }

  // the SAM declared again at the interface's own types: a bridge beside it
  interface StrFn extends Function<String, String> { String apply(String s); }
  // its result narrower
  interface IntFn extends Function<String, Object> { @Override Integer apply(String s); }
  // a default of the JDK's narrowed, with a body
  interface Rich<A, B> extends Function<A, B> { @Override default <C> Rich<A, C> andThen(Function<? super B, ? extends C> g) { return a -> g.apply(apply(a)); } default Rich<A, B> twice() { return a -> { apply(a); return apply(a); }; } }
  // a default of the JDK's narrowed without a body: the lambda's method, its own SAM given a body
  interface Rev extends Comparator<String> { default int compare(String a, String b) { return reversed().compare(b, a); } Rev2 reversed(); }
  interface Rev2 extends Comparator<String> { }
  // two JDK interfaces of one SAM's shape; a default for one of the two
  interface Both extends Runnable, Callable<String> { default void run() { System.out.print("run "); } }
  interface Un extends UnaryOperator<String>, StrFn { default UnaryOperator<String> dup() { return s -> apply(apply(s)); } }
  // the default through one more interface, and made abstract again below it
  interface Pos extends Predicate<Integer> { default Predicate<Integer> negate() { return i -> { System.out.print("mine "); return !test(i); }; } }
  interface Pos2 extends Pos { }
  interface Pos3 extends Pos2 { boolean test(Integer i); default Predicate<Integer> and(Predicate<? super Integer> o) { return Pos2.super.and(o).negate(); } }
  interface Pos4 extends Pos { default boolean test(Integer i) { return i > 0; } Predicate<Integer> negate(); }
  // generic, the variable's bound the erasure
  interface Num<T extends Number> extends ToIntFunction<T> { int applyAsInt(T t); default Num<T> plus(int k) { return t -> applyAsInt(t) + k; } }
  // an Iterable by a lambda, its forEach the program's; an AutoCloseable without the exception
  interface Seq<T> extends Iterable<T> { default void forEach(Consumer<? super T> f) { for (T t : this) { System.out.print("e:"); f.accept(t); } } }
  interface Quiet extends AutoCloseable { void close(); }
  // Object's methods declared again count for no SAM
  interface Eqs extends Comparator<String> { boolean equals(Object o); String toString(); int hashCode(); }
  static int len(String s) { return s.length(); }
  static <T, R> R call(Function<? super T, ? extends R> f, T t) { return f.apply(t); }

  static void redeclared() {
    Neg n = () -> s -> s.isEmpty();
    System.out.println("neg " + n.test("") + " " + n.test("a") + " " + n.negate().test("") + " " + n.and(s -> true).test("a") + " " + Predicate.not(n).test("a"));
    StringBuilder b = new StringBuilder();
    Rem r = () -> b.append("removed");
    r.remove();
    System.out.println("rem " + b + " " + r.hasNext());
    Rem a = new Rem() { public void remove() { b.append("!"); } };
    a.remove();
    System.out.println("anon " + b);
  }
  static void narrower() {
    System.out.println("more " + new L().stream().toList() + " " + ((Collection<String>) new L()).stream().toList());
    System.out.println("super " + new L2().stream().toList());
    System.out.println("jdk " + new Al().isEmpty() + " " + ((Sp) new Al()).isEmpty());
  }
  static void bridges() throws Exception {
    Neg n = () -> s -> s.isEmpty();
    Nm l = () -> "l";
    Comparable c = new NmC();
    Comparable cl = l;
    System.out.println("bridge " + c.compareTo(l) + " " + cl.compareTo(c) + " " + l.name());
    System.out.println("reflect " + Comparable.class.getMethod("compareTo", Object.class).invoke(c, l) + " " + Predicate.class.getMethod("test", Object.class).invoke(n, ""));
  }
  static void functions() {
    StrFn up = String::toUpperCase;
    IntFn len = WorldLambda::len;
    System.out.println("fn " + up.apply("a") + call(up, "b") + up.andThen(len).apply("ccc") + " " + (len.apply("dd") + 1) + call(len, "ee") + up.compose((Object o) -> o + "z").apply(1));
  }
  static void rich() {
    Rich<String, Integer> rich = String::length;
    System.out.println("rich " + rich.andThen(x -> x * 2).andThen(x -> "r" + x).twice().apply("abc") + call(rich.andThen(x -> -x), "ab") + ((Function<String, Integer>) rich).andThen(x -> x + 1).apply("abcd"));
  }
  static void comparators() {
    Rev2 plain = (x, y) -> x.compareTo(y);
    Rev rev = () -> plain;
    List<String> xs = new ArrayList<>(List.of("b", "c", "a"));
    xs.sort(rev);
    System.out.print("rev " + xs);
    xs.sort(rev.thenComparing(Comparator.naturalOrder()).reversed());
    System.out.println(xs + " " + Collections.max(xs, rev) + rev.reversed().compare("a", "b"));
  }
  static void both() throws Exception {
    Both both = () -> "called";
    both.run();
    new Thread(both).run();
    System.out.println(((Callable<?>) both).call());
  }
  static void unary() {
    Un un = s -> s + "u";
    System.out.println("un " + un.dup().apply("x") + un.apply("y") + ((StrFn) un).apply("z") + ((Function<String, String>) un).andThen(un).apply("w") + Stream.iterate("i", un).limit(3).toList());
  }
  static void predicates() {
    Pos pos = i -> i > 0;
    Pos2 pos2 = i -> i > 1;
    Pos3 pos3 = i -> i > 2;
    Pos4 pos4 = () -> i -> i == 0;
    System.out.println("pos " + pos.negate().test(1) + pos2.negate().test(1) + pos3.and(pos).test(3) + pos4.negate().test(0) + pos4.test(0) + pos4.or(i -> i == 0).test(0) + ((Predicate<Integer>) pos2).negate().test(5));
  }
  static void numbers() {
    Num<Integer> num = i -> i * 2;
    System.out.println("num " + num.plus(1).applyAsInt(4) + ((ToIntFunction<Integer>) num.plus(3)).applyAsInt(1) + " " + Stream.of(1, 2).mapToInt(num).sum() + Stream.of("aa", "b").sorted(Comparator.comparingInt((Num0) String::length)).toList());
  }
  static void iterable() {
    Seq<Integer> seq = () -> List.of(1, 2).iterator();
    seq.forEach(System.out::print);
    ((Iterable<Integer>) seq).forEach(x -> System.out.print(x + ";"));
    for (int i : seq) System.out.print(i);
    System.out.println(" " + seq.spliterator().estimateSize());
  }
  static void closeable() throws Exception {
    try (Quiet q = () -> System.out.print("closed ")) { System.out.print("quiet "); }
    AutoCloseable ac = (Quiet) () -> System.out.println("again");
    ac.close();
  }
  static void object() {
    Eqs eqs = String::compareTo;
    System.out.println("eqs " + eqs.compare("a", "b") + eqs.equals(eqs) + eqs.equals(null) + eqs.reversed().compare("a", "b") + eqs.toString().contains("Lambda"));
  }
  public static void main(String[] args) throws Exception {
    redeclared(); narrower(); bridges(); functions(); rich(); comparators(); both(); unary(); predicates(); numbers(); iterable(); closeable(); object();
  }
  interface Num0 extends ToIntFunction<String> { @Override int applyAsInt(String s); }
}
