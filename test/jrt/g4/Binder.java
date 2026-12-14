// A35 of the Ghidra case study's G4 plan (doc/go/JRT-NOTES.md, "As built: G4's A35"): generic signatures and reflective
// field writes at run time, as gson binds JSON to a class (CharsetInfoManager's CharsetInfoConfigFile): Field.getGenericType,
// Method.getGenericReturnType and getGenericParameterTypes, ParameterizedType, TypeVariable, WildcardType and
// GenericArrayType with their toString and equals, TypeToken-style capture through Class.getGenericSuperclass, the type
// parameters of a class, a final instance field written after setAccessible(true), a static final field and a record's
// field refused, the no-argument instantiation (a private constructor made accessible; Unsafe.allocateInstance for a
// class without one), and the runtime annotations (@SerializedName-style) with their members. Prints "ok", exit 0.
package jrtg4;

import java.lang.annotation.*;
import java.lang.reflect.*;
import java.util.*;

public class Binder {
    static int fails;

    static void check(boolean ok, String what) {
        if (!ok) {
            fails++;
            System.out.println("FAIL: " + what);
        }
    }

    @Retention(RetentionPolicy.RUNTIME)
    @Target({ElementType.FIELD, ElementType.METHOD})
    @interface Named {
        String value();
        String[] alternate() default {};
    }

    // gson's TypeToken
    abstract static class TypeRef<T> {
        final Type type;

        protected TypeRef() {
            Type s = getClass().getGenericSuperclass();
            type = ((ParameterizedType) s).getActualTypeArguments()[0];
        }
    }

    static class CharsetInfo {
        @Named(value = "name", alternate = {"id", "alias"})
        private String name;
        private final int priority = 5; // a final instance field
        private final List<String> aliases = new ArrayList<>();
        Map<String, List<Integer>> index;
        List<? extends Number> numbers;
        List<? super Integer> sink;
        Set<String>[] sets;
        int[] primes;
        public static final String KIND = "k";
        private CharsetInfo() { }
    }

    static class Config<T extends Comparable<T> & java.io.Serializable, U> {
        T first;
        List<T> all;
        U[] arr;
        Map<T, U> map;

        <R extends Number> R pick(List<? extends R> from, Map<String, ? super T> into, T t) throws java.io.IOException {
            return null;
        }

        List<Map<String, T>> nested() {
            return null;
        }
    }

    static class Derived extends Config<String, Integer> implements Comparable<Derived>, java.util.function.Supplier<List<String>> {
        public int compareTo(Derived o) {
            return 0;
        }

        public List<String> get() {
            return null;
        }
    }

    record Point(int x, List<String> tags) { }

    static class NoCtor {
        final String s;

        NoCtor(String s) {
            this.s = s;
            throw new IllegalStateException("never run by allocateInstance");
        }
    }

    static Field field(Class<?> c, String n) throws Exception {
        return c.getDeclaredField(n);
    }

