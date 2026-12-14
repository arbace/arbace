/*
 * Arbace (overlay/jdk, J2G-SPEC section 8.5, "As built: JB4"; the user's JBS3 (a) of 2026-12-07): jrt's
 * java.lang.invoke.VarHandle, a class of the Go build's world. The API is jdk26u's
 * (https://github.com/openjdk/jdk26u at baf63fb, src/java.base/share/classes/java/lang/invoke/VarHandle.java): its
 * 31 signature polymorphic access modes, AccessMode with its method names, the access mode types, VarHandleDesc, the
 * fences. The implementation is jrt's, not the JDK's VarForms and LambdaForms: a handle is one of
 * java.lang.invoke.VarHandleImpl's (a field, a static field, an array's elements, a byte[] or a ByteBuffer viewed as
 * wider elements), whose access reaches the variable through jdk.internal.jrt.VarHandleMemory, the Go atomics of
 * jrt's Unsafe on the same memory (go/arbace/jrt/varhandle.ae). A call of an access mode is compiled one of two ways
 * (J2G-SPEC section 8.5): on a constant handle (a static final field its class's initializer makes) j2g writes the
 * atomic operation itself; on any other handle the Java forms' analyzer writes jdk.internal.jrt.VarHandles' access,
 * which calls accessFrom below with the call site's type: the handle's exact or invoke behavior, asType's conversions
 * by jrt's MethodHandle (the access mode's method handle, of type (VarHandle, coordinates..., values...)R, as the
 * JDK's getMethodHandle), an unsupported mode's UnsupportedOperationException. Every access mode is sequentially
 * consistent (Go's atomics), stronger than the plain, opaque and acquire/release modes require; a weak
 * compare-and-set never fails spuriously. Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.invoke;

import java.lang.constant.ClassDesc;
import java.lang.constant.Constable;
import java.lang.constant.ConstantDesc;
import java.lang.constant.ConstantDescs;
import java.lang.constant.DirectMethodHandleDesc;
import java.lang.constant.DynamicConstantDesc;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;
import java.util.Optional;

import jdk.internal.jrt.VarHandles;
import jdk.internal.misc.Unsafe;

/** A dynamically strongly typed reference to a variable, or to a parametrically-defined family of variables. */
public abstract class VarHandle implements Constable {

    // the operations of the access modes
    static final int OP_GET = 0;
    static final int OP_SET = 1;
    static final int OP_CAS = 2;
    static final int OP_CMPXCHG = 3;
    static final int OP_SWAP = 4;
    static final int OP_ADD = 5;
    static final int OP_OR = 6;
    static final int OP_AND = 7;
    static final int OP_XOR = 8;

    // the access types: the shapes of the access mode types
    static final int AT_GET = 0;
    static final int AT_SET = 1;
    static final int AT_COMPARE_AND_SET = 2;
    static final int AT_COMPARE_AND_EXCHANGE = 3;
    static final int AT_GET_AND_UPDATE = 4;

    private static final Unsafe UNSAFE = Unsafe.getUnsafe();

    static {
        VarHandles.setAccess(new VarHandles.Access() {
            @Override
            public Object access(Object vh, String mode, MethodType site, Object[] args) {
                return ((VarHandle) vh).accessFrom(AccessMode.valueFromMethodName(mode), site, args, false);
            }
        });
    }

    final Class<?> varType;
    final Class<?>[] coordinates;
    final boolean exact;
    private final MethodHandle[] handles = new MethodHandle[AccessMode.COUNT];

    VarHandle(Class<?> varType, Class<?>[] coordinates, boolean exact) {
        this.varType = varType;
        this.coordinates = coordinates;
        this.exact = exact;
    }

    // ---------------------------------------------------------------------------------------
    // the access modes (signature polymorphic: their calls are compiled, above; jrt's natives
    // answer a reflective call)

    /** Returns the value of a variable, with memory semantics of reading as if the variable was declared non-volatile. */
    public final native Object get(Object... args);

    /** Sets the value of a variable to the newValue, with memory semantics of setting as if the variable was declared non-volatile and non-final. */
    public final native void set(Object... args);

