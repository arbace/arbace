package p738;

import java.util.function.*;
import p738.pk.*;

/* A package-private method of a program's class and a method of the same name and types in a class of another package: a call in the
   superclass's package runs its own (JVMS 5.4.5), one in the class's package the class's; private methods and nested classes beside them. */
public class PkgOwn {
  public static class Other extends Base<String> {
    int m() { return 2; }
    public double d(long x) { return -x; }
    String text(String t) { return "Other " + t; }
    private int hidden() { return -3; }
    static int shared() { return -4; }
    int own() { return -6; }
    static String of(Other o) { return o.m() + " " + o.d(1) + " " + o.text("o") + " " + o.hidden() + " " + shared() + " " + o.own(); }
    String functions2() {
      IntSupplier lambda = () -> m(), bound = this::m, mine = this::hidden;
      ToIntFunction<Other> unbound = Other::m;
      return lambda.getAsInt() + " " + bound.getAsInt() + " " + mine.getAsInt() + " " + unbound.applyAsInt(this);
    }
  }
  static class Below extends Other {
    @Override int m() { return 32; }
    @Override int own() { return -36; }
  }
  static class OverNear extends Base.Near {
    int m() { return 42; }
    @Override public int open() { return 45; }
  }

  static void row(String name, Base<String> b) {
    System.out.println(name + ": " + b.callM() + " " + b.callD(1) + " " + b.callText("c") + " " + b.callHidden() + " " + b.callShared() + " "
        + b.callOpen() + " " + b.callOwn() + " " + Base.on(b));
    System.out.println("  nested " + Base.Nested.of(b) + " | inner " + b.inner().outer() + " | functions " + b.functions() + " | anonymous " + b.anonymous());
    if (b instanceof Other) System.out.println("  of Other " + Other.of((Other) b) + " | functions " + ((Other) b).functions2());
    if (b instanceof Base.Near) System.out.println("  of Near " + ((Base.Near) b).both());
  }

  public static void main(String[] args) {
    row("Base", new Base<String>());
    row("Other", new Other());
    row("Below", new Below());
    row("Far", new Far());
    row("Near", new Base.Near());
    row("OverNear", new OverNear());
  }
}
