/*
 * Arbace (overlay/jdk, J2G-SPEC section 8.5, "As built: JB4"; the user's JBS3 (a) of 2026-12-07): jrt's VarHandles, the
 * handles MethodHandles' factories make (VarHandle's header). In place of jdk26u's generated VarHandle classes
 * (VarHandleInts, VarHandleByteArrayAsInts and their kin, over Unsafe and ScopedMemoryAccess), one class per kind of
 * variable:
 *
 *   Field          an instance field (Lookup.findVarHandle, unreflectVarHandle): coordinates (R)
 *   StaticField    a static field (findStaticVarHandle, unreflectVarHandle): coordinates ()
 *   Array          the elements of an array class (arrayElementVarHandle): coordinates (T[], int)
 *   ByteArrayView  a byte[] viewed as wider elements (byteArrayViewVarHandle): coordinates (byte[], int)
 *   ByteBufferView a ByteBuffer viewed so (byteBufferViewVarHandle): coordinates (ByteBuffer, int)
 *
 * The variable's memory is jrt's: an instance field of a class of the closed world, an array's elements and a buffer's
 * bytes through jdk.internal.jrt.VarHandleMemory (Go's sync/atomic on the variable itself, so that its access is atomic
 * with respect to compiled code's constant handles on the same field, J2G-SPEC section 8.5's volatile representation
 * included); a static field, and an instance field of a class the Java forms' interpreter made (no Go struct), through
 * java.lang.reflect under a striped lock (atomic with respect to every handle's access; the class's plain accesses are
 * not ordered with them). The access modes the JDK's handles support (VarHandle.isAccessModeSupported): every mode on
 * a variable of a primitive type but boolean's numeric ones and float's and double's bitwise ones, the read and write
 * and atomic update modes on a reference, the read modes alone on a final field, the read and write modes alone on a
 * view of short or char, no numeric or bitwise mode on a view of float or double; a byte[] view's plain get and set
 * alone, and a heap buffer view's access other than plain get and set an IllegalStateException, as the JDK's since
 * JDK 23 (an array's element alignment is not promised); a direct buffer view's at an address not aligned to the
 * element's size too. jrt's targets are little-endian, a big-endian view's bytes reversed here. The combinators'
 * handles (MethodHandles.filterValue and its kin) are Indirect: the target's variable through its adapted method handles.
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.invoke;

import java.lang.reflect.Field;
import java.lang.reflect.Modifier;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.ReadOnlyBufferException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;
import java.util.Optional;
import java.util.function.BiFunction;

import jdk.internal.access.JavaNioAccess;
import jdk.internal.access.SharedSecrets;
import jdk.internal.jrt.VarHandleMemory;
import jdk.internal.misc.Unsafe;
import jdk.internal.util.Preconditions;

import static java.lang.invoke.MethodHandleStatics.newIllegalArgumentException;

/** jrt's VarHandles: the kinds of variables. */
abstract class VarHandleImpl extends VarHandle {

    // the variable type's code
    static final int T_BOOLEAN = 0;
    static final int T_BYTE = 1;
    static final int T_SHORT = 2;
    static final int T_CHAR = 3;
    static final int T_INT = 4;
    static final int T_LONG = 5;
    static final int T_FLOAT = 6;
    static final int T_DOUBLE = 7;
    static final int T_REF = 8;

    private static final Unsafe UNSAFE = Unsafe.getUnsafe();

    /** The striped locks of the reflected variables. */
    private static final Object[] LOCKS = new Object[64];
    static {
        for (int i = 0; i < LOCKS.length; i++) {
            LOCKS[i] = new Object();
        }
    }

    final int tc;
    final boolean readOnly;

    VarHandleImpl(Class<?> varType, Class<?>[] coordinates, boolean exact, boolean readOnly) {
        super(varType, coordinates, exact);
        this.tc = typeCode(varType);
        this.readOnly = readOnly;
    }

    static int typeCode(Class<?> t) {
        if (t == boolean.class) return T_BOOLEAN;
        if (t == byte.class) return T_BYTE;
        if (t == short.class) return T_SHORT;
        if (t == char.class) return T_CHAR;
        if (t == int.class) return T_INT;
        if (t == long.class) return T_LONG;
        if (t == float.class) return T_FLOAT;
        if (t == double.class) return T_DOUBLE;
        return T_REF;
    }

