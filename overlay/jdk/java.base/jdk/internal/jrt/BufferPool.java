/*
 * Arbace (overlay/jdk, doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: java-world-1129"): a pool of buffers whose
 * memory is outside the Java heap, as the management beans report it (java.lang.management.BufferPoolMXBean): jdk26u's
 * jdk.internal.misc.VM.BufferPool (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/jdk/internal/misc/VM.java), a nested interface of a class jrt hand-writes in Go (its VM has
 * no nested classes), here a class of its own with jdk26u's members. java.nio.Bits' direct pool (JavaNioAccess's
 * getDirectBufferPool) and FileChannelImpl's mapped pools are its instances. jdk26u's members Copyright (c) Oracle and/or
 * its affiliates, GPL 2 with the Classpath Exception (LICENSE.md); the rest Copyright (c) the Arbace authors; Eclipse
 * Public License 1.0.
 */
package jdk.internal.jrt;

/** A pool of buffers (jdk.internal.misc.VM.BufferPool's members). */
public interface BufferPool {
    String getName();
    long getCount();
    long getTotalCapacity();
    long getMemoryUsed();
}
