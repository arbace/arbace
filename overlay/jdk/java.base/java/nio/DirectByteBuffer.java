/*
 * Arbace (overlay/jdk, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F7 (write-ahead)"; doc/classes/JAVA-CONFORMANCE-SURVEY.md,
 * "As built: java-world-1129"): jrt's java.nio.DirectByteBuffer, in place of the JDK build's (generated from
 * Direct-X-Buffer.java.template). Since java-world-1129 (the user's decision of 2026-11-29, "Build direct buffers", in
 * place of JCS152 (a)) a direct buffer is native memory, jrt's (Unsafe.allocateMemory's blocks, go/arbace/jrt/nativemem.ae),
 * as jdk26u's: isDirect() true, no backing array (ByteBuffer's hb null: hasArray false, base() null), its address the
 * memory's (ByteBuffer's code and the views read and write it through ScopedMemoryAccess, the null base's native
 * accesses), ByteBuffer.allocateDirect's memory reserved and counted by java.nio.Bits (the direct pool) and freed by
 * the cleaner (java.nio.BufferCleaner) when the buffer is unreachable, slices and views attached to the buffer they are
 * made from (jdk26u's constructors); FileChannel.map's buffers (jrt's heap copy of the region,
 * jdk.internal.jrt.HostFileChannels.Mapping) are the copy made a native block (NativeArrays.adopt), counted in the
 * mapped pool. This class reads and writes the memory through mem, an array sharing its bytes
 * (jdk.internal.jrt.NativeArrays), as the heap buffer it is derived from reads its array. Derived mechanically from the
 * JDK build's HeapByteBuffer.java (jdk26u at baf63fb, make/modules/java.base/gensrc/GensrcBuffer.gmk from
 * src/java.base/share/classes/java/nio/Heap-X-Buffer.java.template; Copyright (c) Oracle and/or its affiliates, GPL 2
 * with the Classpath Exception: LICENSE.md) by test/jrt/derive.ae: the class renamed, its superclass MappedByteBuffer,
 * the constructors jdk26u's Direct-X-Buffer.java.template's (the primary one, over an address, for duplicates and
 * slices; its attachment, Deallocator and cleaner) over jrt's memory and the mapped buffers' factory, slice, duplicate
 * and compact returning a MappedByteBuffer, the heap buffer's array accesses mem's, isDirect true, heapSegment refused
 * as jdk26u's.
 */
package java.nio;

import java.lang.foreign.MemorySegment;
import jdk.internal.foreign.AbstractMemorySegmentImpl;
import jdk.internal.foreign.MemorySessionImpl;
import jdk.internal.foreign.SegmentFactories;
import jdk.internal.vm.annotation.ForceInline;
import java.util.Objects;
import jdk.internal.jrt.HostFileChannels;
import jdk.internal.jrt.NativeArrays;
import sun.nio.Cleaner;

/**

 * A read/write DirectByteBuffer.






 */

sealed



class DirectByteBuffer
    extends MappedByteBuffer

    permits DirectByteBufferR