    /** Returns the value of a variable, with memory semantics of reading as if the variable was declared volatile. */
    public final native Object getVolatile(Object... args);

    /** Sets the value of a variable to the newValue, with memory semantics of setting as if the variable was declared volatile. */
    public final native void setVolatile(Object... args);

    /** Returns the value of a variable, accessed in program order, but with no assurance of memory ordering effects with respect to other threads. */
    public final native Object getOpaque(Object... args);

    /** Sets the value of a variable to the newValue, in program order, but with no assurance of memory ordering effects with respect to other threads. */
    public final native void setOpaque(Object... args);

    /** Returns the value of a variable, and ensures that subsequent loads and stores are not reordered before this access. */
    public final native Object getAcquire(Object... args);

    /** Sets the value of a variable to the newValue, and ensures that prior loads and stores are not reordered after this access. */
    public final native void setRelease(Object... args);

    /** Atomically sets the value of a variable to the newValue with the memory semantics of setVolatile if the variable's current value, the witness value, == the expectedValue. */
    public final native boolean compareAndSet(Object... args);

    /** Atomically sets the value of a variable to the newValue with the memory semantics of setVolatile if the witness value == the expectedValue; returns the witness value. */
    public final native Object compareAndExchange(Object... args);

    /** compareAndExchange with the memory semantics of setVolatile and getAcquire. */
    public final native Object compareAndExchangeAcquire(Object... args);

    /** compareAndExchange with the memory semantics of setRelease and get. */
    public final native Object compareAndExchangeRelease(Object... args);

    /** Possibly atomically sets the value of a variable to the newValue with the semantics of set if the witness value == the expectedValue. */
    public final native boolean weakCompareAndSetPlain(Object... args);

    /** Possibly atomically sets the value of a variable to the newValue with the memory semantics of setVolatile if the witness value == the expectedValue. */
    public final native boolean weakCompareAndSet(Object... args);

    /** weakCompareAndSet with the memory semantics of set and getAcquire. */
    public final native boolean weakCompareAndSetAcquire(Object... args);

    /** weakCompareAndSet with the memory semantics of setRelease and get. */
    public final native boolean weakCompareAndSetRelease(Object... args);

    /** Atomically sets the value of a variable to the newValue with the memory semantics of setVolatile and returns the previous value. */
    public final native Object getAndSet(Object... args);

    /** getAndSet with the memory semantics of set and getAcquire. */
    public final native Object getAndSetAcquire(Object... args);

    /** getAndSet with the memory semantics of setRelease and get. */
    public final native Object getAndSetRelease(Object... args);

    /** Atomically adds the value to the current value of a variable with the memory semantics of setVolatile, and returns the previous value. */
    public final native Object getAndAdd(Object... args);

    /** getAndAdd with the memory semantics of set and getAcquire. */
    public final native Object getAndAddAcquire(Object... args);

    /** getAndAdd with the memory semantics of setRelease and get. */
    public final native Object getAndAddRelease(Object... args);

    /** Atomically sets the value of a variable to the bitwise OR of its current value and the mask, with the memory semantics of setVolatile; returns the previous value. */
    public final native Object getAndBitwiseOr(Object... args);

    /** getAndBitwiseOr with the memory semantics of set and getAcquire. */
    public final native Object getAndBitwiseOrAcquire(Object... args);

    /** getAndBitwiseOr with the memory semantics of setRelease and get. */
    public final native Object getAndBitwiseOrRelease(Object... args);

    /** Atomically sets the value of a variable to the bitwise AND of its current value and the mask, with the memory semantics of setVolatile; returns the previous value. */
    public final native Object getAndBitwiseAnd(Object... args);

    /** getAndBitwiseAnd with the memory semantics of set and getAcquire. */
    public final native Object getAndBitwiseAndAcquire(Object... args);

    /** getAndBitwiseAnd with the memory semantics of setRelease and get. */
    public final native Object getAndBitwiseAndRelease(Object... args);

    /** Atomically sets the value of a variable to the bitwise XOR of its current value and the mask, with the memory semantics of setVolatile; returns the previous value. */
    public final native Object getAndBitwiseXor(Object... args);

    /** getAndBitwiseXor with the memory semantics of set and getAcquire. */
    public final native Object getAndBitwiseXorAcquire(Object... args);

