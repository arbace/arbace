/*
 * Arbace (overlay/jdk, java-tail3-1126; the user's decision JT2-6 (a) of 2026-11-26; since JB4, J2G-SPEC section 8.5, "As built:
 * JB4", the user's JBS3 (a) of 2026-12-07, over java.lang.invoke's VarHandle): the call sites of VarHandles whose handle is
 * not a constant j2g compiles. The JVM links a call of a VarHandle's access mode (signature polymorphic, JVMS 2.9.3) by the
 * call site's descriptor; the Go build has no linker, so the Java forms' analyzer (arbace.classes.analyze) writes such a
 * call as a call of this class: in the interpreter's code every call (*runtime-varhandles*), in compiled code (j2g,
 * arbace.j2g.code's run-time handles) a call whose handle is not one of J2G-SPEC section 8.5's constants, or one of a mode
 * the constant's static translation lacks:
 *
 *   (int) vh.getAndAdd(x, 1)   ->  VarHandles.accessI(vh, "getAndAdd", int.class, new Class<?>[] {C, int},
 *                                                     new Object[] {x, 1})
 *
 * One method per kind of return type (V Z B C S I J F D, and L: the analyzer casts its result to the call's type), the
 * arguments boxed as the call site's types box them, the site's type made of its classes; java.lang.invoke.VarHandle's
 * side (registered below by its static initializer, as Invokers' by MethodHandles') checks the handle's exact behavior,
 * the mode's support, and invokes the mode's method handle from the site's type (asType's conversions). In the
 * interpreter's code the analyzer also writes the handles' makers (Lookup.findVarHandle, findStaticVarHandle,
 * unreflectVarHandle, MethodHandles.arrayElementVarHandle), VarHandle's other methods and its fences as this class's
 * static calls (from before VarHandle was in the world, JT2-6 (a)); they call java.lang.invoke's.
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

import java.lang.invoke.MethodHandles;
import java.lang.invoke.MethodType;
import java.lang.invoke.VarHandle;
import java.lang.reflect.Field;
import java.util.Objects;

/** The call sites of the access modes of VarHandles j2g does not compile statically. */
public final class VarHandles {
    private VarHandles() { }

    /** java.lang.invoke's side: the access mode named mode of handle vh from a call site of type site. */
    public interface Access {
        Object access(Object vh, String mode, MethodType site, Object[] args);
    }

    private static volatile Access access;

    /** Called once, by VarHandle's static initializer. */
    public static void setAccess(Access a) {
        access = a;
    }

    private static Access access() {
        Access a = access;
        if (a == null) {
            // VarHandle's static initializer registers it (a handle's existence ran it; a null handle's call is here)
            MethodHandles.varHandleInvoker(VarHandle.AccessMode.GET, MethodType.methodType(Object.class));
            a = access;
        }
        return a;
    }

    private static Object access(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        Objects.requireNonNull(vh);
        return access().access(vh, mode, MethodType.methodType(r, p), a);
    }

    // ---------------------------------------------------------------------------------------
    // access modes, by the call's return type

    public static void accessV(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        access(vh, mode, r, p, a);
    }
    public static boolean accessZ(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Boolean) access(vh, mode, r, p, a);
    }
    public static byte accessB(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Byte) access(vh, mode, r, p, a);
    }
    public static char accessC(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Character) access(vh, mode, r, p, a);
    }
    public static short accessS(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Short) access(vh, mode, r, p, a);
    }
    public static int accessI(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Integer) access(vh, mode, r, p, a);
    }
    public static long accessJ(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Long) access(vh, mode, r, p, a);
    }
    public static float accessF(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Float) access(vh, mode, r, p, a);
    }
    public static double accessD(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return (Double) access(vh, mode, r, p, a);
    }
    public static Object accessL(Object vh, String mode, Class<?> r, Class<?>[] p, Object[] a) {
        return access(vh, mode, r, p, a);
    }

    // ---------------------------------------------------------------------------------------
    // the interpreter's makers, fences and other methods (the analyzer's rewrite, JT2-6 (a))

    /** Lookup.findVarHandle(recv, name, type). */
    public static VarHandle findVarHandle(MethodHandles.Lookup lookup, Class<?> recv, String name, Class<?> type)
            throws NoSuchFieldException, IllegalAccessException {
        return lookup.findVarHandle(recv, name, type);
    }

    /** Lookup.findStaticVarHandle(decl, name, type). */
    public static VarHandle findStaticVarHandle(MethodHandles.Lookup lookup, Class<?> decl, String name, Class<?> type)
            throws NoSuchFieldException, IllegalAccessException {
        return lookup.findStaticVarHandle(decl, name, type);
    }

    /** Lookup.unreflectVarHandle(f). */
    public static VarHandle unreflectVarHandle(MethodHandles.Lookup lookup, Field f) throws IllegalAccessException {
        return lookup.unreflectVarHandle(f);
    }

    /** MethodHandles.arrayElementVarHandle(arrayClass). */
    public static VarHandle arrayElementVarHandle(Class<?> arrayClass) {
        return MethodHandles.arrayElementVarHandle(arrayClass);
    }

    public static void fullFence() { VarHandle.fullFence(); }
    public static void acquireFence() { VarHandle.acquireFence(); }
    public static void releaseFence() { VarHandle.releaseFence(); }
    public static void loadLoadFence() { VarHandle.loadLoadFence(); }
    public static void storeStoreFence() { VarHandle.storeStoreFence(); }

    /** vh.name(args) for VarHandle's methods that are not signature polymorphic. */
    public static Object call(Object vh, String name, Object[] args) {
        VarHandle h = (VarHandle) Objects.requireNonNull(vh);
        switch (name) {
            case "varType": return h.varType();
            case "coordinateTypes": return h.coordinateTypes();
            case "accessModeType": return h.accessModeType((VarHandle.AccessMode) args[0]);
            case "isAccessModeSupported": return h.isAccessModeSupported((VarHandle.AccessMode) args[0]);
            case "toMethodHandle": return h.toMethodHandle((VarHandle.AccessMode) args[0]);
            case "hasInvokeExactBehavior": return h.hasInvokeExactBehavior();
            case "withInvokeExactBehavior": return h.withInvokeExactBehavior();
            case "withInvokeBehavior": return h.withInvokeBehavior();
            case "describeConstable": return h.describeConstable();
            case "toString": return h.toString();
            case "hashCode": return h.hashCode();
            case "equals": return h.equals(args[0]);
            case "getClass": return h.getClass();
            default: throw new UnsupportedOperationException("jrt: VarHandle." + name + " on a run-time VarHandle");
        }
    }
}