{

    // Cached array base offset
    private static final long ARRAY_BASE_OFFSET = UNSAFE.arrayBaseOffset(byte[].class);

    // Cached array index scale
    private static final long ARRAY_INDEX_SCALE = UNSAFE.arrayIndexScale(byte[].class);

    // The memory (java-world-1129): MappedByteBuffer's mem, the native memory's bytes as an array, and ByteBuffer's
    // offset, the buffer's start in it; ByteBuffer's array field is null and its address the native memory's


    // java-world-1129: a direct buffer's memory is native, jrt's (jdk.internal.misc.Unsafe's allocateMemory,
    // go/arbace/jrt/nativemem.ae), as jdk26u's; MappedByteBuffer's mem shares its bytes as an array, which this
    // class reads and writes (ix: offset is the buffer's start in it), ByteBuffer's own code and the views through
    // the address (ByteBuffer's array field is null: no backing array)

    // An object attached to this buffer. If this buffer is a view of another
    // buffer then we use this field to keep a reference to that buffer to
    // ensure that its memory isn't freed before we are done with it.
    private final Object att;

    public Object attachment() {
        return att;
    }

    private static final class Deallocator implements Runnable {
        private final long address;
        private final long size;
        private final int capacity;

        private Deallocator(long address, long size, int capacity) {
            assert address != 0;
            this.address = address;
            this.size = size;
            this.capacity = capacity;
        }

        public void run() {
            UNSAFE.freeMemory(address);
            Bits.unreserveMemory(size, capacity);
        }
    }

    // A mapped buffer's (jrt's FileChannel.map: the region's copy, a native block of its own): its memory freed when
    // the buffer is unreachable, as jdk26u's FileChannelImpl unmaps, and uncounted from the mapped pool
    private static final class Unmapper implements Runnable {
        private final long address;
        private final int capacity;

        private Unmapper(long address, int capacity) {
            this.address = address;
            this.capacity = capacity;
        }

        public void run() {
            UNSAFE.freeMemory(address);
            HostFileChannels.unmapped(capacity);
        }
    }

    private final Cleaner cleaner;

    public Cleaner cleaner() { return cleaner; }

    // Primary constructor (ByteBuffer.allocateDirect's)
    //
    DirectByteBuffer(int cap) {                   // package-private
        this(cap, reserve(cap));
    }

    // jdk26u's primary constructor's reservation and allocation (VM.isDirectMemoryPageAligned is false in jrt)
    private static long reserve(int cap) {
        long size = Math.max(1L, (long)cap);
        Bits.reserveMemory(size, cap);

        long base = 0;
        try {
            base = UNSAFE.allocateMemory(size);
        } catch (OutOfMemoryError x) {
            Bits.unreserveMemory(size, cap);
            throw x;
        }
        Bits.setMemory(base, size, (byte) 0);
        return base;
    }

    private DirectByteBuffer(int cap, long base) {
        super(-1, 0, cap, cap, NativeArrays.bytes(base, cap), base, 0, null, null);
        long size = Math.max(1L, (long)cap);
        Cleaner c;
        try {
            c = BufferCleaner.register(this, new Deallocator(base, size, cap));
        } catch (Throwable t) {
            // Prevent leak if the Deallocator or Cleaner fail for any reason
            UNSAFE.freeMemory(base);
            Bits.unreserveMemory(size, cap);
            throw t;
        }
        cleaner = c;
        att = null;
    }

    // Invoked to construct a direct ByteBuffer referring to the block of
    // memory. A given arbitrary object may also be attached to the buffer.
    // (Buffer's JavaNioAccess: a native memory segment's buffer; jrt's memory at addr, within one block)
    DirectByteBuffer(long addr, int cap, Object ob, MemorySegment segment) {
        super(-1, 0, cap, cap, NativeArrays.bytes(addr, cap), addr, 0, segment, null);
        cleaner = null;
        att = ob;
    }

    // A mapped memory segment's (none is made in the Go build): as the above
    DirectByteBuffer(long addr, int cap, Object ob, java.io.FileDescriptor fd, boolean isSync,
                     MemorySegment segment) {
        this(addr, cap, ob, segment);
    }

    // Invoked only by JNI: NewDirectByteBuffer(void*, long)
    // and JavaNioAccess.newDirectByteBuffer(int).
    DirectByteBuffer(long addr, int cap) {
        this(addr, cap, null, null);
    }

    // A mapped buffer (jrt's FileChannel.map, HostFileChannels): the region's copy made a native block at addr
    private DirectByteBuffer(byte[] contents, long addr, HostFileChannels.Mapping mapping) {
        super(-1, 0, contents.length, contents.length, contents, addr, 0, null, mapping);
        cleaner = (addr == 0) ? null : BufferCleaner.register(this, new Unmapper(addr, contents.length));
        att = null;
    }

    static {
        HostFileChannels.setMappedBuffers(new HostFileChannels.MappedBuffers() {
            public MappedByteBuffer map(byte[] contents, HostFileChannels.Mapping m, boolean readOnly) {
                long addr = NativeArrays.adopt(contents);
                if (addr != 0)
                    HostFileChannels.mapped(contents.length);
                DirectByteBuffer b = new DirectByteBuffer(contents, addr, m);
                return readOnly ? (MappedByteBuffer) b.asReadOnlyBuffer() : b;
            }
        });
    }

    // For duplicates and slices
    //
    protected DirectByteBuffer(DirectByteBuffer db,         // package-private
                               int mark, int pos, int lim, int cap,
                               int off, MemorySegment segment)
    {
        super(mark, pos, lim, cap, db.mem, db.memAddress, off, segment, db.mapping);
        cleaner = null;
        Object attachment = db.att;
        att = (attachment == null ? db : attachment);
    }

    public MappedByteBuffer slice() {
        int pos = this.position();
        int lim = this.limit();
        int rem = (pos <= lim ? lim - pos : 0);
        return new DirectByteBuffer(this,
                                        -1,
                                        0,
                                        rem,
                                        rem,
                                        pos + offset, segment);
    }

    @Override
    public MappedByteBuffer slice(int index, int length) {
        Objects.checkFromIndexSize(index, length, limit());
        return new DirectByteBuffer(this,
                                        -1,
                                        0,
                                        length,
                                        length,
                                        index + offset, segment);
    }

    public MappedByteBuffer duplicate() {
        return new DirectByteBuffer(this,
                                        this.markValue(),
                                        this.position(),
                                        this.limit(),
                                        this.capacity(),
                                        offset, segment);
    }

    public ByteBuffer asReadOnlyBuffer() {

        return new DirectByteBufferR(this,
                                     this.markValue(),
                                     this.position(),
                                     this.limit(),
                                     this.capacity(),
                                     offset, segment);



    }



    protected int ix(int i) {
        return i + offset;
    }


    private long byteOffset(long i) {
        return ARRAY_BASE_OFFSET + offset + i; // Arbace: into mem (address is the native memory's)
    }


    public byte get() {
        return mem[ix(nextGetIndex())];
    }

    public byte get(int i) {
        return mem[ix(checkIndex(i))];
    }







    public ByteBuffer get(byte[] dst, int offset, int length) {
        checkSession();
        Objects.checkFromIndexSize(offset, length, dst.length);
        int pos = position();
        if (length > limit() - pos)
            throw new BufferUnderflowException();
        System.arraycopy(mem, ix(pos), dst, offset, length);
        position(pos + length);
        return this;
    }

    public ByteBuffer get(int index, byte[] dst, int offset, int length) {
        checkSession();
        Objects.checkFromIndexSize(index, length, limit());
        Objects.checkFromIndexSize(offset, length, dst.length);
        System.arraycopy(mem, ix(index), dst, offset, length);
        return this;
    }

    public boolean isDirect() {
        return true;
    }



    public boolean isReadOnly() {
        return false;
    }

    public ByteBuffer put(byte x) {

        mem[ix(nextPutIndex())] = x;
        return this;



    }

    public ByteBuffer put(int i, byte x) {

        mem[ix(checkIndex(i))] = x;
        return this;



    }

    public ByteBuffer put(byte[] src, int offset, int length) {

        checkSession();
        Objects.checkFromIndexSize(offset, length, src.length);
        int pos = position();
        if (length > limit() - pos)
            throw new BufferOverflowException();
        System.arraycopy(src, offset, mem, ix(pos), length);
        position(pos + length);
        return this;



    }

    public ByteBuffer put(ByteBuffer src) {

        checkSession();
        super.put(src);
        return this;



    }

    public ByteBuffer put(int index, ByteBuffer src, int offset, int length) {

        checkSession();
        super.put(index, src, offset, length);
        return this;



    }

    public ByteBuffer put(int index, byte[] src, int offset, int length) {

        checkSession();
        Objects.checkFromIndexSize(index, length, limit());
        Objects.checkFromIndexSize(offset, length, src.length);
        System.arraycopy(src, offset, mem, ix(index), length);
        return this;



    }





































































    public MappedByteBuffer compact() {

        int pos = position();
        int lim = limit();
        assert (pos <= lim);
        int rem = (pos <= lim ? lim - pos : 0);
        System.arraycopy(mem, ix(pos), mem, ix(0), rem);
        position(rem);
        limit(capacity());
        discardMark();
        return this;



    }





    byte _get(int i) {                          // package-private
        return mem[i];
    }

    void _put(int i, byte b) {                  // package-private

        mem[i] = b;



    }

    // char



    public char getChar() {
        return SCOPED_MEMORY_ACCESS.getCharUnaligned(session(), mem, byteOffset(nextGetIndex(2)), bigEndian);
    }

    public char getChar(int i) {
        return SCOPED_MEMORY_ACCESS.getCharUnaligned(session(), mem, byteOffset(checkIndex(i, 2)), bigEndian);
    }



    public ByteBuffer putChar(char x) {

        SCOPED_MEMORY_ACCESS.putCharUnaligned(session(), mem, byteOffset(nextPutIndex(2)), x, bigEndian);
        return this;



    }

    public ByteBuffer putChar(int i, char x) {

        SCOPED_MEMORY_ACCESS.putCharUnaligned(session(), mem, byteOffset(checkIndex(i, 2)), x, bigEndian);
        return this;



    }

    public CharBuffer asCharBuffer() {
        int pos = position();
        int size = (limit() - pos) >> 1;
        long addr = address + pos;
        return (bigEndian
                ? (CharBuffer)(new ByteBufferAsCharBufferB(this,
                                                               -1,
                                                               0,
                                                               size,
                                                               size,
                                                               addr, segment))
                : (CharBuffer)(new ByteBufferAsCharBufferL(this,
                                                               -1,
                                                               0,
                                                               size,
                                                               size,
                                                               addr, segment)));
    }


    // short



    public short getShort() {
        return SCOPED_MEMORY_ACCESS.getShortUnaligned(session(), mem, byteOffset(nextGetIndex(2)), bigEndian);
    }

    public short getShort(int i) {
        return SCOPED_MEMORY_ACCESS.getShortUnaligned(session(), mem, byteOffset(checkIndex(i, 2)), bigEndian);
    }



    public ByteBuffer putShort(short x) {

        SCOPED_MEMORY_ACCESS.putShortUnaligned(session(), mem, byteOffset(nextPutIndex(2)), x, bigEndian);
        return this;



    }

    public ByteBuffer putShort(int i, short x) {

        SCOPED_MEMORY_ACCESS.putShortUnaligned(session(), mem, byteOffset(checkIndex(i, 2)), x, bigEndian);
        return this;



    }

    public ShortBuffer asShortBuffer() {
        int pos = position();
        int size = (limit() - pos) >> 1;
        long addr = address + pos;
        return (bigEndian
                ? (ShortBuffer)(new ByteBufferAsShortBufferB(this,
                                                                 -1,
                                                                 0,
                                                                 size,
                                                                 size,
                                                                 addr, segment))
                : (ShortBuffer)(new ByteBufferAsShortBufferL(this,
                                                                 -1,
                                                                 0,
                                                                 size,
                                                                 size,
                                                                 addr, segment)));
    }


    // int



    public int getInt() {
        return SCOPED_MEMORY_ACCESS.getIntUnaligned(session(), mem, byteOffset(nextGetIndex(4)), bigEndian);
    }

    public int getInt(int i) {
        return SCOPED_MEMORY_ACCESS.getIntUnaligned(session(), mem, byteOffset(checkIndex(i, 4)), bigEndian);
    }



    public ByteBuffer putInt(int x) {

        SCOPED_MEMORY_ACCESS.putIntUnaligned(session(), mem, byteOffset(nextPutIndex(4)), x, bigEndian);
        return this;



    }

    public ByteBuffer putInt(int i, int x) {

        SCOPED_MEMORY_ACCESS.putIntUnaligned(session(), mem, byteOffset(checkIndex(i, 4)), x, bigEndian);
        return this;



    }

    public IntBuffer asIntBuffer() {
        int pos = position();
        int size = (limit() - pos) >> 2;
        long addr = address + pos;
        return (bigEndian
                ? (IntBuffer)(new ByteBufferAsIntBufferB(this,
                                                             -1,
                                                             0,
                                                             size,
                                                             size,
                                                             addr, segment))
                : (IntBuffer)(new ByteBufferAsIntBufferL(this,
                                                             -1,
                                                             0,
                                                             size,
                                                             size,
                                                             addr, segment)));
    }


    // long



    public long getLong() {
        return SCOPED_MEMORY_ACCESS.getLongUnaligned(session(), mem, byteOffset(nextGetIndex(8)), bigEndian);
    }

    public long getLong(int i) {
        return SCOPED_MEMORY_ACCESS.getLongUnaligned(session(), mem, byteOffset(checkIndex(i, 8)), bigEndian);
    }



    public ByteBuffer putLong(long x) {

        SCOPED_MEMORY_ACCESS.putLongUnaligned(session(), mem, byteOffset(nextPutIndex(8)), x, bigEndian);
        return this;



    }

    public ByteBuffer putLong(int i, long x) {

        SCOPED_MEMORY_ACCESS.putLongUnaligned(session(), mem, byteOffset(checkIndex(i, 8)), x, bigEndian);
        return this;



    }

    public LongBuffer asLongBuffer() {
        int pos = position();
        int size = (limit() - pos) >> 3;
        long addr = address + pos;
        return (bigEndian
                ? (LongBuffer)(new ByteBufferAsLongBufferB(this,
                                                               -1,
                                                               0,
                                                               size,
                                                               size,
                                                               addr, segment))
                : (LongBuffer)(new ByteBufferAsLongBufferL(this,
                                                               -1,
                                                               0,
                                                               size,
                                                               size,
                                                               addr, segment)));
    }


    // float



    public float getFloat() {
        int x = SCOPED_MEMORY_ACCESS.getIntUnaligned(session(), mem, byteOffset(nextGetIndex(4)), bigEndian);
        return Float.intBitsToFloat(x);
    }

    public float getFloat(int i) {
        int x = SCOPED_MEMORY_ACCESS.getIntUnaligned(session(), mem, byteOffset(checkIndex(i, 4)), bigEndian);
        return Float.intBitsToFloat(x);
    }



    public ByteBuffer putFloat(float x) {

        int y = Float.floatToRawIntBits(x);
        SCOPED_MEMORY_ACCESS.putIntUnaligned(session(), mem, byteOffset(nextPutIndex(4)), y, bigEndian);
        return this;



    }

    public ByteBuffer putFloat(int i, float x) {

        int y = Float.floatToRawIntBits(x);
        SCOPED_MEMORY_ACCESS.putIntUnaligned(session(), mem, byteOffset(checkIndex(i, 4)), y, bigEndian);
        return this;



    }

    public FloatBuffer asFloatBuffer() {
        int pos = position();
        int size = (limit() - pos) >> 2;
        long addr = address + pos;
        return (bigEndian
                ? (FloatBuffer)(new ByteBufferAsFloatBufferB(this,
                                                                 -1,
                                                                 0,
                                                                 size,
                                                                 size,
                                                                 addr, segment))
                : (FloatBuffer)(new ByteBufferAsFloatBufferL(this,
                                                                 -1,
                                                                 0,
                                                                 size,
                                                                 size,
                                                                 addr, segment)));
    }


    // double



    public double getDouble() {
        long x = SCOPED_MEMORY_ACCESS.getLongUnaligned(session(), mem, byteOffset(nextGetIndex(8)), bigEndian);
        return Double.longBitsToDouble(x);
    }

    public double getDouble(int i) {
        long x = SCOPED_MEMORY_ACCESS.getLongUnaligned(session(), mem, byteOffset(checkIndex(i, 8)), bigEndian);
        return Double.longBitsToDouble(x);
    }



    public ByteBuffer putDouble(double x) {

        long y = Double.doubleToRawLongBits(x);
        SCOPED_MEMORY_ACCESS.putLongUnaligned(session(), mem, byteOffset(nextPutIndex(8)), y, bigEndian);
        return this;



    }

    public ByteBuffer putDouble(int i, double x) {

        long y = Double.doubleToRawLongBits(x);
        SCOPED_MEMORY_ACCESS.putLongUnaligned(session(), mem, byteOffset(checkIndex(i, 8)), y, bigEndian);
        return this;



    }

    public DoubleBuffer asDoubleBuffer() {
        int pos = position();
        int size = (limit() - pos) >> 3;
        long addr = address + pos;
        return (bigEndian
                ? (DoubleBuffer)(new ByteBufferAsDoubleBufferB(this,
                                                                   -1,
                                                                   0,
                                                                   size,
                                                                   size,
                                                                   addr, segment))
                : (DoubleBuffer)(new ByteBufferAsDoubleBufferL(this,
                                                                   -1,
                                                                   0,
                                                                   size,
                                                                   size,
                                                                   addr, segment)));
    }
































    @ForceInline
    @Override
    int scaleShifts() {
        return 0;
    }

    @ForceInline
    @Override
    AbstractMemorySegmentImpl heapSegment(Object base,
                                          long offset,
                                          long length,
                                          boolean readOnly,
                                          MemorySessionImpl bufferScope) {
        // Direct buffers are not backed by an array.
        throw new UnsupportedOperationException();
    }














}