    /** The size in bytes of a value of type code tc in an array or a view. */
    static int size(int tc) {
        switch (tc) {
            case T_BOOLEAN: case T_BYTE: return 1;
            case T_SHORT: case T_CHAR: return 2;
            case T_INT: case T_FLOAT: return 4;
            default: return 8;
        }
    }

    @Override
    boolean supports(int op) {
        if (op == OP_GET) {
            return true;
        }
        if (readOnly) {
            return false;
        }
        switch (op) {
            case OP_SET: case OP_CAS: case OP_CMPXCHG: case OP_SWAP:
                return true;
            case OP_ADD:
                return tc >= T_BYTE && tc <= T_DOUBLE;
            default:
                return tc <= T_LONG;
        }
    }

    // ---------------------------------------------------------------------------------------
    // values as bits

    /** The bits of v, a boxed value of type code tc (a float's and a double's raw bits). */
    static long bits(int tc, Object v) {
        switch (tc) {
            case T_BOOLEAN: return ((Boolean) v) ? 1L : 0L;
            case T_BYTE: return (Byte) v;
            case T_SHORT: return (Short) v;
            case T_CHAR: return (Character) v;
            case T_INT: return (Integer) v;
            case T_LONG: return (Long) v;
            case T_FLOAT: return Float.floatToRawIntBits((Float) v) & 0xffffffffL;
            default: return Double.doubleToRawLongBits((Double) v);
        }
    }

    /** The value of type code tc whose bits are b (the low bytes of its width), boxed. */
    static Object value(int tc, long b) {
        switch (tc) {
            case T_BOOLEAN: return (b & 0xff) != 0;
            case T_BYTE: return (byte) b;
            case T_SHORT: return (short) b;
            case T_CHAR: return (char) b;
            case T_INT: return (int) b;
            case T_LONG: return b;
            case T_FLOAT: return Float.intBitsToFloat((int) b);
            default: return Double.longBitsToDouble(b);
        }
    }

    /** getAndAdd's and the bitwise modes' new value from the old one and the operand v, boxed. */
    static Object update(int tc, int op, Object old, Object v) {
        switch (tc) {
            case T_BOOLEAN: {
                boolean x = (Boolean) old, y = (Boolean) v;
                return op == OP_OR ? (x | y) : op == OP_AND ? (x & y) : (x ^ y);
            }
            case T_FLOAT:
                return (Float) old + (Float) v;
            case T_DOUBLE:
                return (Double) old + (Double) v;
            case T_LONG: {
                long x = (Long) old, y = (Long) v;
                return op == OP_ADD ? x + y : op == OP_OR ? (x | y) : op == OP_AND ? (x & y) : (x ^ y);
            }
            default: {
                int x = (int) bits(tc, old), y = (int) bits(tc, v);
                int z = op == OP_ADD ? x + y : op == OP_OR ? (x | y) : op == OP_AND ? (x & y) : (x ^ y);
                return value(tc, z);
            }
        }
    }

    /** The bits b of size bytes in the byte order of the memory (be: big-endian), from or to little-endian. */
    static long order(boolean be, int size, long b) {
        if (!be) {
            return b;
        }
        switch (size) {
            case 2: return Short.reverseBytes((short) b) & 0xffffL;
            case 4: return Integer.reverseBytes((int) b) & 0xffffffffL;
            default: return Long.reverseBytes(b);
        }
    }

    // ---------------------------------------------------------------------------------------
    // the accesses: a[vi] and a[vi + 1] are the mode's values

    /** Mode m on the primitive variable of VarHandleMemory's o, off, size (0: a field), its bytes in order be. */
    final Object prim(AccessMode m, Object o, long off, int size, boolean be, Object[] a, int vi) {
        switch (m.op) {
            case OP_GET:
                return value(tc, order(be, size, VarHandleMemory.get0(o, off, size)));
            case OP_SET:
                VarHandleMemory.put0(o, off, size, order(be, size, bits(tc, a[vi])));
                return null;
            case OP_CAS:
                return VarHandleMemory.cas0(o, off, size, order(be, size, bits(tc, a[vi])),
                                            order(be, size, bits(tc, a[vi + 1])));
            case OP_CMPXCHG:
                return value(tc, order(be, size, VarHandleMemory.cmpXchg0(o, off, size, order(be, size, bits(tc, a[vi])),
                                                                         order(be, size, bits(tc, a[vi + 1])))));
            default: {
                long cur = VarHandleMemory.get0(o, off, size);
                while (true) {
                    Object old = value(tc, order(be, size, cur));
                    Object nv = (m.op == OP_SWAP) ? a[vi] : update(tc, m.op, old, a[vi]);
                    long w = VarHandleMemory.cmpXchg0(o, off, size, cur, order(be, size, bits(tc, nv)));
                    if (w == cur) {
                        return old;
                    }
                    cur = w;
                }
            }
        }
    }