    /** getAndBitwiseXor with the memory semantics of setRelease and get. */
    public final native Object getAndBitwiseXorRelease(Object... args);

    // ---------------------------------------------------------------------------------------
    // what a handle does (VarHandleImpl's)

    /** The access of mode m to the variable the coordinates name: args are the coordinates, then the values, of the access mode's type (boxed). */
    abstract Object access(AccessMode m, Object[] args);

    /** Whether the variable supports the operation op. */
    abstract boolean supports(int op);

    /** Whether the variable supports the access mode m: its operation's support (a byte[] view's, its plain get and set alone). */
    boolean supports(AccessMode m) {
        return supports(m.op);
    }

    /** This handle with invoke-exact behavior, or with invoke behavior. */
    abstract VarHandle withExact(boolean exact);

    /** The nominal descriptor of this handle, if it can be described. */
    Optional<VarHandleDesc> describe() {
        return Optional.empty();
    }

    // ---------------------------------------------------------------------------------------
    // the call of an access mode

    /**
     * jrt: the access mode m called from a call site of type site with the arguments args (jdk.internal.jrt.VarHandles,
     * and the invokers): the call site's type checked exactly when this handle has invoke-exact behavior or the invoker
     * is exact, an unsupported mode's UnsupportedOperationException, then the access mode's method handle invoked from
     * the call site's type (asType's conversions, WrongMethodTypeException when the types do not convert).
     */
    final Object accessFrom(AccessMode m, MethodType site, Object[] args, boolean exactInvoker) {
        MethodType t = accessModeType(m);
        if (exactInvoker) {
            // the exact invoker (Invokers.checkVarHandleExactType): the mode's method handle first, then its type
            if (!supports(m)) {
                throw new UnsupportedOperationException();
            }
            if (!t.equals(site)) {
                throw new WrongMethodTypeException("expected " + site.insertParameterTypes(0, VarHandle.class)
                                                   + " but encountered " + t.insertParameterTypes(0, VarHandle.class));
            }
        } else if (exact && !t.equals(site)) {
            throw new WrongMethodTypeException("handle's method type " + t + " but found " + site);
        }
        if (!supports(m)) {
            throw new UnsupportedOperationException();
        }
        Object[] a = new Object[args.length + 1];
        a[0] = this;
        System.arraycopy(args, 0, a, 1, args.length);
        try {
            return methodHandle(m).invokeFrom(site.insertParameterTypes(0, VarHandle.class), a);
        } catch (RuntimeException | Error e) {
            throw e;
        } catch (Throwable e) {
            throw new InternalError(e);
        }
    }

    /** The method handle of access mode m on handles of this one's type: (VarHandle, coordinates..., values...)R. */
    final MethodHandle methodHandle(AccessMode m) {
        MethodHandle h = handles[m.ordinal()];
        if (h == null) {
            h = MethodHandleImpl.adapter(accessModeType(m).insertParameterTypes(0, VarHandle.class),
                                         a -> ((VarHandle) a[0]).access(m, Arrays.copyOfRange(a, 1, a.length)));
            handles[m.ordinal()] = h;
        }
        return h;
    }

    /** The invoker of access mode m for call sites of type type: (VarHandle, type's parameters...)R (MethodHandles' varHandleInvoker and varHandleExactInvoker). */
    static MethodHandle invoker(AccessMode m, MethodType type, boolean exactInvoker) {
        Objects.requireNonNull(m);
        Objects.requireNonNull(type);
        return MethodHandleImpl.adapter(type.insertParameterTypes(0, VarHandle.class),
                                        a -> ((VarHandle) Objects.requireNonNull(a[0]))
                                                 .accessFrom(m, type, Arrays.copyOfRange(a, 1, a.length), exactInvoker));
    }

    // ---------------------------------------------------------------------------------------
    // the handle's description

    /** Returns true if this VarHandle has invoke-exact behavior. */
    public boolean hasInvokeExactBehavior() {
        return exact;
    }

    /** Returns a VarHandle, with access to the same variable(s) as this VarHandle, but whose invocation behavior of access modes is adjusted to invoke-exact behavior. */
    public VarHandle withInvokeExactBehavior() {
        return exact ? this : withExact(true);
    }

