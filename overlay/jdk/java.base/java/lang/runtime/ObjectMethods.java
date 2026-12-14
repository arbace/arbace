/*
 * Arbace (overlay/jdk, doc/go/JAVA-BASE.md, "As built: JB1"): jrt's own java.lang.runtime.ObjectMethods for the Go
 * build. jdk26u's (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/java/lang/runtime/ObjectMethods.java) builds the record methods from method handle
 * combinators over handles it looks up reflectively (its own private eq and hashCombiner, Objects.isNull,
 * Class.isInstance, the wrappers' hashCode), and spins hidden classes (java.lang.classfile, defineHiddenClass) for the
 * components whose type is not final. j2g compiles a record's derived equals, hashCode and toString statically
 * (J2G-SPEC: arbace.j2g.decls), so this class is reached only when a program calls bootstrap itself; the Go build has
 * no hidden classes, and its member tables list a JDK class's public members alone. Here each generated method is one
 * handle (jdk.internal.jrt.Invokers.handle) whose body does what jdk26u's combinators do, in their order:
 * - equals (R, Object)boolean: true when the two are the same object; false unless the second is an instance of the
 *   record class; else the components compared from the last to the first (jdk26u's guardWithTest chain is built
 *   from the first component outward, so the last is tested first), each getter applied to the first argument then
 *   to the second, a primitive by its wrapper's equals (Float.compare and Double.compare == 0, as jdk26u's eq), a
 *   reference by "both null, or the first non-null and equal to the second" (the equalator), false at the first
 *   difference;
 * - hashCode (R)int: 0, then for each component from the first, 31 * h + its hash (a primitive's wrapper hashCode,
 *   as Integer.hashCode(int) and the others; a reference's hashCode, 0 for null);
 * - toString (R)String: SimpleName[n1=v1, n2=v2] (StringConcatFactory's recipe: String.valueOf of each value),
 *   SimpleName[] without components.
 * bootstrap's argument checks and messages are jdk26u's text, unchanged.
 * jdk26u's text: Copyright (c) 2019, 2025, Oracle and/or its affiliates, GPL 2 with the Classpath Exception
 * (LICENSE.md); the rest Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.runtime;

import java.lang.invoke.ConstantCallSite;
import java.lang.invoke.MethodHandle;
import java.lang.invoke.MethodHandles;
import java.lang.invoke.MethodType;
import java.lang.invoke.TypeDescriptor;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

import jdk.internal.jrt.Invokers;

import static java.util.Objects.requireNonNull;

/**
 * Bootstrap methods for state-driven implementations of core methods,
 * including {@link Object#equals(Object)}, {@link Object#hashCode()}, and
 * {@link Object#toString()}.  These methods may be used, for example, by
 * Java compiler implementations to implement the bodies of {@link Object}
 * methods for record classes.
 *
 * @since 16
 */
public final class ObjectMethods {

    private ObjectMethods() { }

    /** A component's value: its getter applied to x (boxed when primitive). */
    private static Object component(MethodHandle getter, Object x) throws Throwable {
        return getter.invokeWithArguments(x);
    }

    private static MethodHandle makeEquals(Class<?> receiverClass, List<MethodHandle> getters) {
        MethodHandle[] gs = getters.toArray(new MethodHandle[0]);
        return Invokers.handle(MethodType.methodType(boolean.class, receiverClass, Object.class), a -> {
            Object x = a[0], y = a[1];
            if (x == y) return Boolean.TRUE;
            if (!receiverClass.isInstance(y)) return Boolean.FALSE;
            for (int i = gs.length - 1; i >= 0; i--) {
                Object u = component(gs[i], x), v = component(gs[i], y);
                boolean same;
                if (gs[i].type().returnType().isPrimitive()) same = u.equals(v);
                else same = (u == null) ? v == null : u.equals(v);
                if (!same) return Boolean.FALSE;
            }
            return Boolean.TRUE;
        });
    }

