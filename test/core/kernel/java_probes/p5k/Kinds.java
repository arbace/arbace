package p5k;

import java.io.*;
import java.lang.annotation.*;
import java.lang.reflect.*;
import java.util.*;
import java.util.function.*;

/** A5: a class of every kind a Java nest has, its reflection's view and its behaviour printed (doc/core/SPEC.md 24.24). */
public class Kinds {
    @Retention(RetentionPolicy.RUNTIME) @Target({ElementType.TYPE, ElementType.FIELD, ElementType.METHOD, ElementType.PARAMETER})
    @interface Mark { String value() default "none"; int[] sizes() default {1, 2}; }

    static final int I = 7; static final long J = -1L << 40; static final byte B = -3; static final short S = 300;
    static final char C = '\u00e9'; static final boolean Z = true; static final float F = 1.1f; static final double D = -0.0;
    static final double N = Double.NaN; static final String T = "a\tb\u2028\"q\"";
    static int later; volatile transient int vt;

    sealed interface Shape permits Circle, Square {
        double area();
        default String show() { return name() + " " + area(); }
        private String name() { return getClass().getSimpleName(); }
        static Shape unit() { return new Square(1); }
    }
    record Circle(@Mark("r") double r) implements Shape { public double area() { return 3 * r * r; } }
    record Square(int side) implements Shape {
        Square { if (side < 0) throw new IllegalArgumentException("side " + side); }
        public double area() { return side * side; }
    }
    enum Op implements IntBinaryOperator {
        ADD { public int applyAsInt(int a, int b) { return a + b; } },
        MUL("*") { public int applyAsInt(int a, int b) { return a * b; } };
        final String sign;
        Op() { this("+"); }
        Op(String s) { sign = s; }
    }
    interface A1 { default String who() { return "A1"; } }
    interface A2 extends A1 { default String who() { return "A2"; } }
    static class HasA1 implements A1 { }
    static class Both extends HasA1 implements A2 { }

    @Mark("kept") static abstract class Base<E extends Comparable<E>> implements Serializable {
        protected E held; private int n = 5;
        Base(E e) { held = e; }
        abstract E pick(List<? super E> l) throws IOException;
        static <X extends Throwable> void raise(X x) throws X { throw x; }
        int count() { return n; }
        public int hashCode() { return 42; }
    }
    static class Sub extends Base<String> {
        Sub(String s) { super(s); }
        String pick(List<? super String> l) throws IOException { l.add(held); return held; }
    }
    interface StrFn extends Function<String, String> { String apply(String s); }
    interface Mix { long mix(int a, long b, double c, Object d, float e); }
    static class Plain { int x = 3; }
    static class FromPlain extends Plain implements Serializable { int y = 4; }

    class Inner {
        final int k;
        Inner(int k) { this.k = k; }
        class Deep { int sum() { return k + vt; } }
    }
    static class Counting extends ArrayList<String> {
        int adds;
        @Override public boolean add(String s) { adds++; return super.add(s); }
    }

    static String modifiers(int m) { return Modifier.toString(m & 0xfff) + ((m & 0x1000) != 0 ? " synthetic" : ""); }

    static void show(Class<?> c) {
        System.out.println(c.getName() + " [" + c.getSimpleName() + "] " + c.toGenericString());
        System.out.println("  " + modifiers(c.getModifiers()) + " extends " + c.getGenericSuperclass() + " implements "
            + Arrays.toString(c.getGenericInterfaces()) + " in " + c.getDeclaringClass()
            + (c.isEnum() ? " enum" : "") + (c.isRecord() ? " record" : "") + (c.isAnnotation() ? " annotation" : ""));
        List<String> l = new ArrayList<>();
        for (Field f : c.getDeclaredFields()) l.add("  " + f.toGenericString() + (f.isSynthetic() ? " synthetic" : ""));
        for (Constructor<?> k : c.getDeclaredConstructors()) l.add("  " + k.toGenericString() + " " + Arrays.toString(k.getParameterTypes()));
        for (Method m : c.getDeclaredMethods()) l.add("  " + m.toGenericString() + (m.isBridge() ? " bridge" : ""));
        Collections.sort(l);
        for (String s : l) System.out.println(s);
        Mark a = c.getDeclaredAnnotation(Mark.class);
        if (a != null) System.out.println("  @Mark " + a.value() + " " + Arrays.toString(a.sizes()));
    }

