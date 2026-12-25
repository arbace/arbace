package p738.pk;

import java.util.function.*;

/* PkgOwn's superclass, in a package of its own: package-private methods that PkgOwn's classes declare again (JVMS 5.4.5: they override
   nothing), and the calls of them in this package. */
public class Base<T> {
  int m() { return 1; }
  double d(long x) { return x + 0.5; }
  String text(T t) { return "Base " + t; }
  int hidden() { return 3; }
  int shared() { return 4; }
  int open() { return 5; }
  private int own() { return 6; }

  public int callM() { return m(); }
  public double callD(long x) { return d(x); }
  public String callText(T t) { return text(t); }
  public int callHidden() { return this.hidden(); }
  public int callShared() { return shared(); }
  public int callOpen() { return open(); }
  public int callOwn() { return own(); }
  public static int on(Base<?> b) { return b.m(); }

  /* the same calls from the classes nested beside them, a lambda and method references */
  public static class Nested {
    public static String of(Base<String> b) { return b.m() + " " + b.d(2) + " " + b.text("n") + " " + b.hidden() + " " + b.own() + " " + b.open(); }
  }
  public class Inner {
    public String outer() { return m() + " " + d(3) + " " + hidden() + " " + own() + " " + Base.this.shared(); }
  }
  public Inner inner() { return new Inner(); }
  public String functions() {
    IntSupplier lambda = () -> m(), bound = this::m, mine = this::own;
    ToIntFunction<Base<T>> unbound = Base::m;
    return lambda.getAsInt() + " " + bound.getAsInt() + " " + unbound.applyAsInt(this) + " " + mine.getAsInt();
  }
  public String anonymous() {
    return new Object() { @Override public String toString() { return m() + " " + own(); } }.toString();
  }

  /* overrides in this package: one that stays package-private, and one that is public, so that a class of any package overrides it */
  public static class Near extends Base<String> {
    @Override int m() { return 11; }
    @Override public int open() { return 15; }
    int superM() { return super.m(); }
    public String both() { return m() + " " + superM(); }
  }
}