    private static MethodHandle makeHashCode(Class<?> receiverClass, List<MethodHandle> getters) {
        MethodHandle[] gs = getters.toArray(new MethodHandle[0]);
        return Invokers.handle(MethodType.methodType(int.class, receiverClass), a -> {
            int h = 0;
            for (MethodHandle g : gs) {
                Object u = component(g, a[0]);
                h = h * 31 + ((u == null) ? 0 : u.hashCode());
            }
            return h;
        });
    }

    private static MethodHandle makeToString(Class<?> receiverClass, MethodHandle[] getters, List<String> names) {
        String simple = receiverClass.getSimpleName();
        MethodHandle[] gs = getters.clone();
        String[] ns = names.toArray(new String[0]);
        return Invokers.handle(MethodType.methodType(String.class, receiverClass), a -> {
            StringBuilder sb = new StringBuilder(simple).append('[');
            for (int i = 0; i < gs.length; i++) {
                if (i > 0) sb.append(", ");
                sb.append(ns[i]).append('=').append(String.valueOf(component(gs[i], a[0])));
            }
            return sb.append(']').toString();
        });
    }

    /**
     * Bootstrap method to generate the {@link Object#equals(Object)},
     * {@link Object#hashCode()}, and {@link Object#toString()} methods, based
     * on a description of the component names and accessor methods, for either
     * {@code invokedynamic} call sites or dynamic constant pool entries.
     *
     * @param lookup       a lookup (ignored)
     * @param methodName   the name of the method to generate, which must be one of
     *                     {@code "equals"}, {@code "hashCode"}, or {@code "toString"}
     * @param type         a {@link MethodType} corresponding the descriptor type
     *                     for the method, or the constant {@code MethodHandle.class}
     * @param recordClass  the record class hosting the record components
     * @param names        the list of component names, joined into a string
     *                     separated by ";", or the empty string if there are no
     *                     components
     * @param getters      method handles for the accessor methods for the components
     * @return             a call site if invoked by indy, or a method handle
     *                     if invoked by a condy
     * @throws IllegalArgumentException if the bootstrap arguments are invalid
     *                                  or inconsistent
     * @throws NullPointerException if any argument is {@code null} or if any element
     *                              in the {@code getters} array is {@code null}
     * @throws Throwable if any exception is thrown during call site construction
     */
    public static Object bootstrap(MethodHandles.Lookup lookup, String methodName, TypeDescriptor type,
                                   Class<?> recordClass,
                                   String names,
                                   MethodHandle... getters) throws Throwable {
        requireNonNull(lookup);
        requireNonNull(methodName);
        requireNonNull(type);
        requireNonNull(recordClass);
        requireNonNull(names);
        requireNonNull(getters);
        Arrays.stream(getters).forEach(Objects::requireNonNull);
        MethodType methodType;
        if (type instanceof MethodType mt)
            methodType = mt;
        else {
            methodType = null;
            if (!MethodHandle.class.equals(type))
                throw new IllegalArgumentException(type.toString());
        }
        List<MethodHandle> getterList = List.of(getters);
        MethodHandle handle = switch (methodName) {
            case "equals"   -> {
                if (methodType != null && !methodType.equals(MethodType.methodType(boolean.class, recordClass, Object.class)))
                    throw new IllegalArgumentException("Bad method type: " + methodType);
                yield makeEquals(recordClass, getterList);
            }
            case "hashCode" -> {
                if (methodType != null && !methodType.equals(MethodType.methodType(int.class, recordClass)))
                    throw new IllegalArgumentException("Bad method type: " + methodType);
                yield makeHashCode(recordClass, getterList);
            }
            case "toString" -> {
                if (methodType != null && !methodType.equals(MethodType.methodType(String.class, recordClass)))
                    throw new IllegalArgumentException("Bad method type: " + methodType);
                List<String> nameList = "".equals(names) ? List.of() : List.of(names.split(";"));
                if (nameList.size() != getterList.size())
                    throw new IllegalArgumentException("Name list and accessor list do not match");
                yield makeToString(recordClass, getters, nameList);
            }
            default -> throw new IllegalArgumentException(methodName);
        };
        return methodType != null ? new ConstantCallSite(handle) : handle;
    }
}