    /** Returns a VarHandle, with access to the same variable(s) as this VarHandle, but whose invocation behavior of access modes is adjusted to invoke behavior. */
    public VarHandle withInvokeBehavior() {
        return exact ? withExact(false) : this;
    }

    /** Returns the variable type of variables referenced by this VarHandle. */
    public Class<?> varType() {
        return varType;
    }

    /** Returns the coordinate types for this VarHandle. */
    public List<Class<?>> coordinateTypes() {
        return List.of(coordinates);
    }

    /** Obtains the access mode type for this VarHandle and a given access mode. */
    public final MethodType accessModeType(AccessMode accessMode) {
        return accessModeType(accessMode.at);
    }

    /** The access mode type of the access type at. */
    final MethodType accessModeType(int at) {
        int n = coordinates.length;
        Class<?>[] ps;
        switch (at) {
            case AT_GET:
                return MethodType.methodType(varType, coordinates);
            case AT_SET:
                ps = Arrays.copyOf(coordinates, n + 1);
                ps[n] = varType;
                return MethodType.methodType(void.class, ps);
            case AT_COMPARE_AND_SET:
                ps = Arrays.copyOf(coordinates, n + 2);
                ps[n] = varType;
                ps[n + 1] = varType;
                return MethodType.methodType(boolean.class, ps);
            case AT_COMPARE_AND_EXCHANGE:
                ps = Arrays.copyOf(coordinates, n + 2);
                ps[n] = varType;
                ps[n + 1] = varType;
                return MethodType.methodType(varType, ps);
            default:
                ps = Arrays.copyOf(coordinates, n + 1);
                ps[n] = varType;
                return MethodType.methodType(varType, ps);
        }
    }

    /** Returns true if the given access mode is supported, otherwise false. */
    public boolean isAccessModeSupported(AccessMode accessMode) {
        return supports(accessMode);
    }

    /** Obtains a method handle bound to this VarHandle and the given access mode. */
    public MethodHandle toMethodHandle(AccessMode accessMode) {
        if (isAccessModeSupported(accessMode)) {
            return methodHandle(accessMode).bindTo(this);
        }
        // invoking it throws UnsupportedOperationException, as the JDK's
        return invoker(accessMode, accessModeType(accessMode), false).bindTo(this);
    }

    /** Return a nominal descriptor for this instance, if one can be constructed, or an empty Optional if one cannot be. */
    @Override
    public Optional<VarHandleDesc> describeConstable() {
        return describe();
    }

    /** Returns a compact textual description of this VarHandle, including the type of variable described, and a description of its coordinates. */
    @Override
    public final String toString() {
        return String.format("VarHandle[varType=%s, coord=%s]", varType().getName(), coordinateTypes());
    }

    // ---------------------------------------------------------------------------------------
    // the fences (a call in Java forms is compiled to jrt's VhFence: these bodies answer reflection)

    /** Ensures that loads and stores before the fence will not be reordered with loads and stores after the fence. */
    public static void fullFence() {
        UNSAFE.fullFence();
    }

    /** Ensures that loads before the fence will not be reordered with loads and stores after the fence. */
    public static void acquireFence() {
        UNSAFE.loadFence();
    }

    /** Ensures that loads and stores before the fence will not be reordered with stores after the fence. */
    public static void releaseFence() {
        UNSAFE.storeFence();
    }

    /** Ensures that loads before the fence will not be reordered with loads after the fence. */
    public static void loadLoadFence() {
        UNSAFE.loadFence();
    }

    /** Ensures that stores before the fence will not be reordered with stores after the fence. */
    public static void storeStoreFence() {
        UNSAFE.storeStoreFence();
    }

    // ---------------------------------------------------------------------------------------
    // AccessMode