    /** Mode m on the reference variable of VarHandleMemory's o, off; a stored value checked against store (an array's component type), when not null. */
    final Object ref(AccessMode m, Object o, long off, Object[] a, int vi, Class<?> store) {
        switch (m.op) {
            case OP_GET:
                return VarHandleMemory.getRef0(o, off);
            case OP_SET:
                VarHandleMemory.putRef0(o, off, storeCheck(store, a[vi]));
                return null;
            case OP_CAS:
                return VarHandleMemory.casRef0(o, off, a[vi], storeCheck(store, a[vi + 1]));
            case OP_CMPXCHG:
                return VarHandleMemory.cmpXchgRef0(o, off, a[vi], storeCheck(store, a[vi + 1]));
            default: {
                Object x = storeCheck(store, a[vi]);
                while (true) {
                    Object cur = VarHandleMemory.getRef0(o, off);
                    if (VarHandleMemory.casRef0(o, off, cur, x)) {
                        return cur;
                    }
                }
            }
        }
    }

    /** An array's store check (the JDK's runtimeTypeCheck): ArrayStoreException for x not of the array's component type. */
    static Object storeCheck(Class<?> store, Object x) {
        if (store != null && x != null && !store.isInstance(x)) {
            throw new ArrayStoreException();
        }
        return x;
    }

    /** Mode m on field f of o (null: a static field) by reflection, under the variable's lock. */
    final Object reflect(AccessMode m, Field f, Object o, Object[] a, int vi) {
        try {
            synchronized (LOCKS[(System.identityHashCode(o) * 31 + f.hashCode()) & (LOCKS.length - 1)]) {
                Object cur = f.get(o);
                switch (m.op) {
                    case OP_GET:
                        return cur;
                    case OP_SET:
                        f.set(o, a[vi]);
                        return null;
                    case OP_CAS:
                        if (same(cur, a[vi])) {
                            f.set(o, a[vi + 1]);
                            return true;
                        }
                        return false;
                    case OP_CMPXCHG:
                        if (same(cur, a[vi])) {
                            f.set(o, a[vi + 1]);
                        }
                        return cur;
                    case OP_SWAP:
                        f.set(o, a[vi]);
                        return cur;
                    default:
                        f.set(o, update(tc, m.op, cur, a[vi]));
                        return cur;
                }
            }
        } catch (IllegalAccessException e) {
            throw new InternalError(e);
        }
    }

    /** compareAndSet's test: references by identity, primitives by their bits (float and double raw). */
    final boolean same(Object x, Object y) {
        return (tc == T_REF) ? x == y : bits(tc, x) == bits(tc, y);
    }

    // ---------------------------------------------------------------------------------------
    // the factories (MethodHandles' and Lookup's, their arguments checked)

    static VarHandle field(Class<?> receiver, Field f, boolean readOnly) {
        f.setAccessible(true);
        return new FieldHandle(receiver, f, readOnly, false);
    }

    static VarHandle staticField(Field f, boolean readOnly) {
        f.setAccessible(true);
        return new StaticFieldHandle(f, readOnly, false);
    }

    static VarHandle array(Class<?> arrayClass) {
        if (!arrayClass.isArray()) {
            throw new IllegalArgumentException("not an array class: " + arrayClass.getName());
        }
        return new ArrayHandle(arrayClass, false);
    }

    /** The view's element type of viewArrayClass, or UnsupportedOperationException for one that has no view. */
    private static Class<?> viewType(Class<?> viewArrayClass) {
        if (!viewArrayClass.isArray()) {
            throw new IllegalArgumentException("not an array class: " + viewArrayClass.getName());
        }
        Class<?> c = viewArrayClass.getComponentType();
        if (c == long.class || c == int.class || c == short.class || c == char.class || c == double.class
                || c == float.class) {
            return c;
        }
        throw new UnsupportedOperationException();
    }

    static VarHandle byteArrayView(Class<?> viewArrayClass, ByteOrder order) {
        Class<?> t = viewType(viewArrayClass);
        return new ByteArrayView(t, order == ByteOrder.BIG_ENDIAN, false);
    }

