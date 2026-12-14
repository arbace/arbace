package sample;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Class instance creations with explicit type arguments (D628-2 (a)): plain, nested and of a
 * local class, an unqualified generic inner class, and qualified ones, o.new C<T>(...) and
 * this.new C<T>(...), whose class is a member of the qualifier's type while its type arguments are
 * types of the scope. The read without javac types each argument natively.
 */
public class NewTypeArgs<E> {
  class Box<T> {
    final T v;
    Box(T v) { this.v = v; }
    T get() { return v; }
  }

  static <K> List<K> plain(K k) {
    List<K> l = new ArrayList<K>();
    l.add(k);
    Map<String, List<Integer>> m = new HashMap<String, List<Integer>>();
    m.put("n", new ArrayList<Integer>(List.of(1, 2)));
    return l;
  }

  Box<E> inner(E e) { return new Box<E>(e); }

  Box<String> self() { return this.new Box<String>("self"); }

  static NewTypeArgs<Integer>.Box<String> qualified(NewTypeArgs<Integer> o) { return o.new Box<String>("q"); }

  static NewTypeArgs<Integer>.Box<List<String>> qualifiedNested(NewTypeArgs<Integer> o) {
    return o.new Box<List<String>>(new ArrayList<String>());
  }

  static int sum() {
    NewTypeArgs<Integer> o = new NewTypeArgs<Integer>();
    return plain("a").size() + o.inner(4).get() + qualified(o).get().length() + o.self().get().length()
        + qualifiedNested(o).get().size();
  }
}
