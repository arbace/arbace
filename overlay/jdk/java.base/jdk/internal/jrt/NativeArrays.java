/*
 * Arbace (overlay/jdk, doc/classes/JAVA-DEFERRED-TRIAGE.md, java-design-1122): native memory seen as a Java array.
 * jrt's native memory (jdk.internal.misc.Unsafe's allocateMemory, go/arbace/jrt/nativemem.ae) is a Go byte slice per
 * block, named by an address; a buffer over it (JavaNioAccess.newDirectByteBuffer: a native memory segment's
 * asByteBuffer, java.lang.foreign) is jrt's direct buffer, a heap buffer (F7), whose array here shares the block's
 * bytes: a write through either is seen by the other. Its native is jrt's Go (nativemem.ae). Since java-world-1129
 * (doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: java-world-1129") a direct buffer is native memory, its array
 * here (DirectByteBuffer's mem), and adopt makes an array a block (a mapped buffer's region, jrt's heap copy of it).
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

/** Native memory as a byte array sharing its bytes. */
public final class NativeArrays {

    private NativeArrays() {}

    /**
     * The length bytes of native memory at address (within one Unsafe.allocateMemory block; length 0 any address) as
     * a byte array sharing them.
     */
    public static byte[] bytes(long address, int length) {
        if (length < 0)
            throw new IllegalArgumentException("negative length: " + length);
        return bytes0(address, length);
    }

    private static native byte[] bytes0(long address, int length);

    /**
     * The address of a new native block whose bytes are array's (shared, not copied: a mapped buffer's region, jrt's heap
     * copy, made a direct buffer's memory), freed by Unsafe.freeMemory as any block; 0 for an empty array (no block).
     */
    public static long adopt(byte[] array) {
        return (array.length == 0) ? 0 : adopt0(array);
    }

    private static native long adopt0(byte[] array);
}
