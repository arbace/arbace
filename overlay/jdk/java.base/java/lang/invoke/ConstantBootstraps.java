/*
 * Arbace (overlay/jdk, J2G-SPEC section 8.5, "As built: JB4"): jrt's java.lang.invoke.ConstantBootstraps, the bootstrap
 * methods of dynamically-computed constants (JVMS 4.4.13), called as methods: the Go build resolves no condy (j2g reads
 * fieldVarHandle's calls in a static initializer as constant handles, J2G-SPEC section 8.5, F10). The members and their
 * checks are jdk26u's (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/java/lang/invoke/ConstantBootstraps.java; LICENSE.md), over jrt's lookups and handles: a
 * primitive's class by its descriptor character (sun.invoke.util.Wrapper's, outside the world), a static field's
 * finality by java.lang.reflect. Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.invoke;

import java.lang.reflect.Field;
import java.lang.reflect.Modifier;

import static java.util.Objects.requireNonNull;

/** Bootstrap methods for dynamically-computed constants. */
public final class ConstantBootstraps {

    private ConstantBootstraps() {
        throw new AssertionError();
    }

    /** Returns a null object reference for the reference type specified by type. */
    public static Object nullConstant(MethodHandles.Lookup lookup, String name, Class<?> type) {
        if (requireNonNull(type).isPrimitive()) {
            throw new IllegalArgumentException(String.format("not reference: %s", type));
        }
        return null;
    }

    /** Returns a Class mirror for the primitive type whose type descriptor is specified by name. */
    public static Class<?> primitiveClass(MethodHandles.Lookup lookup, String name, Class<?> type) {
        requireNonNull(name);
        requireNonNull(type);
        if (type != Class.class) {
            throw new IllegalArgumentException();
        }
        if (name.length() != 1) {
            throw new IllegalArgumentException(String.format("not primitive: %s", name));
        }
        switch (name.charAt(0)) {
            case 'Z': return boolean.class;
            case 'B': return byte.class;
            case 'S': return short.class;
            case 'C': return char.class;
            case 'I': return int.class;
            case 'J': return long.class;
            case 'F': return float.class;
            case 'D': return double.class;
            case 'V': return void.class;
            default: throw new IllegalArgumentException("not primitive: " + name);
        }
    }

    /** Returns an enum constant of the type specified by type with the name specified by name. */
    public static <E extends Enum<E>> E enumConstant(MethodHandles.Lookup lookup, String name, Class<E> type) {
        requireNonNull(lookup);
        requireNonNull(name);
        requireNonNull(type);
        validateClassAccess(lookup, type);
        return Enum.valueOf(type, name);
    }

    /** Returns the value of a static final field. */
    public static Object getStaticFinal(MethodHandles.Lookup lookup, String name, Class<?> type, Class<?> declaringClass) {
        requireNonNull(lookup);
        requireNonNull(name);
        requireNonNull(type);
        requireNonNull(declaringClass);

        final MethodHandle mh;
        try {
            mh = lookup.findStaticGetter(declaringClass, name, type);
            Field f = MethodHandles.Lookup.resolveField(declaringClass, name, type);
            if (f == null || !Modifier.isFinal(f.getModifiers())) {
                throw new IncompatibleClassChangeError("not a final field: " + name);
            }
        } catch (ReflectiveOperationException ex) {
            throw mapLookupExceptionToError(ex);
        }

        // Since mh is a handle to a static field only instances of VirtualMachineError are anticipated to be thrown, such
        // as OutOfMemoryError or StackOverflowError
        try {
            return mh.invokeWithArguments();
        } catch (RuntimeException | Error e) {
            throw e;
        } catch (Throwable e) {
            // Should not occur
            throw new LinkageError("Unexpected throwable", e);
        }
    }

    /** Returns the value of a static final field declared in the class which is the same as the field's type (or, for primitive-valued fields, declared in the wrapper class). */
    public static Object getStaticFinal(MethodHandles.Lookup lookup, String name, Class<?> type) {
        requireNonNull(type);
        final Class<?> declaring = type.isPrimitive() ? MethodHandleImpl.wrapper(type) : type;
        return getStaticFinal(lookup, name, type, declaring);
    }

