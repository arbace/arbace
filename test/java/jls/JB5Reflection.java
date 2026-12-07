/*
 * @test
 * @summary JB5 (doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"): reflection's members jrt gained (AccessibleObject's
 *          annotation members and constructor, Executable's through an Executable, Member.PUBLIC, DECLARED and
 *          accessFlags, Class's nests and signers, ClassLoader.setSigners, Enum.describeConstable, Record.toString,
 *          Annotation's equals, hashCode and toString, Reference.clone, Package.isCompatibleWith and isSealed(URL)),
 *          and Class.isSealed and getPermittedSubclasses (JBS54 (a): a permits clause's order, javac's inferred permits,
 *          an enum with a constant's class body, java.base's sealed classes jrt has whole), against the JDK's run
 */
import java.lang.annotation.Annotation;
import java.lang.annotation.Repeatable;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.ref.WeakReference;
import java.lang.reflect.AccessibleObject;
import java.lang.reflect.Executable;
import java.lang.reflect.Member;
import java.lang.reflect.Method;
import java.net.URI;
import java.util.Arrays;
import java.util.TreeSet;

public class JB5Reflection {
    @Retention(RetentionPolicy.RUNTIME) @interface Ann { int value(); }
    @Retention(RetentionPolicy.RUNTIME) @Repeatable(Tags.class) @interface Tag { String value(); }
    @Retention(RetentionPolicy.RUNTIME) @interface Tags { Tag[] value(); }

    enum Color { RED, GREEN }

    record Point(int x, String name) {}

    @Ann(1) @Tag("a") @Tag("b")
    public static <T extends Comparable<T>> T annotated(@Ann(2) int x, T t) { return t; }

    @Ann(1)
    public void same() {}

    static class Signing extends ClassLoader {
        Signing() { super("signing", null); }
        void sign(Class<?> c, Object[] signers) { setSigners(c, signers); }
    }

    static class Ref extends WeakReference<Object> {
        Ref() { super(null); }
        Object copy() throws CloneNotSupportedException { return clone(); }
    }

    // JBS54 (a): sealed types, a permits clause not in declaration order, inferred permits, an enum's constant body
    sealed interface Shape permits Square, Circle {}
    record Circle(int r) implements Shape {}
    static final class Square implements Shape {}
    static sealed abstract class Node {}
    static final class Leaf extends Node {}
    static non-sealed class Branch extends Node {}
    static final class Twig extends Branch {}
    enum Op {
        PLUS { int apply(int a) { return a; } }, NEG;
        int apply(int a) { return -a; }
    }

    static String thrown(Runnable r) {
        try { r.run(); return "nothing thrown"; } catch (Throwable e) { return e.getClass().getName() + ": " + e.getMessage(); }
    }

    @SuppressWarnings("deprecation")
    static void accessible() throws Exception {
        Method m = JB5Reflection.class.getDeclaredMethod("annotated", int.class, Comparable.class);
        Executable e = m;
        System.out.println("Executable: " + e.getName() + " " + e.getAnnotation(Ann.class).value() + " "
                           + e.getAnnotationsByType(Tag.class).length + " " + e.getDeclaredAnnotations().length + " "
                           + ((Ann) e.getParameterAnnotations()[0][0]).value() + " " + e.getParameterAnnotations()[1].length + " "
                           + e.getTypeParameters().length + " " + e.getTypeParameters()[0].getName());
        System.out.println("toGenericString: " + e.toGenericString().replace(JB5Reflection.class.getName(), "JB5Reflection"));
        AccessibleObject ao = m;
        System.out.println("AccessibleObject: " + ((Ann) ao.getAnnotation(Ann.class)).value() + " " + ao.getAnnotations().length + " "
                           + ao.getAnnotationsByType(Tag.class).length + " " + ((Ann) ao.getDeclaredAnnotation(Ann.class)).value() + " "
                           + ao.getDeclaredAnnotations().length + " " + ao.getDeclaredAnnotationsByType(Tag.class).length + " "
                           + ao.isAnnotationPresent(Tags.class));
        AccessibleObject plain = new AccessibleObject() {};
        System.out.println("a plain AccessibleObject: " + plain.isAccessible());
        System.out.println("  getAnnotation: " + thrown(() -> plain.getAnnotation(Ann.class)));
        System.out.println("  getAnnotations: " + thrown(() -> plain.getAnnotations()));
        System.out.println("  getAnnotationsByType: " + thrown(() -> plain.getAnnotationsByType(Ann.class)));
        System.out.println("  getDeclaredAnnotation: " + thrown(() -> plain.getDeclaredAnnotation(Ann.class)));
        System.out.println("  getDeclaredAnnotations: " + thrown(() -> plain.getDeclaredAnnotations()));
        System.out.println("  getDeclaredAnnotationsByType: " + thrown(() -> plain.getDeclaredAnnotationsByType(Ann.class)));
        System.out.println("  isAnnotationPresent: " + thrown(() -> plain.isAnnotationPresent(Ann.class)));
        Member mem = m;
        System.out.println("Member: " + Member.PUBLIC + " " + Member.DECLARED + " " + mem.accessFlags() + " "
                           + ((Member) JB5Reflection.class.getDeclaredField("x")).accessFlags());
        Member own = new Member() {
            public Class<?> getDeclaringClass() { return JB5Reflection.class; }
            public String getName() { return "own"; }
            public int getModifiers() { return 1; }
            public boolean isSynthetic() { return false; }
        };
        System.out.println("  a Member without accessFlags: " + thrown(() -> own.accessFlags()));
        Annotation a1 = m.getAnnotation(Ann.class);
        Annotation a2 = JB5Reflection.class.getDeclaredMethod("same").getAnnotation(Ann.class);
        Annotation a3 = (Annotation) e.getParameterAnnotations()[0][0];
        System.out.println("Annotation: " + a1.equals(a2) + " " + a1.equals(a3) + " " + (a1.hashCode() == a2.hashCode()) + " "
                           + a1.hashCode() + " " + a3.hashCode() + " "
                           + a1.toString().replace(JB5Reflection.class.getName(), "JB5Reflection"));
    }