    /** The set of access modes that specify how a variable, referenced by a VarHandle, is accessed. */
    public enum AccessMode {
        GET("get", AT_GET, OP_GET),
        SET("set", AT_SET, OP_SET),
        GET_VOLATILE("getVolatile", AT_GET, OP_GET),
        SET_VOLATILE("setVolatile", AT_SET, OP_SET),
        GET_ACQUIRE("getAcquire", AT_GET, OP_GET),
        SET_RELEASE("setRelease", AT_SET, OP_SET),
        GET_OPAQUE("getOpaque", AT_GET, OP_GET),
        SET_OPAQUE("setOpaque", AT_SET, OP_SET),
        COMPARE_AND_SET("compareAndSet", AT_COMPARE_AND_SET, OP_CAS),
        COMPARE_AND_EXCHANGE("compareAndExchange", AT_COMPARE_AND_EXCHANGE, OP_CMPXCHG),
        COMPARE_AND_EXCHANGE_ACQUIRE("compareAndExchangeAcquire", AT_COMPARE_AND_EXCHANGE, OP_CMPXCHG),
        COMPARE_AND_EXCHANGE_RELEASE("compareAndExchangeRelease", AT_COMPARE_AND_EXCHANGE, OP_CMPXCHG),
        WEAK_COMPARE_AND_SET_PLAIN("weakCompareAndSetPlain", AT_COMPARE_AND_SET, OP_CAS),
        WEAK_COMPARE_AND_SET("weakCompareAndSet", AT_COMPARE_AND_SET, OP_CAS),
        WEAK_COMPARE_AND_SET_ACQUIRE("weakCompareAndSetAcquire", AT_COMPARE_AND_SET, OP_CAS),
        WEAK_COMPARE_AND_SET_RELEASE("weakCompareAndSetRelease", AT_COMPARE_AND_SET, OP_CAS),
        GET_AND_SET("getAndSet", AT_GET_AND_UPDATE, OP_SWAP),
        GET_AND_SET_ACQUIRE("getAndSetAcquire", AT_GET_AND_UPDATE, OP_SWAP),
        GET_AND_SET_RELEASE("getAndSetRelease", AT_GET_AND_UPDATE, OP_SWAP),
        GET_AND_ADD("getAndAdd", AT_GET_AND_UPDATE, OP_ADD),
        GET_AND_ADD_ACQUIRE("getAndAddAcquire", AT_GET_AND_UPDATE, OP_ADD),
        GET_AND_ADD_RELEASE("getAndAddRelease", AT_GET_AND_UPDATE, OP_ADD),
        GET_AND_BITWISE_OR("getAndBitwiseOr", AT_GET_AND_UPDATE, OP_OR),
        GET_AND_BITWISE_OR_RELEASE("getAndBitwiseOrRelease", AT_GET_AND_UPDATE, OP_OR),
        GET_AND_BITWISE_OR_ACQUIRE("getAndBitwiseOrAcquire", AT_GET_AND_UPDATE, OP_OR),
        GET_AND_BITWISE_AND("getAndBitwiseAnd", AT_GET_AND_UPDATE, OP_AND),
        GET_AND_BITWISE_AND_RELEASE("getAndBitwiseAndRelease", AT_GET_AND_UPDATE, OP_AND),
        GET_AND_BITWISE_AND_ACQUIRE("getAndBitwiseAndAcquire", AT_GET_AND_UPDATE, OP_AND),
        GET_AND_BITWISE_XOR("getAndBitwiseXor", AT_GET_AND_UPDATE, OP_XOR),
        GET_AND_BITWISE_XOR_RELEASE("getAndBitwiseXorRelease", AT_GET_AND_UPDATE, OP_XOR),
        GET_AND_BITWISE_XOR_ACQUIRE("getAndBitwiseXorAcquire", AT_GET_AND_UPDATE, OP_XOR);

        static final int COUNT = 31;

        final String methodName;
        final int at;
        final int op;

        AccessMode(String methodName, int at, int op) {
            this.methodName = methodName;
            this.at = at;
            this.op = op;
        }

        /** Returns the VarHandle signature-polymorphic method name associated with this AccessMode value. */
        public String methodName() {
            return methodName;
        }

        /** Returns the AccessMode value associated with the specified VarHandle signature-polymorphic method name. */
        public static AccessMode valueFromMethodName(String methodName) {
            for (AccessMode m : values()) {
                if (m.methodName.equals(methodName)) {
                    return m;
                }
            }
            throw new IllegalArgumentException("No AccessMode value for method name " + methodName);
        }
    }