    /** Returns the result of invoking a method handle with the provided arguments. */
    public static Object invoke(MethodHandles.Lookup lookup, String name, Class<?> type,
                                MethodHandle handle, Object... args) throws Throwable {
        requireNonNull(type);
        requireNonNull(handle);
        requireNonNull(args);

        if (type != handle.type().returnType()) {
            // Convert non-reference types to their corresponding reference types or vice versa if possible
            handle = handle.asType(handle.type().changeReturnType(type));
        }

        return handle.invokeWithArguments(args);
    }

    /** Finds a VarHandle for an instance field. */
    public static VarHandle fieldVarHandle(MethodHandles.Lookup lookup, String name, Class<VarHandle> type,
                                           Class<?> declaringClass, Class<?> fieldType) {
        requireNonNull(lookup);
        requireNonNull(name);
        requireNonNull(type);
        requireNonNull(declaringClass);
        requireNonNull(fieldType);
        if (type != VarHandle.class) {
            throw new IllegalArgumentException();
        }

        try {
            return lookup.findVarHandle(declaringClass, name, fieldType);
        } catch (ReflectiveOperationException e) {
            throw mapLookupExceptionToError(e);
        }
    }

    /** Finds a VarHandle for a static field. */
    public static VarHandle staticFieldVarHandle(MethodHandles.Lookup lookup, String name, Class<VarHandle> type,
                                                 Class<?> declaringClass, Class<?> fieldType) {
        requireNonNull(lookup);
        requireNonNull(name);
        requireNonNull(type);
        requireNonNull(declaringClass);
        requireNonNull(fieldType);
        if (type != VarHandle.class) {
            throw new IllegalArgumentException();
        }

        try {
            return lookup.findStaticVarHandle(declaringClass, name, fieldType);
        } catch (ReflectiveOperationException e) {
            throw mapLookupExceptionToError(e);
        }
    }

    /** Finds a VarHandle for an array type. */
    public static VarHandle arrayVarHandle(MethodHandles.Lookup lookup, String name, Class<VarHandle> type,
                                           Class<?> arrayClass) {
        requireNonNull(lookup);
        requireNonNull(type);
        requireNonNull(arrayClass);
        if (type != VarHandle.class) {
            throw new IllegalArgumentException();
        }

        return MethodHandles.arrayElementVarHandle(validateClassAccess(lookup, arrayClass));
    }

    /** Applies a conversion from a source type to a destination type. */
    public static Object explicitCast(MethodHandles.Lookup lookup, String name, Class<?> dstType, Object value)
            throws ClassCastException {
        if (dstType == void.class) {
            throw new ClassCastException("Can not convert to void");
        }
        if (dstType == Object.class) {
            return value;
        }

        MethodHandle id = MethodHandles.identity(dstType);
        MethodType mt = MethodType.methodType(dstType, Object.class);
        MethodHandle conv = MethodHandles.explicitCastArguments(id, mt);
        try {
            return conv.invokeWithArguments(value);
        } catch (RuntimeException | Error e) {
            throw e; // let specified CCE and other runtime exceptions/errors through
        } catch (Throwable throwable) {
            throw new InternalError(throwable); // Not specified, throw InternalError
        }
    }

    private static <T> Class<T> validateClassAccess(MethodHandles.Lookup lookup, Class<T> type) {
        try {
            lookup.accessClass(type);
            return type;
        } catch (ReflectiveOperationException ex) {
            throw mapLookupExceptionToError(ex);
        }
    }

    private static LinkageError mapLookupExceptionToError(ReflectiveOperationException ex) {
        if (ex instanceof IllegalAccessException) {
            return new IllegalAccessError(ex.getMessage());
        }
        if (ex instanceof NoSuchFieldException) {
            return new NoSuchFieldError(ex.getMessage());
        }
        if (ex instanceof NoSuchMethodException) {
            return new NoSuchMethodError(ex.getMessage());
        }
        return new LinkageError(ex.getMessage(), ex);
    }
}