    int x;

    static class Nests {
        static class A {}
        class B { class C {} }
        interface I {}
    }

    static void classes() throws Exception {
        Class<?> host = JB5Reflection.class;
        System.out.println("nestmates: " + Nests.B.C.class.isNestmateOf(Nests.A.class) + " " + Nests.A.class.isNestmateOf(host) + " "
                           + host.isNestmateOf(host) + " " + int.class.isNestmateOf(int.class) + " " + String.class.isNestmateOf(host) + " "
                           + int[].class.isNestmateOf(Object.class));
        try { host.isNestmateOf(null); } catch (NullPointerException ex) { System.out.println("isNestmateOf(null): NullPointerException"); }
        Class<?>[] ms = Nests.B.class.getNestMembers();
        TreeSet<String> names = new TreeSet<>();
        for (Class<?> c : ms) if (c.getEnclosingClass() == Nests.class || c.getEnclosingClass() == Nests.B.class) names.add(c.getSimpleName());
        System.out.println("nest members: host first " + (ms[0] == host) + ", of Nests: " + names + ", int: "
                           + Arrays.toString(int.class.getNestMembers()));
        System.out.println("signers: " + Nests.A.class.getSigners());
        Object[] signers = {"s1", "s2"};
        new Signing().sign(Nests.A.class, signers);
        Object[] got = Nests.A.class.getSigners();
        System.out.println("signed: " + Arrays.toString(got) + " a copy " + (got != signers));
        new Signing().sign(int.class, signers);
        System.out.println("a primitive class's: " + int.class.getSigners());
        System.out.println("describeConstable: " + Color.GREEN.describeConstable().get().constantName() + " "
                           + Color.GREEN.describeConstable().get().constantType().displayName());
        Record r = new Point(1, "p");
        System.out.println("Record: " + r + " " + r.equals(new Point(1, "p")) + " " + (r.hashCode() == new Point(1, "p").hashCode()));
        System.out.println("Reference.clone: " + thrown(() -> {
            try { new Ref().copy(); } catch (CloneNotSupportedException ex) { throw new RuntimeException(ex); }
        }));
        Package pk = host.getPackage();
        System.out.println("package: " + (pk != null));
        if (pk != null) {
            System.out.println("  isCompatibleWith: " + thrown(() -> pk.isCompatibleWith("1.0")));
            System.out.println("  isSealed(URL): " + pk.isSealed(URI.create("file:/jb5/").toURL()) + " " + pk.isSealed());
        }
    }

    static String names(Class<?>[] cs) {
        if (cs == null) return "null";
        StringBuilder b = new StringBuilder("[");
        for (Class<?> c : cs) b.append(b.length() > 1 ? " " : "").append(c.getName().replace(JB5Reflection.class.getName(), "H"));
        return b.append("]").toString();
    }

    static void sealed() {
        Class<?>[] cs = {Shape.class, Node.class, Op.class, Circle.class, Square.class, Branch.class, Twig.class, Color.class,
                         Point.class, Executable.class, Thread.Builder.class, Thread.Builder.OfVirtual.class, Object.class,
                         String.class, int.class, Shape[].class, Op.PLUS.getClass()};
        for (Class<?> c : cs) {
            System.out.println("sealed " + c.getName().replace(JB5Reflection.class.getName(), "H") + ": " + c.isSealed() + " "
                               + names(c.getPermittedSubclasses()));
        }
        Class<?>[] a = Shape.class.getPermittedSubclasses();
        a[0] = null;
        System.out.println("getPermittedSubclasses copied: " + names(Shape.class.getPermittedSubclasses()));
        System.out.println("Op.PLUS.apply: " + Op.PLUS.apply(2) + " " + Op.NEG.apply(2));
    }

    public static void main(String[] args) throws Exception {
        accessible();
        classes();
        sealed();
    }
}
