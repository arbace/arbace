/*
 * @test
 * @summary java.lang.invoke's view handles (JB4, doc/go/J2G-SPEC.md section 8.5, "As built: JB4"):
 *          MethodHandles.byteArrayViewVarHandle and byteBufferViewVarHandle for short, char, int, long, float and double
 *          in both byte orders, on byte arrays and on heap, direct, read-only and sliced buffers: plain and atomic
 *          reads and writes, the atomic updates each view type supports (UnsupportedOperationException for the rest),
 *          misaligned access (IllegalStateException but for plain get and set), the bounds, the views' types and
 *          the classes they refuse. Each line a check's value or the class of the exception it threw
 */
import java.lang.invoke.MethodHandles;
import java.lang.invoke.VarHandle;
import java.lang.invoke.VarHandle.AccessMode;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.Arrays;

public class VarHandleViews {
    interface Check { Object run() throws Throwable; }

    static void t(String name, Check c) {
        String v;
        try {
            v = String.valueOf(c.run());
        } catch (Throwable e) {
            v = e.getClass().getSimpleName();
        }
        System.out.println(name + ": " + v);
    }

    static String hex(byte[] a) {
        StringBuilder b = new StringBuilder();
        for (byte x : a) b.append(String.format("%02x", x & 0xff));
        return b.toString();
    }

    static String hex(ByteBuffer bb) {
        StringBuilder b = new StringBuilder();
        for (int i = 0; i < bb.capacity(); i++) b.append(String.format("%02x", bb.get(i) & 0xff));
        return b.toString();
    }

    static String modes(VarHandle v) {
        StringBuilder b = new StringBuilder();
        for (AccessMode m : AccessMode.values()) b.append(v.isAccessModeSupported(m) ? '1' : '0');
        return b.toString();
    }

    static final ByteOrder BE = ByteOrder.BIG_ENDIAN, LE = ByteOrder.LITTLE_ENDIAN;

