/*
 * Arbace (overlay/jdk, J2G-SPEC section 8.5, "As built: JB4"): the memory of java.lang.invoke's run-time VarHandles
 * (java.lang.invoke.VarHandleImpl), jrt's Go atomics on it (go/arbace/jrt/varhandle.ae, the natives VarHandleMemory_*).
 * A primitive variable is the instance field of an object by its key (fieldKey0, size 0: the width the field's), size
 * bytes of a primitive array at offset off (Unsafe's: the array base 16 included), or of native memory at address off
 * (o null: a direct buffer's). A value crosses as its bits in a long (the low bytes of the variable's width; the
 * compare-and-set compares those bytes, so a float or double compares by its raw bits, as the JDK's handles compare it).
 * A reference variable is an element of a reference array at offset off or a reference field by its key. Every
 * operation is atomic with respect to every other access through a handle; aligned 4- and 8-byte variables, and 1- and
 * 2-byte ones through their word, with respect to every atomic access of the variable (sync/atomic).
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

/** The memory of the run-time VarHandles: jrt's atomics. */
public final class VarHandleMemory {
    private VarHandleMemory() { }

    /** The key of the instance field name of class c (Unsafe.objectFieldOffset's), or -1 when the handle must reflect. */
    public static native long fieldKey0(Class<?> c, String name);

    /** The bits of a primitive variable. */
    public static native long get0(Object o, long off, int size);

    /** Stores the bits x into a primitive variable. */
    public static native void put0(Object o, long off, int size, long x);

    /** compareAndSet on a primitive variable's bits. */
    public static native boolean cas0(Object o, long off, int size, long e, long x);

    /** compareAndExchange on a primitive variable's bits: the witness bits (zero-extended). */
    public static native long cmpXchg0(Object o, long off, int size, long e, long x);

    /** A reference variable's value. */
    public static native Object getRef0(Object o, long off);

    /** Stores x into a reference variable. */
    public static native void putRef0(Object o, long off, Object x);

    /** compareAndSet on a reference variable (identity). */
    public static native boolean casRef0(Object o, long off, Object e, Object x);

    /** compareAndExchange on a reference variable: the witness. */
    public static native Object cmpXchgRef0(Object o, long off, Object e, Object x);

    /** Whether o is an object of a class made at run time (its fields reflected). */
    public static native boolean isDynamic0(Object o);
}