    public static void main(String[] args) throws Exception {
        // field generic types and their toString
        check(field(CharsetInfo.class, "aliases").getGenericType().toString().equals("java.util.List<java.lang.String>"),
                "List<String>: " + field(CharsetInfo.class, "aliases").getGenericType());
        check(field(CharsetInfo.class, "index").getGenericType().getTypeName()
                .equals("java.util.Map<java.lang.String, java.util.List<java.lang.Integer>>"),
                "nested: " + field(CharsetInfo.class, "index").getGenericType().getTypeName());
        check(field(CharsetInfo.class, "numbers").getGenericType().toString().equals("java.util.List<? extends java.lang.Number>"),
                "wildcard upper: " + field(CharsetInfo.class, "numbers").getGenericType());
        check(field(CharsetInfo.class, "sink").getGenericType().toString().equals("java.util.List<? super java.lang.Integer>"),
                "wildcard lower: " + field(CharsetInfo.class, "sink").getGenericType());
        Type sets = field(CharsetInfo.class, "sets").getGenericType();
        check(sets instanceof GenericArrayType && sets.toString().equals("java.util.Set<java.lang.String>[]"), "generic array: " + sets);
        check(((GenericArrayType) sets).getGenericComponentType() instanceof ParameterizedType, "component type");
        check(field(CharsetInfo.class, "primes").getGenericType() == int[].class, "int[] is its class");
        check(field(CharsetInfo.class, "name").getGenericType() == String.class, "an unparameterized field's type is its class");
        ParameterizedType pt = (ParameterizedType) field(CharsetInfo.class, "index").getGenericType();
        check(pt.getRawType() == Map.class && pt.getOwnerType() == null, "raw type and owner");
        check(pt.getActualTypeArguments().length == 2 && pt.getActualTypeArguments()[0] == String.class, "type arguments");
        ParameterizedType inner = (ParameterizedType) pt.getActualTypeArguments()[1];
        check(inner.getRawType() == List.class && inner.getActualTypeArguments()[0] == Integer.class, "the inner argument");
        WildcardType wt = (WildcardType) ((ParameterizedType) field(CharsetInfo.class, "numbers").getGenericType()).getActualTypeArguments()[0];
        check(wt.getUpperBounds().length == 1 && wt.getUpperBounds()[0] == Number.class && wt.getLowerBounds().length == 0, "wildcard bounds");
        // equals and hashCode of the JDK's implementations across two reads
        check(field(CharsetInfo.class, "aliases").getGenericType().equals(field(CharsetInfo.class, "aliases").getGenericType()), "equal types");
        check(field(CharsetInfo.class, "aliases").getGenericType().hashCode() == field(CharsetInfo.class, "aliases").getGenericType().hashCode(), "equal hash codes");
        check(!field(CharsetInfo.class, "aliases").getGenericType().equals(field(Config.class, "all").getGenericType()), "unequal types");

        // type variables
        TypeVariable<Class<Config>>[] tps = Config.class.getTypeParameters();
        check(tps.length == 2 && tps[0].getName().equals("T") && tps[1].getName().equals("U"), "type parameters");
        Type[] bounds = tps[0].getBounds();
        check(bounds.length == 2 && bounds[0] instanceof ParameterizedType && bounds[0].toString().equals("java.lang.Comparable<T>")
                && bounds[1] == java.io.Serializable.class, "bounds of T: " + Arrays.toString(bounds));
        check(tps[1].getBounds().length == 1 && tps[1].getBounds()[0] == Object.class, "bounds of U");
        check(tps[0].getGenericDeclaration() == Config.class, "the declaration");
        Type ft = field(Config.class, "first").getGenericType();
        check(ft instanceof TypeVariable && ft.equals(tps[0]) && ft.toString().equals("T"), "a field of type T: " + ft);
        check(field(Config.class, "arr").getGenericType().toString().equals("U[]")
                && field(Config.class, "arr").getGenericType() instanceof GenericArrayType, "U[]");
        check(field(Config.class, "map").getGenericType().toString().equals("java.util.Map<T, U>"), "Map<T, U>");

        // methods
        Method pick = null;
        for (Method m : Config.class.getDeclaredMethods()) if (m.getName().equals("pick")) pick = m;
        check(pick.getGenericReturnType() instanceof TypeVariable && pick.getGenericReturnType().toString().equals("R"), "return type R");
        check(pick.getTypeParameters().length == 1 && pick.getTypeParameters()[0].getBounds()[0] == Number.class, "R extends Number");
        Type[] ps = pick.getGenericParameterTypes();
        check(ps.length == 3 && ps[0].toString().equals("java.util.List<? extends R>")
                && ps[1].toString().equals("java.util.Map<java.lang.String, ? super T>") && ps[2].toString().equals("T"),
                "parameter types " + Arrays.toString(ps));
        check(pick.getGenericExceptionTypes().length == 1 && pick.getGenericExceptionTypes()[0] == java.io.IOException.class, "throws");
        check(pick.getParameterTypes()[0] == List.class && pick.getReturnType() == Number.class, "erased types: " + pick.getReturnType());
        Method nested = Config.class.getDeclaredMethod("nested");
        check(nested.getGenericReturnType().toString().equals("java.util.List<java.util.Map<java.lang.String, T>>"),
                "nested return: " + nested.getGenericReturnType());
        check(pick.toGenericString().contains("<R extends java.lang.Number> R") && pick.toGenericString().contains("pick("), "toGenericString: " + pick.toGenericString());

        // TypeToken-style capture
        Type t1 = new TypeRef<List<String>>() { }.type;
        check(t1 instanceof ParameterizedType && t1.toString().equals("java.util.List<java.lang.String>"), "captured " + t1);
        Type t2 = new TypeRef<Map<String, int[]>>() { }.type;
        check(t2.toString().equals("java.util.Map<java.lang.String, int[]>"), "captured map " + t2);
        Type t3 = new TypeRef<List<? extends Number>[]>() { }.type;
        check(t3 instanceof GenericArrayType && t3.toString().equals("java.util.List<? extends java.lang.Number>[]"), "captured array " + t3);
        check(new TypeRef<List<String>>() { }.type.equals(t1), "captured twice, equal");
        check(new TypeRef<String>() { }.type == String.class, "a plain class");

        // superclass and interfaces with type arguments
        Type sup = Derived.class.getGenericSuperclass();
        check(sup.toString().equals("jrtg4.Binder$Config<java.lang.String, java.lang.Integer>"), "superclass: " + sup);
        check(((ParameterizedType) sup).getOwnerType() == Binder.class, "the owner of a nested class");
        Type[] ifs = Derived.class.getGenericInterfaces();
        check(ifs.length == 2 && ifs[0].toString().equals("java.lang.Comparable<jrtg4.Binder$Derived>")
                && ifs[1].toString().equals("java.util.function.Supplier<java.util.List<java.lang.String>>"), "interfaces: " + Arrays.toString(ifs));
        check(Object.class.getGenericSuperclass() == null && Derived.class.getSuperclass() == Config.class, "erased superclass");
        check(Config.class.toGenericString().equals("static class jrtg4.Binder$Config<T extends java.lang.Comparable<T> & java.io.Serializable,U>"),
                "class toGenericString: " + Config.class.toGenericString());

        // the binder: create, then write every kind of field
        Constructor<CharsetInfo> k = CharsetInfo.class.getDeclaredConstructor();
        k.setAccessible(true);
        CharsetInfo ci = k.newInstance();
        Field name = field(CharsetInfo.class, "name");
        Named n = name.getAnnotation(Named.class);
        check(n != null && n.value().equals("name") && Arrays.equals(n.alternate(), new String[] {"id", "alias"}), "annotation members");
        check(field(CharsetInfo.class, "aliases").getAnnotation(Named.class) == null, "no annotation");
        name.setAccessible(true);
        name.set(ci, "UTF-8");
        check("UTF-8".equals(name.get(ci)), "a private field written");
        Field prio = field(CharsetInfo.class, "priority");
        check(Modifier.isFinal(prio.getModifiers()), "final");
        try {
            prio.set(ci, 9);
            check(false, "a final field written without setAccessible");
        } catch (IllegalAccessException e) {
            check(e.getMessage().contains("final"), "the refusal's message: " + e.getMessage());
        }
        prio.setAccessible(true);
        prio.set(ci, 9); // allowed for an instance field of an ordinary class (JDK 26 warns once on stderr)
        check(prio.getInt(ci) == 9, "a final instance field written after setAccessible(true): " + prio.getInt(ci));
        prio.setInt(ci, 11);
        check(prio.get(ci).equals(11), "setInt on it");
        Field al = field(CharsetInfo.class, "aliases");
        al.setAccessible(true);
        al.set(ci, new LinkedList<String>(List.of("utf8")));
        check(al.get(ci) instanceof LinkedList && ((List<?>) al.get(ci)).get(0).equals("utf8"), "a final reference field written");
        Field kind = field(CharsetInfo.class, "KIND");
        kind.setAccessible(true);
        try {
            kind.set(null, "x");
            check(false, "a static final field written");
        } catch (IllegalAccessException e) {
            check(e.getMessage().contains("static final"), "static final refused: " + e.getMessage());
        }
        check("k".equals(kind.get(null)), "the static final read");
        Field idx = field(CharsetInfo.class, "index");
        Map<String, List<Integer>> mm = new HashMap<>();
        mm.put("a", List.of(1));
        idx.set(ci, mm); // package-private: no setAccessible needed from the same package
        check(ci.index == mm, "a package field");
        Field primes = field(CharsetInfo.class, "primes");
        primes.set(ci, new int[] {2, 3, 5});
        check(ci.primes.length == 3, "an int[] field");
        try {
            primes.set(ci, "no");
            check(false, "a wrong type written");
        } catch (IllegalArgumentException e) {
            check(true, "wrong type");
        }
        // a record's field is final and refused even after setAccessible
        Point p = new Point(1, List.of("a"));
        Field px = Point.class.getDeclaredField("x");
        px.setAccessible(true);
        try {
            px.set(p, 2);
            check(false, "a record's field written");
        } catch (IllegalAccessException e) {
            check(e.getMessage().contains("final"), "record refused: " + e.getMessage());
        }
        check(Point.class.isRecord() && Point.class.getRecordComponents().length == 2
                && Point.class.getRecordComponents()[1].getGenericType().toString().equals("java.util.List<java.lang.String>"),
                "record components' generic types");

        // no-argument instantiation without a constructor: sun.misc.Unsafe.allocateInstance, as gson's UnsafeAllocator
        // -Djrt.alloc=false: the interpreted run (test/jrt/g4/check), whose classes are the interpreter's, which have no C_Alloc (A35 covers
        // translated classes: j2g's C_Alloc, the test/programs/databind build)
        if (!"false".equals(System.getProperty("jrt.alloc"))) try {
            Class<?> uc = Class.forName("sun.misc.Unsafe");
            Field f = uc.getDeclaredField("theUnsafe");
            f.setAccessible(true);
            Object unsafe = f.get(null);
            Object o = uc.getMethod("allocateInstance", Class.class).invoke(unsafe, NoCtor.class);
            check(o instanceof NoCtor && ((NoCtor) o).s == null, "allocateInstance: no constructor run, fields default");
            Field s = field(NoCtor.class, "s");
            s.setAccessible(true);
            s.set(o, "bound");
            check("bound".equals(((NoCtor) o).s), "a final field of an allocated object written");
        } catch (ClassNotFoundException e) {
            check(false, "sun.misc.Unsafe is absent");
        }
        check(thrownBy(() -> NoCtor.class.getDeclaredConstructor()), "no no-argument constructor: NoSuchMethodException");
        System.out.println(fails == 0 ? "ok" : "FAILED " + fails);
        System.exit(fails == 0 ? 0 : 1);
    }

    interface Body {
        void run() throws Exception;
    }

    static boolean thrownBy(Body b) {
        try {
            b.run();
            return false;
        } catch (NoSuchMethodException e) {
            return true;
        } catch (Exception e) {
            return false;
        }
    }
}