    static VarHandle byteBufferView(Class<?> viewArrayClass, ByteOrder order) {
        Class<?> t = viewType(viewArrayClass);
        return new ByteBufferView(t, order == ByteOrder.BIG_ENDIAN, false);
    }

    // ---------------------------------------------------------------------------------------
    // the kinds

    /** An instance field: its Go field by its key for an object of the closed world, else reflected. */
    static final class FieldHandle extends VarHandleImpl {
        private final Field field;
        private final long key;

        FieldHandle(Class<?> receiver, Field field, boolean readOnly, boolean exact) {
            super(field.getType(), new Class<?>[] {receiver}, exact, readOnly);
            this.field = field;
            this.key = VarHandleMemory.fieldKey0(field.getDeclaringClass(), field.getName());
        }

        @Override
        Object access(AccessMode m, Object[] a) {
            Object o = a[0];
            if (o == null) {
                throw new NullPointerException();
            }
            if (key >= 0 && !VarHandleMemory.isDynamic0(o)) {
                return (tc == T_REF) ? ref(m, o, key, a, 1, null) : prim(m, o, key, 0, false, a, 1);
            }
            return reflect(m, field, o, a, 1);
        }

        @Override
        VarHandle withExact(boolean exact) {
            return new FieldHandle(coordinates[0], field, readOnly, exact);
        }

        @Override
        Optional<VarHandleDesc> describe() {
            Optional<java.lang.constant.ClassDesc> d = field.getDeclaringClass().describeConstable();
            Optional<java.lang.constant.ClassDesc> t = varType.describeConstable();
            if (d.isEmpty() || t.isEmpty()) {
                return Optional.empty();
            }
            return Optional.of(VarHandleDesc.ofField(d.get(), field.getName(), t.get()));
        }
    }

    /** A static field, reflected. */
    static final class StaticFieldHandle extends VarHandleImpl {
        private final Field field;

        StaticFieldHandle(Field field, boolean readOnly, boolean exact) {
            super(field.getType(), new Class<?>[0], exact, readOnly);
            this.field = field;
        }

        @Override
        Object access(AccessMode m, Object[] a) {
            return reflect(m, field, null, a, 0);
        }

        @Override
        VarHandle withExact(boolean exact) {
            return new StaticFieldHandle(field, readOnly, exact);
        }

        @Override
        Optional<VarHandleDesc> describe() {
            Optional<java.lang.constant.ClassDesc> d = field.getDeclaringClass().describeConstable();
            Optional<java.lang.constant.ClassDesc> t = varType.describeConstable();
            if (d.isEmpty() || t.isEmpty()) {
                return Optional.empty();
            }
            return Optional.of(VarHandleDesc.ofStaticField(d.get(), field.getName(), t.get()));
        }
    }

    /** The elements of an array class. */
    static final class ArrayHandle extends VarHandleImpl {
        private final long base;
        private final int scale;

        ArrayHandle(Class<?> arrayClass, boolean exact) {
            super(arrayClass.getComponentType(), new Class<?>[] {arrayClass, int.class}, exact, false);
            this.base = UNSAFE.arrayBaseOffset(arrayClass);
            this.scale = UNSAFE.arrayIndexScale(arrayClass);
        }

        @Override
        Object access(AccessMode m, Object[] a) {
            Object array = a[0];
            int index = (Integer) a[1];
            int n = java.lang.reflect.Array.getLength(array);
            // the index's check first, then the value's against the array's own component type (JDK 25's order)
            Preconditions.checkIndex(index, n, Preconditions.AIOOBE_FORMATTER);
            Class<?> store = (tc == T_REF) ? array.getClass().getComponentType() : null;
            long off = base + (long) index * scale;
            return (tc == T_REF) ? ref(m, array, off, a, 2, store) : prim(m, array, off, scale, false, a, 2);
        }

        @Override
        VarHandle withExact(boolean exact) {
            return new ArrayHandle(coordinates[0], exact);
        }

        @Override
        Optional<VarHandleDesc> describe() {
            return coordinates[0].describeConstable().map(VarHandleDesc::ofArray);
        }
    }

    /** A byte[] viewed as elements of a wider primitive type, in a byte order. */
    static final class ByteArrayView extends VarHandleImpl {
        private final boolean be;
        private final int size;

        ByteArrayView(Class<?> viewType, boolean be, boolean exact) {
            super(viewType, new Class<?>[] {byte[].class, int.class}, exact, false);
            this.be = be;
            this.size = size(tc);
        }

