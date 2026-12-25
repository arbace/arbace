package p738;

import java.util.*;
import java.util.concurrent.*;
import java.util.function.*;

// A class over a class of the JDK that only inherits an interface's default, implementing a JDK interface that overrides it: the most
// specific default runs (JVMS 5.4.3.3, 5.4.6), a class's own method before any (jdk pairs found by reflection).
public class WorldDefault {
  static StringBuilder log = new StringBuilder();
  // AbstractMap inherits Map's defaults; ConcurrentMap overrides them (putIfAbsent, not put)
  static class Rm extends AbstractMap<String, String> implements ConcurrentMap<String, String> {
    final Map<String, String> m = new TreeMap<>();
    public Set<Map.Entry<String, String>> entrySet() { return m.entrySet(); }
    public String get(Object k) { log.append('g'); return m.get(k); }
    public boolean containsKey(Object k) { log.append('c'); return m.containsKey(k); }
    public String put(String k, String v) { log.append('p'); return m.put(k, v); }
    public String putIfAbsent(String k, String v) { log.append('P'); return m.putIfAbsent(k, v); }
    public boolean remove(Object k, Object v) { log.append('D'); return m.remove(k, v); }
    public boolean replace(String k, String a, String b) { log.append('R'); return m.replace(k, a, b); }
    public String replace(String k, String v) { log.append('r'); return m.replace(k, v); }
  }
  static class Sm extends Rm {
    public String computeIfAbsent(String k, Function<? super String, ? extends String> f) { log.append('S'); return super.computeIfAbsent(k, f); }
    public String merge(String k, String v, BiFunction<? super String, ? super String, ? extends String> f) { log.append('S'); return super.merge(k, v, f); }
    String ref() { BiFunction<String, String, String> g = super::getOrDefault; return g.apply("zz", "d"); }
  }
  // the class's own method and its program superclass's win
  static class Own extends Rm { public String computeIfAbsent(String k, Function<? super String, ? extends String> f) { return "own"; } }
  static class Own2 extends Own { }
  // a program's interface between
  interface Ci extends ConcurrentMap<String, String> { }
  static class Cm extends Rm implements Ci { }
  interface Di extends ConcurrentMap<String, String> { default String getOrDefault(Object k, String d) { return "Di"; } }
  static class Dm extends Rm implements Di { String sup() { return super.getOrDefault("q", "sup"); } }
  static class Em extends Dm { String sup() { return super.getOrDefault("q", "sup"); } }
  // SequencedMap beside ConcurrentMap: it inherits Map's defaults and says nothing of ConcurrentMap's
  static class Qm extends Rm implements SequencedMap<String, String> { public SequencedMap<String, String> reversed() { return null; } }
  // IdentityHashMap has get and put of its own, not these
  static class Im extends IdentityHashMap<String, String> implements ConcurrentMap<String, String> {
    public String putIfAbsent(String k, String v) { log.append('P'); return super.put(k, v); }
    public String replace(String k, String v) { log.append('r'); return super.put(k, v); }
  }
  static abstract class Ab extends AbstractCollection<String> {
    public Iterator<String> iterator() { return List.of("q").iterator(); }
    public int size() { return 1; }
  }
  static class Zs extends Ab implements Set<String> { }
  static class Zt extends Zs { boolean sup() { return super.spliterator().hasCharacteristics(Spliterator.DISTINCT); } }
  static class Zc extends Ab { }
  // Object above: the interface's own
  static class Ob implements Iterator<String> { public boolean hasNext() { return false; } public String next() { return null; } }
  static class Oc extends Ob { public void remove() { log.append('O'); super.remove(); } }

  interface Row { Object get() throws Throwable; }
  static void row(String n, Row r) {
    log.setLength(0);
    Object v;
    try { v = r.get(); } catch (Throwable e) { v = e; }
    System.out.println(n + "=" + v + " " + log);
  }
  public static void main(String[] args) throws Exception {
    Rm r = new Rm(); Sm s = new Sm(); Cm c = new Cm();
    row("virtual", () -> r.computeIfAbsent("a", k -> k + "1"));
    row("asMap", () -> ((Map<String, String>) r).computeIfAbsent("b", k -> k + "1"));
    row("present", () -> r.computeIfPresent("a", (k, v) -> v + "2"));
    row("compute", () -> r.compute("a", (k, v) -> null));
    row("merge", () -> r.merge("b", "x", (x, y) -> x + y));
    row("getOr", () -> r.getOrDefault("n", "d"));
    row("replaceAll", () -> { r.replaceAll((k, v) -> v + "!"); return r.m; });
    row("super", () -> s.computeIfAbsent("c", k -> "2"));
    row("superMerge", () -> s.merge("c", "x", (x, y) -> x + y));
    row("superRef", () -> s.ref());
    row("world", () -> Collections.synchronizedMap(r).computeIfAbsent("w", k -> k));
    row("reflect", () -> Map.class.getMethod("getOrDefault", Object.class, Object.class).invoke(r, "n", "d"));
    row("own", () -> new Own().computeIfAbsent("a", k -> k));
    row("own2", () -> ((Map<String, String>) new Own2()).computeIfAbsent("a", k -> k));
    row("ci", () -> c.computeIfAbsent("a", k -> k));
    row("di", () -> new Dm().getOrDefault("q", "d"));
    row("diSuper", () -> new Dm().sup());
    row("diSuper2", () -> new Em().sup());
    row("sequenced", () -> new Qm().getOrDefault("n", "d"));
    row("identity", () -> new Im().computeIfAbsent("a", k -> k));
    row("identityOr", () -> new Im().getOrDefault("a", "d"));
    row("set", () -> new Zs().spliterator().hasCharacteristics(Spliterator.DISTINCT));
    row("setAsCollection", () -> ((Collection<String>) new Zs()).spliterator().hasCharacteristics(Spliterator.DISTINCT));
    row("setSuper", () -> new Zt().sup());
    row("collection", () -> new Zc().spliterator().hasCharacteristics(Spliterator.DISTINCT));
    row("object", () -> { new Oc().remove(); return 0; });
  }
}