    static void arrays() throws Throwable {
        byte[] a = new byte[24];
        VarHandle ib = MethodHandles.byteArrayViewVarHandle(int[].class, BE);
        VarHandle il = MethodHandles.byteArrayViewVarHandle(int[].class, LE);
        VarHandle jb = MethodHandles.byteArrayViewVarHandle(long[].class, BE);
        VarHandle jl = MethodHandles.byteArrayViewVarHandle(long[].class, LE);
        VarHandle sb = MethodHandles.byteArrayViewVarHandle(short[].class, BE);
        VarHandle cl = MethodHandles.byteArrayViewVarHandle(char[].class, LE);
        VarHandle fb = MethodHandles.byteArrayViewVarHandle(float[].class, BE);
        VarHandle dl = MethodHandles.byteArrayViewVarHandle(double[].class, LE);
        t("int BE modes", () -> modes(ib));
        t("long LE modes", () -> modes(jl));
        t("short modes", () -> modes(sb));
        t("char modes", () -> modes(cl));
        t("float modes", () -> modes(fb));
        t("double modes", () -> modes(dl));
        t("int BE set", () -> { ib.set(a, 0, 0x01020304); return hex(a); });
        t("int LE get", () -> Integer.toHexString((int) il.get(a, 0)));
        t("int LE set", () -> { il.set(a, 4, 0x0a0b0c0d); return hex(a); });
        t("int BE get", () -> Integer.toHexString((int) ib.get(a, 4)));
        t("int misaligned plain get", () -> Integer.toHexString((int) ib.get(a, 1)));
        t("int misaligned plain set", () -> { ib.set(a, 9, 0x11223344); return hex(a); });
        t("int misaligned getVolatile", () -> (int) ib.getVolatile(a, 1));
        t("int misaligned setRelease", () -> { ib.setRelease(a, 2, 1); return hex(a); });
        t("int misaligned compareAndSet", () -> ib.compareAndSet(a, 3, 0, 1));
        t("int getVolatile", () -> Integer.toHexString((int) ib.getVolatile(a, 4)));
        t("int setVolatile", () -> { ib.setVolatile(a, 8, -1); return hex(a); });
        t("int getOpaque", () -> (int) il.getOpaque(a, 8));
        t("int compareAndSet", () -> il.compareAndSet(a, 8, -1, 0x7f) + " " + hex(a));
        t("int compareAndSet fails", () -> il.compareAndSet(a, 8, -1, 0x7e) + " " + hex(a));
        t("int compareAndExchange", () -> (int) ib.compareAndExchange(a, 8, 0x7f000000, 5) + " " + hex(a));
        t("int getAndSet", () -> (int) ib.getAndSet(a, 8, 6) + " " + hex(a));
        t("int getAndAdd", () -> (int) il.getAndAdd(a, 8, 0x100) + " " + hex(a));
        t("int getAndAdd BE", () -> (int) ib.getAndAdd(a, 8, 0x100) + " " + hex(a));
        t("int getAndBitwiseOr", () -> (int) ib.getAndBitwiseOr(a, 8, 0x80000000) + " " + hex(a));
        t("int getAndBitwiseAnd", () -> (int) il.getAndBitwiseAnd(a, 8, 0xff) + " " + hex(a));
        t("int getAndBitwiseXor", () -> (int) ib.getAndBitwiseXorAcquire(a, 8, -1) + " " + hex(a));
        t("int index -1", () -> (int) ib.get(a, -1));
        t("int index 21", () -> (int) ib.get(a, 21));
        t("int index 20", () -> (int) ib.get(a, 20));
        t("int null array", () -> (int) ib.get((byte[]) null, 0));
        t("long BE set", () -> { jb.set(a, 0, 0x0102030405060708L); return hex(a); });
        t("long LE get", () -> Long.toHexString((long) jl.get(a, 0)));
        t("long misaligned get", () -> Long.toHexString((long) jb.get(a, 3)));
        t("long misaligned getAcquire", () -> (long) jb.getAcquire(a, 4));
        t("long getAndAdd", () -> (long) jl.getAndAdd(a, 8, 1L << 40) + " " + hex(a));
        t("long compareAndExchangeRelease", () -> (long) jb.compareAndExchangeRelease(a, 8, 0L, 9L) + " " + hex(a));
        t("long getAndBitwiseXor", () -> (long) jb.getAndBitwiseXor(a, 16, 0xffL) + " " + hex(a));
        t("long index 17", () -> (long) jb.get(a, 17));
        t("short set", () -> { Arrays.fill(a, (byte) 0); sb.set(a, 1, (short) -2); return hex(a); });
        t("short get", () -> (short) sb.get(a, 1));
        t("short getVolatile aligned", () -> (short) sb.getVolatile(a, 2));
        t("short getVolatile misaligned", () -> (short) sb.getVolatile(a, 1));
        t("short compareAndSet", () -> sb.compareAndSet(a, 2, (short) 0, (short) 1));
        t("short getAndAdd", () -> (short) sb.getAndAdd(a, 2, (short) 1));
        t("char set", () -> { cl.set(a, 4, 'A'); return hex(a); });
        t("char get", () -> (int) (char) cl.get(a, 4));
        t("char setOpaque", () -> { cl.setOpaque(a, 6, (char) 0xfeff); return hex(a); });
        t("float set", () -> { fb.set(a, 8, 1.5f); return hex(a); });
        t("float get", () -> (float) fb.get(a, 8));
        t("float compareAndSet", () -> fb.compareAndSet(a, 8, 1.5f, -0.0f) + " " + hex(a));
        t("float compareAndSet 0.0 on -0.0", () -> fb.compareAndSet(a, 8, 0.0f, 2f) + " " + hex(a));
        t("float getAndSet", () -> (float) fb.getAndSet(a, 8, Float.NaN) + " " + hex(a));
        t("float getAndAdd", () -> (float) fb.getAndAdd(a, 8, 1f));
        t("float getAndBitwiseOr", () -> (float) fb.getAndBitwiseOr(a, 8, 1f));
        t("double set", () -> { dl.set(a, 16, -2.25); return hex(a); });
        t("double get", () -> (double) dl.get(a, 16));
        t("double compareAndExchange", () -> (double) dl.compareAndExchange(a, 16, -2.25, 1e300) + " " + hex(a));
        t("double getAndAdd", () -> (double) dl.getAndAdd(a, 16, 1.0));
        t("double misaligned get", () -> (double) dl.get(a, 15));
        t("double misaligned getAndSet", () -> (double) dl.getAndSet(a, 15, 1.0));
        t("view varType", () -> ib.varType() + " " + jl.varType() + " " + sb.varType() + " " + cl.varType() + " " + fb.varType() + " " + dl.varType());
        t("view coordinateTypes", () -> ib.coordinateTypes());
        t("view accessModeType", () -> jb.accessModeType(AccessMode.GET_AND_ADD));
        t("view describeConstable", () -> ib.describeConstable().isPresent());
        t("view exact", () -> { VarHandle e = ib.withInvokeExactBehavior(); return (long) e.get(a, 0); });
        t("view exact ok", () -> { VarHandle e = ib.withInvokeExactBehavior(); return (int) e.get(a, 0); });
        t("view long index site", () -> (int) ib.get(a, 0L));
        t("view toMethodHandle", () -> ib.toMethodHandle(AccessMode.GET_AND_ADD).type());
        t("view of byte[]", () -> MethodHandles.byteArrayViewVarHandle(byte[].class, BE));
        t("view of Object[]", () -> MethodHandles.byteArrayViewVarHandle(Object[].class, BE));
        t("view of boolean[]", () -> MethodHandles.byteArrayViewVarHandle(boolean[].class, BE));
        t("view of a non-array", () -> MethodHandles.byteArrayViewVarHandle(int.class, BE));
        t("view null order", () -> MethodHandles.byteArrayViewVarHandle(int[].class, null));
    }