        @Override
        boolean supports(int op) {
            return op == OP_GET || op == OP_SET;
        }

        /** Plain get and set alone: a byte array's element alignment is not promised (the JDK's since JDK 23). */
        @Override
        boolean supports(AccessMode m) {
            return m == AccessMode.GET || m == AccessMode.SET;
        }

        @Override
        Object access(AccessMode m, Object[] a) {
            byte[] ba = (byte[]) a[0];
            int index = (Integer) a[1];
            Preconditions.checkIndex(index, ba.length - (size - 1), Preconditions.AIOOBE_FORMATTER);
            return prim(m, ba, UNSAFE.arrayBaseOffset(byte[].class) + index, size, be, a, 2);
        }

        @Override
        VarHandle withExact(boolean exact) {
            return new ByteArrayView(varType, be, exact);
        }
    }

    /** A ByteBuffer viewed as elements of a wider primitive type, in a byte order. */
    static final class ByteBufferView extends VarHandleImpl {
        private static final JavaNioAccess NIO = SharedSecrets.getJavaNioAccess();

        private final boolean be;
        private final int size;

        ByteBufferView(Class<?> viewType, boolean be, boolean exact) {
            super(viewType, new Class<?>[] {ByteBuffer.class, int.class}, exact, false);
            this.be = be;
            this.size = size(tc);
        }

        @Override
        boolean supports(int op) {
            return viewSupports(tc, op);
        }

        @Override
        Object access(AccessMode m, Object[] a) {
            ByteBuffer bb = (ByteBuffer) Objects.requireNonNull(a[0]);
            int index = (Integer) a[1];
            boolean plain = m == AccessMode.GET || m == AccessMode.SET;
            Object base = NIO.getBufferBase(bb);
            // the JDK's order: a heap buffer's atomic access refused first (its array's alignment is not promised), then
            // a read-only buffer's write, the index, the alignment of an atomic access's address
            if (!plain && base != null) {
                throw new IllegalStateException("Atomic access not supported for a heap buffer");
            }
            if (m.op != OP_GET && bb.isReadOnly()) {
                throw new ReadOnlyBufferException();
            }
            Preconditions.checkIndex(index, bb.limit() - (size - 1), Preconditions.IOOBE_FORMATTER);
            long address = NIO.getBufferAddress(bb) + index;
            if (!plain && (address & (size - 1)) != 0) {
                throw new IllegalStateException("Misaligned access at address: " + address);
            }
            return prim(m, base, address, size, be, a, 2);
        }

        @Override
        VarHandle withExact(boolean exact) {
            return new ByteBufferView(varType, be, exact);
        }
    }

    /** A view's modes: read and write on every type, atomic update on int, long, float and double, numeric and bitwise on int and long. */
    static boolean viewSupports(int tc, int op) {
        switch (op) {
            case OP_GET: case OP_SET:
                return true;
            case OP_CAS: case OP_CMPXCHG: case OP_SWAP:
                return tc == T_INT || tc == T_LONG || tc == T_FLOAT || tc == T_DOUBLE;
            default:
                return tc == T_INT || tc == T_LONG;
        }
    }

    // ---------------------------------------------------------------------------------------
    // the combinators (MethodHandles' filterValue, filterCoordinates, insertCoordinates, permuteCoordinates,
    // collectCoordinates and dropCoordinates): their checks, messages and order after jdk26u's VarHandles; the handle an
    // Indirect over the target's variable, each access mode's method handle the target's adapted

    /** A handle over another's variable (jdk26u's IndirectVarHandle): each access mode's method handle the target's, adapted by the factory. */
    static final class Indirect extends VarHandle {
        final VarHandle target;
        final BiFunction<AccessMode, MethodHandle, MethodHandle> factory;
        private final MethodHandle[] adapted = new MethodHandle[AccessMode.values().length];

        Indirect(VarHandle target, Class<?> varType, Class<?>[] coordinates,
                 BiFunction<AccessMode, MethodHandle, MethodHandle> factory, boolean exact) {
            super(varType, coordinates, exact);
            this.target = target;
            this.factory = factory;
        }

        @Override
        Object access(AccessMode m, Object[] a) {
            MethodHandle h = adapted[m.ordinal()];
            if (h == null) {
                h = factory.apply(m, target.toMethodHandle(m)).asFixedArity();
                adapted[m.ordinal()] = h;
            }
            try {
                return h.invokeImpl(a);
            } catch (RuntimeException | Error e) {
                throw e;
            } catch (Throwable e) {
                throw new IllegalStateException("Adapter handle threw checked exception", e);
            }
        }