    // ---------------------------------------------------------------------------------------
    // VarHandleDesc (jdk26u's, as the JDK's text describes it)

    /** A nominal descriptor for a VarHandle constant. */
    public static final class VarHandleDesc extends DynamicConstantDesc<VarHandle> {

        /** Kinds of variable handle descs. */
        private enum Kind {
            FIELD(ConstantDescs.BSM_VARHANDLE_FIELD),
            STATIC_FIELD(ConstantDescs.BSM_VARHANDLE_STATIC_FIELD),
            ARRAY(ConstantDescs.BSM_VARHANDLE_ARRAY);

            final DirectMethodHandleDesc bootstrapMethod;

            Kind(DirectMethodHandleDesc bootstrapMethod) {
                this.bootstrapMethod = bootstrapMethod;
            }

            ConstantDesc[] toBSMArgs(ClassDesc declaringClass, ClassDesc varType) {
                if (this == ARRAY) {
                    return new ConstantDesc[] {declaringClass};
                }
                return new ConstantDesc[] {declaringClass, varType};
            }
        }

        private final Kind kind;
        private final ClassDesc declaringClass;
        private final ClassDesc varType;

        private VarHandleDesc(Kind kind, String name, ClassDesc declaringClass, ClassDesc varType) {
            super(kind.bootstrapMethod, name, ConstantDescs.CD_VarHandle, kind.toBSMArgs(declaringClass, varType));
            this.kind = kind;
            this.declaringClass = declaringClass;
            this.varType = varType;
        }

        /** Returns a VarHandleDesc corresponding to a VarHandle for an instance field. */
        public static VarHandleDesc ofField(ClassDesc declaringClass, String name, ClassDesc fieldType) {
            Objects.requireNonNull(declaringClass);
            Objects.requireNonNull(name);
            Objects.requireNonNull(fieldType);
            return new VarHandleDesc(Kind.FIELD, name, declaringClass, fieldType);
        }

        /** Returns a VarHandleDesc corresponding to a VarHandle for a static field. */
        public static VarHandleDesc ofStaticField(ClassDesc declaringClass, String name, ClassDesc fieldType) {
            Objects.requireNonNull(declaringClass);
            Objects.requireNonNull(name);
            Objects.requireNonNull(fieldType);
            return new VarHandleDesc(Kind.STATIC_FIELD, name, declaringClass, fieldType);
        }

        /** Returns a VarHandleDesc corresponding to a VarHandle for an array type. */
        public static VarHandleDesc ofArray(ClassDesc arrayClass) {
            Objects.requireNonNull(arrayClass);
            if (!arrayClass.isArray()) {
                throw new IllegalArgumentException("Array class argument not valid: " + arrayClass);
            }
            return new VarHandleDesc(Kind.ARRAY, ConstantDescs.DEFAULT_NAME, arrayClass, arrayClass.componentType());
        }

        /** Returns a ClassDesc describing the type of the variable described by this descriptor. */
        public ClassDesc varType() {
            return varType;
        }

        @Override
        public VarHandle resolveConstantDesc(MethodHandles.Lookup lookup) throws ReflectiveOperationException {
            if (kind == Kind.FIELD) {
                return lookup.findVarHandle(declaringClass.resolveConstantDesc(lookup), constantName(),
                                            varType.resolveConstantDesc(lookup));
            }
            if (kind == Kind.STATIC_FIELD) {
                return lookup.findStaticVarHandle(declaringClass.resolveConstantDesc(lookup), constantName(),
                                                  varType.resolveConstantDesc(lookup));
            }
            return MethodHandles.arrayElementVarHandle(declaringClass.resolveConstantDesc(lookup));
        }

        /** Returns a compact textual description of this constant description. */
        @Override
        public String toString() {
            if (kind == Kind.ARRAY) {
                return String.format("VarHandleDesc[%s[]]", declaringClass.displayName());
            }
            return String.format("VarHandleDesc[%s%s.%s:%s]", (kind == Kind.STATIC_FIELD) ? "static " : "",
                                 declaringClass.displayName(), constantName(), varType.displayName());
        }
    }
}