    static void buffers() throws Throwable {
        VarHandle ib = MethodHandles.byteBufferViewVarHandle(int[].class, BE);
        VarHandle il = MethodHandles.byteBufferViewVarHandle(int[].class, LE);
        VarHandle jb = MethodHandles.byteBufferViewVarHandle(long[].class, BE);
        VarHandle sl = MethodHandles.byteBufferViewVarHandle(short[].class, LE);
        VarHandle db = MethodHandles.byteBufferViewVarHandle(double[].class, BE);
        t("buffer int modes", () -> modes(ib));
        t("buffer short modes", () -> modes(sl));
        t("buffer double modes", () -> modes(db));
        t("buffer coordinateTypes", () -> ib.coordinateTypes());
        t("buffer accessModeType", () -> ib.accessModeType(AccessMode.COMPARE_AND_SET));
        for (String kind : new String[] {"heap", "direct"}) {
            ByteBuffer bb = kind.equals("heap") ? ByteBuffer.allocate(32) : ByteBuffer.allocateDirect(32);
            t(kind + " int set", () -> { ib.set(bb, 0, 0x01020304); return hex(bb); });
            t(kind + " int get LE", () -> Integer.toHexString((int) il.get(bb, 0)));
            t(kind + " int misaligned get", () -> Integer.toHexString((int) ib.get(bb, 1)));
            t(kind + " int getVolatile", () -> Integer.toHexString((int) ib.getVolatile(bb, 0)));
            t(kind + " int compareAndSet", () -> ib.compareAndSet(bb, 4, 0, 7) + " " + hex(bb));
            t(kind + " int getAndAdd", () -> (int) il.getAndAdd(bb, 4, 0x100) + " " + hex(bb));
            t(kind + " int getAndBitwiseOr", () -> (int) ib.getAndBitwiseOr(bb, 4, 0x10000) + " " + hex(bb));
            t(kind + " long set", () -> { jb.set(bb, 8, -2L); return hex(bb); });
            t(kind + " long getAndAdd", () -> (long) jb.getAndAdd(bb, 8, 3L) + " " + hex(bb));
            t(kind + " long compareAndExchange", () -> (long) jb.compareAndExchange(bb, 8, 1L, 5L) + " " + hex(bb));
            t(kind + " short set", () -> { sl.set(bb, 16, (short) 0x1234); return hex(bb); });
            t(kind + " short get", () -> (short) sl.get(bb, 16));
            t(kind + " short getAndAdd", () -> (short) sl.getAndAdd(bb, 16, (short) 1));
            t(kind + " double set", () -> { db.set(bb, 24, 0.5); return hex(bb); });
            t(kind + " double getAndSet", () -> (double) db.getAndSet(bb, 24, 4.0) + " " + (double) db.get(bb, 24));
            t(kind + " index 29", () -> (int) ib.get(bb, 29));
            t(kind + " index 28", () -> (int) ib.get(bb, 28));
            t(kind + " index -1", () -> (int) ib.get(bb, -1));
            // position and limit: the index is absolute, bounded by the limit
            bb.position(8).limit(12);
            t(kind + " after position", () -> Integer.toHexString((int) ib.get(bb, 0)));
            t(kind + " index past limit", () -> (int) ib.get(bb, 9));
            t(kind + " index at limit - 4", () -> Integer.toHexString((int) ib.get(bb, 8)));
            bb.clear();
            ByteBuffer slice = bb.slice(4, 8);
            t(kind + " slice get", () -> Integer.toHexString((int) ib.get(slice, 0)));
            t(kind + " slice set", () -> { ib.set(slice, 4, 0x55555555); return hex(bb); });
            t(kind + " slice index 5", () -> (int) ib.get(slice, 5));
            ByteBuffer ro = bb.asReadOnlyBuffer();
            t(kind + " read-only get", () -> Integer.toHexString((int) ib.get(ro, 0)));
            t(kind + " read-only getVolatile", () -> Integer.toHexString((int) ib.getVolatile(ro, 0)));
            t(kind + " read-only set", () -> { ib.set(ro, 0, 1); return null; });
            t(kind + " read-only set bad index", () -> { ib.set(ro, 99, 1); return null; });
            t(kind + " read-only compareAndSet", () -> ib.compareAndSet(ro, 0, 0, 1));
            t(kind + " read-only getAndAdd", () -> (int) ib.getAndAdd(ro, 0, 1));
        }
        t("buffer null", () -> (int) ib.get((ByteBuffer) null, 0));
        t("buffer of long[] null order", () -> MethodHandles.byteBufferViewVarHandle(long[].class, null));
        t("buffer of Object[]", () -> MethodHandles.byteBufferViewVarHandle(Object[].class, BE));
        t("buffer of a non-array", () -> MethodHandles.byteBufferViewVarHandle(String.class, BE));
    }

    public static void main(String[] args) throws Throwable {
        arrays();
        buffers();
    }
}