        @Override
        boolean supports(int op) {
            return target.supports(op);
        }

        @Override
        boolean supports(AccessMode m) {
            return target.supports(m);
        }

        @Override
        VarHandle withExact(boolean exact) {
            return new Indirect(target, varType, coordinates, factory, exact);
        }
    }

    /** jdk26u's VarHandles.exceptionTypes: a direct handle's member's declared exceptions, null when unknown. */
    private static Class<?>[] exceptionTypes(MethodHandle h) {
        if (h instanceof DirectMethodHandle d) {
            if (d.member instanceof java.lang.reflect.Executable e) {
                return e.getExceptionTypes();
            }
            return new Class<?>[0];
        }
        return null;
    }

    private static boolean isCheckedException(Class<?> c) {
        return Throwable.class.isAssignableFrom(c)
               && !RuntimeException.class.isAssignableFrom(c)
               && !Error.class.isAssignableFrom(c);
    }

    /** jdk26u's VarHandles.adaptForCheckedExceptions: a direct handle that declares a checked exception refused, any other's checked exception an IllegalStateException when thrown. */
    private static MethodHandle adaptForCheckedExceptions(MethodHandle target) {
        Class<?>[] exceptionTypes = exceptionTypes(target);
        if (exceptionTypes != null) {
            for (Class<?> c : exceptionTypes) {
                if (isCheckedException(c)) {
                    throw newIllegalArgumentException("Cannot adapt a var handle with a method handle which throws checked exceptions");
                }
            }
            return target;
        }
        MethodHandle t = target.asFixedArity();
        return MethodHandleImpl.adapter(target.type(), a -> {
            try {
                return t.invokeImpl(a);
            } catch (RuntimeException | Error e) {
                throw e;
            } catch (Throwable e) {
                throw new IllegalStateException("Adapter handle threw checked exception", e);
            }
        });
    }

    private static Object[] slice(Object[] a, int from, int to) {
        return Arrays.copyOfRange(a, from, to);
    }

    static VarHandle filterValue(VarHandle target, MethodHandle pFilterToTarget, MethodHandle pFilterFromTarget) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(pFilterToTarget);
        Objects.requireNonNull(pFilterFromTarget);
        MethodHandle filterToTarget = adaptForCheckedExceptions(pFilterToTarget);
        MethodHandle filterFromTarget = adaptForCheckedExceptions(pFilterFromTarget);