    static Object copy(Object o) throws Exception {
        ByteArrayOutputStream b = new ByteArrayOutputStream();
        try (ObjectOutputStream s = new ObjectOutputStream(b)) { s.writeObject(o); }
        return new ObjectInputStream(new ByteArrayInputStream(b.toByteArray())).readObject();
    }

    public static void main(String[] args) throws Exception {
        int base = 10; String word = "cap";
        class Local { String both(int i) { return word + (base + i); } }
        enum Dir { UP, DOWN }
        Supplier<String> anon = new Supplier<String>() { public String get() { return word + base; } };
        Class<?>[] shown = {Kinds.class, Mark.class, Shape.class, Circle.class, Square.class, Op.class, Op.ADD.getClass(),
                            Both.class, Base.class, Sub.class, FromPlain.class, Inner.class, Inner.Deep.class, Counting.class,
                            Local.class, Dir.class, anon.getClass()};
        for (Class<?> c : shown) show(c);
        System.out.println(new Circle(2).show() + ", " + Shape.unit().show() + ", " + new Circle(1).equals(new Circle(1)));
        for (Op o : Op.values()) System.out.println(o + o.sign + o.applyAsInt(6, 7) + " " + Op.valueOf("MUL").ordinal());
        System.out.println(new Both().who() + " " + new HasA1().who());
        Kinds k = new Kinds(); k.vt = 30;
        System.out.println(k.new Inner(12).new Deep().sum() + " " + new Local().both(5) + " " + anon.get() + " " + Dir.valueOf("DOWN"));
        Counting n = new Counting(); n.add("x"); n.add("y"); System.out.println(n + " " + n.adds);
        Sub s = new Sub("held"); System.out.println(s.pick(new ArrayList<Object>()) + s.count() + s.hashCode());
        FromPlain p = new FromPlain(); p.x = 9; p.y = 8; FromPlain q = (FromPlain) copy(p); System.out.println(q.x + " " + q.y);
        System.out.println(ObjectStreamClass.lookup(FromPlain.class).getSerialVersionUID() + " " + ObjectStreamClass.lookup(Base.class).getSerialVersionUID());
        System.out.println(I + " " + J + " " + B + " " + S + " " + (int) C + " " + Z + " " + F + " " + D + " " + N + " " + T.length() + " " + later);
        Field t = Kinds.class.getDeclaredField("T"); System.out.println(t.get(null).equals(T) + " " + Kinds.class.getDeclaredField("D").get(null));
        Constructor<Square> mk = Square.class.getDeclaredConstructor(int.class);
        try { mk.newInstance(-1); } catch (InvocationTargetException e) { System.out.println(e.getCause()); }
        try { Base.class.getDeclaredConstructor(Comparable.class).newInstance("x"); } catch (InstantiationException e) { System.out.println("abstract"); }
        StrFn bang = x -> x + word; Function<String, String> same = bang; Mix mix = (a, b, c, d, e) -> a + b + (long) c + d.hashCode() + (long) e + base;
        System.out.println(same.apply("a") + " " + mix.mix(1, 2L, 3.5, "", 4f));
        IntFunction<int[]> arr = int[]::new; ToIntFunction<String> len = String::length; Comparator<String> byLen = (x, y) -> len.applyAsInt(x) - len.applyAsInt(y);
        System.out.println(arr.apply(3).length + " " + byLen.compare("aaa", "b") + " " + byLen.reversed().compare("aaa", "b"));
    }
}