        List<Class<?>> newCoordinates = new ArrayList<>(target.coordinateTypes());
        List<Class<?>> additionalCoordinates = new ArrayList<>();
        MethodType fromType = filterFromTarget.type(), toType = filterToTarget.type();
        if (fromType.parameterCount() != toType.parameterCount()) {
            throw newIllegalArgumentException("filterFromTarget and filterToTarget have different arity", fromType, toType);
        } else if (fromType.parameterCount() < 1) {
            throw newIllegalArgumentException("filterFromTarget filter type has wrong arity", fromType);
        } else if (toType.parameterCount() < 1) {
            throw newIllegalArgumentException("filterToTarget filter type has wrong arity", fromType);
        } else if (fromType.lastParameterType() != toType.returnType() || toType.lastParameterType() != fromType.returnType()) {
            throw newIllegalArgumentException("filterFromTarget and filterToTarget filter types do not match", fromType, toType);
        } else if (target.varType() != fromType.lastParameterType()) {
            throw newIllegalArgumentException("filterFromTarget filter type does not match target var handle type", fromType, target.varType());
        } else if (target.varType() != toType.returnType()) {
            throw newIllegalArgumentException("filterFromTarget filter type does not match target var handle type", toType, target.varType());
        } else if (fromType.parameterCount() > 1) {
            for (int i = 0; i < fromType.parameterCount() - 1; i++) {
                if (fromType.parameterType(i) != toType.parameterType(i)) {
                    throw newIllegalArgumentException("filterFromTarget and filterToTarget filter types do not match", fromType, toType);
                } else {
                    newCoordinates.add(fromType.parameterType(i));
                    additionalCoordinates.add(fromType.parameterType(i));
                }
            }
        }
        int nc = target.coordinateTypes().size(), nx = additionalCoordinates.size();
        MethodHandle to = filterToTarget.asFixedArity(), from = filterFromTarget.asFixedArity();
        return new Indirect(target, fromType.returnType(), newCoordinates.toArray(new Class<?>[0]), (mode, modeHandle) -> {
            MethodType mt = modeHandle.type();
            int nv = mt.parameterCount() - nc;  // the values: none, one or two of the target's type
            Class<?>[] ps = mt.parameterArray();
            List<Class<?>> np = new ArrayList<>(Arrays.asList(ps).subList(0, nc));
            np.addAll(additionalCoordinates);
            for (int i = 0; i < nv; i++) np.add(fromType.returnType());
            Class<?> rt = mt.returnType();
            boolean filtered = mode.at == AT_GET || mode.at == AT_GET_AND_UPDATE || mode.at == AT_COMPARE_AND_EXCHANGE;
            MethodType nt = MethodType.methodType(filtered ? fromType.returnType() : rt, np);
            MethodHandle h = modeHandle.asFixedArity();
            return MethodHandleImpl.adapter(nt, a -> {
                Object[] x = slice(a, nc, nc + nx);
                Object[] b = new Object[nc + nv];
                System.arraycopy(a, 0, b, 0, nc);
                for (int i = 0; i < nv; i++) {
                    Object[] fa = Arrays.copyOf(x, nx + 1);
                    fa[nx] = a[nc + nx + i];
                    b[nc + i] = to.invokeImpl(fa);
                }
                Object r = h.invokeImpl(b);
                if (!filtered) {
                    return r;
                }
                Object[] fa = Arrays.copyOf(x, nx + 1);
                fa[nx] = r;
                return from.invokeImpl(fa);
            });
        }, false);
    }

    static VarHandle filterCoordinates(VarHandle target, int pos, MethodHandle... filters) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(filters);

        List<Class<?>> targetCoordinates = target.coordinateTypes();
        if (pos < 0 || pos >= targetCoordinates.size()) {
            throw newIllegalArgumentException("Invalid position " + pos + " for coordinate types", targetCoordinates);
        } else if (pos + filters.length > targetCoordinates.size()) {
            throw new IllegalArgumentException("Too many filters");
        }

        if (filters.length == 0) return target;

        List<Class<?>> newCoordinates = new ArrayList<>(targetCoordinates);
        MethodHandle[] fs = new MethodHandle[filters.length];
        for (int i = 0; i < filters.length; i++) {
            MethodHandle filter = Objects.requireNonNull(filters[i]);
            filter = adaptForCheckedExceptions(filter);
            MethodType filterType = filter.type();
            if (filterType.parameterCount() != 1) {
                throw newIllegalArgumentException("Invalid filter type " + filterType);
            } else if (newCoordinates.get(pos + i) != filterType.returnType()) {
                throw newIllegalArgumentException("Invalid filter type " + filterType + " for coordinate type " + newCoordinates.get(i));
            }
            newCoordinates.set(pos + i, filters[i].type().parameterType(0));
            fs[i] = filter;
        }

        return new Indirect(target, target.varType(), newCoordinates.toArray(new Class<?>[0]),
                (mode, modeHandle) -> MethodHandles.filterArguments(modeHandle, pos, fs), false);
    }

    static VarHandle insertCoordinates(VarHandle target, int pos, Object... values) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(values);

        List<Class<?>> targetCoordinates = target.coordinateTypes();
        if (pos < 0 || pos >= targetCoordinates.size()) {
            throw newIllegalArgumentException("Invalid position " + pos + " for coordinate types", targetCoordinates);
        } else if (pos + values.length > targetCoordinates.size()) {
            throw new IllegalArgumentException("Too many values");
        }

        if (values.length == 0) return target;

        List<Class<?>> newCoordinates = new ArrayList<>(targetCoordinates);
        Object[] vs = new Object[values.length];
        for (int i = 0; i < values.length; i++) {
            Class<?> pt = newCoordinates.get(pos);
            if (pt.isPrimitive()) {
                // jdk26u: Wrapper.convert, a widening of the value's own primitive (its message the wrapper's first)
                Class<?> vp = MethodHandleImpl.unwrapped(Objects.requireNonNull(values[i]).getClass());
                if (vp == null || vp == void.class || (vp != pt && !MethodHandleImpl.widens(vp, pt))) {
                    throw new ClassCastException(MethodHandleImpl.wrapper(pt) + " is not compatible with " + values[i].getClass());
                }
                vs[i] = MethodHandleImpl.convert(values[i], Object.class, pt, false);
            } else {
                vs[i] = pt.cast(values[i]);
            }
            newCoordinates.remove(pos);
        }

        return new Indirect(target, target.varType(), newCoordinates.toArray(new Class<?>[0]),
                (mode, modeHandle) -> MethodHandles.insertArguments(modeHandle, pos, vs), false);
    }

    static VarHandle permuteCoordinates(VarHandle target, List<Class<?>> newCoordinates, int... reorder) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(newCoordinates);
        Objects.requireNonNull(reorder);

        List<Class<?>> targetCoordinates = target.coordinateTypes();
        permuteArgumentChecks(reorder, MethodType.methodType(void.class, newCoordinates),
                              MethodType.methodType(void.class, targetCoordinates));
        Class<?>[] nc = newCoordinates.toArray(new Class<?>[0]);
        int[] r = reorder.clone();
        return new Indirect(target, target.varType(), nc, (mode, modeHandle) -> {
            MethodType mt = modeHandle.type();
            int values = mt.parameterCount() - targetCoordinates.size();
            int[] order = Arrays.copyOf(r, r.length + values);
            for (int i = 0; i < values; i++) {
                order[r.length + i] = nc.length + i;
            }
            List<Class<?>> np = new ArrayList<>(Arrays.asList(nc));
            np.addAll(mt.parameterList().subList(targetCoordinates.size(), mt.parameterCount()));
            return MethodHandles.permuteArguments(modeHandle, MethodType.methodType(mt.returnType(), np), order);
        }, false);
    }

    /** jdk26u's MethodHandles.permuteArgumentChecks. */
    private static void permuteArgumentChecks(int[] reorder, MethodType newType, MethodType oldType) {
        if (newType.returnType() != oldType.returnType())
            throw newIllegalArgumentException("return types do not match", oldType, newType);
        if (reorder.length != oldType.parameterCount())
            throw newIllegalArgumentException("old type parameter count and reorder array length do not match",
                                              oldType, Arrays.toString(reorder));
        int limit = newType.parameterCount();
        for (int j = 0; j < reorder.length; j++) {
            int i = reorder[j];
            if (i < 0 || i >= limit) {
                throw newIllegalArgumentException("index is out of bounds for new type", i, newType);
            }
            Class<?> src = newType.parameterType(i);
            Class<?> dst = oldType.parameterType(j);
            if (src != dst)
                throw newIllegalArgumentException("parameter types do not match after reorder", oldType, newType);
        }
    }

    static VarHandle collectCoordinates(VarHandle target, int pos, MethodHandle pFilter) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(pFilter);
        MethodHandle filter = adaptForCheckedExceptions(pFilter);

        List<Class<?>> targetCoordinates = target.coordinateTypes();
        if (pos < 0 || pos >= targetCoordinates.size()) {
            throw newIllegalArgumentException("Invalid position " + pos + " for coordinate types", targetCoordinates);
        } else if (filter.type().returnType() != void.class && filter.type().returnType() != targetCoordinates.get(pos)) {
            throw newIllegalArgumentException("Invalid filter type " + filter.type() + " for coordinate type " + targetCoordinates.get(pos));
        }

        // a void filter's parameters inserted before the coordinate at pos, as collectArguments inserts them
        List<Class<?>> newCoordinates = new ArrayList<>(targetCoordinates);
        if (filter.type().returnType() != void.class) {
            newCoordinates.remove(pos);
        }
        newCoordinates.addAll(pos, filter.type().parameterList());

        return new Indirect(target, target.varType(), newCoordinates.toArray(new Class<?>[0]),
                (mode, modeHandle) -> MethodHandles.collectArguments(modeHandle, pos, filter), false);
    }

    static VarHandle dropCoordinates(VarHandle target, int pos, Class<?>... valueTypes) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(valueTypes);

        List<Class<?>> targetCoordinates = target.coordinateTypes();
        if (pos < 0 || pos > targetCoordinates.size()) {
            throw newIllegalArgumentException("Invalid position " + pos + " for coordinate types", targetCoordinates);
        }

        if (valueTypes.length == 0) return target;

        List<Class<?>> newCoordinates = new ArrayList<>(targetCoordinates);
        newCoordinates.addAll(pos, List.of(valueTypes));

        return new Indirect(target, target.varType(), newCoordinates.toArray(new Class<?>[0]),
                (mode, modeHandle) -> MethodHandles.dropArguments(modeHandle, pos, valueTypes), false);
    }
}
