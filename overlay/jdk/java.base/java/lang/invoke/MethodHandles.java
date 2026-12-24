/*
 * Arbace (overlay/jdk, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F15 (java.lang.invoke)"): jrt's
 * java.lang.invoke.MethodHandles and its Lookup, over jrt's handles (MethodHandle's header) and
 * java.lang.reflect. The API is jdk26u's (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/java/lang/invoke/MethodHandles.java); the parts whose text is not the VM's
 * are jdk26u's (Copyright (c) 2008, 2025, Oracle and/or its affiliates, GPL 2 with the Classpath Exception:
 * LICENSE.md): the lookup modes and their constants, in, dropLookupMode, lookupModes, toString,
 * hasFullPrivilegeAccess, the access checks by sun.invoke.util.VerifyAccess (derived: no module boundary),
 * findSpecial's special caller rule, the protected receiver's restriction, the combinators' argument checks.
 * What the VM did: a member's resolution is the JVM's (JVMS 5.4.3.2-5.4.3.4: the class, its superclasses,
 * then its superinterfaces; an interface's Object methods) over the classes' declared members by reflection,
 * the member's descriptor matched exactly; a handle is a DirectMethodHandle; the combinators are
 * MethodHandleImpl's adapters. The caller-sensitive lookup() is resolved where it is called: the Java forms'
 * analyzer writes MethodHandles.lookup() as jdk.internal.jrt.Invokers.lookup(C.class), whose access is
 * registered below; lookup() itself is reached only by reflection (its caller's by the stack, Invokers.programCaller;
 * the public lookup when the caller is not the program's code) and by a method handle, which findStatic and unreflect
 * bind to the lookup class that found it (jvm-resources-1224), as MethodHandleImpl.bindCaller.
 * VarHandles (JB4, J2G-SPEC section 8.5, "As built: JB4"): findVarHandle, findStaticVarHandle, unreflectVarHandle,
 * arrayElementVarHandle, byteArrayViewVarHandle, byteBufferViewVarHandle, the invokers and VarHandle's combinators
 * (filterValue and its kin) make jrt's handles (VarHandleImpl); j2g still compiles a class's constant handles statically.
 * The loops, tableSwitch and dropArgumentsToMatch (JB4) are jdk26u's checks over one adapter each.
 * Not in the Go build: class definition by defineHiddenClass, classData (defineClass defines through arbace.lang.Bytecode
 * since java-bytecode-1122: doc/classes/BYTECODE-SURVEY.md).
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.invoke;

import java.lang.reflect.Array;
import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.Member;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;
import java.nio.ByteOrder;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.Iterator;
import java.util.List;
import java.util.Objects;

import jdk.internal.jrt.Invokers;
import sun.invoke.util.VerifyAccess;

import static java.lang.invoke.MethodHandleImpl.adapter;
import static java.lang.invoke.MethodHandleImpl.convert;
import static java.lang.invoke.MethodHandleNatives.Constants.*;
import static java.lang.invoke.MethodHandleStatics.*;

/** Static methods that operate on or return method handles. */
public class MethodHandles {

    private MethodHandles() { }  // do not instantiate

    static {
        Invokers.setAccess(new Invokers.Access() {
            @Override
            public Lookup lookup(Class<?> caller) {
                return new Lookup(caller);
            }
            @Override
            public Object invokeExact(MethodHandle mh, MethodType site, Object[] args) throws Throwable {
                return Objects.requireNonNull(mh).invokeExactFrom(site, args);
            }
            @Override
            public MethodHandle handle(MethodType type, jdk.internal.jrt.Invokers.Body body) {
                MethodHandleImpl.checkType(Objects.requireNonNull(type));
                Objects.requireNonNull(body);
                return adapter(type, body::apply);
            }
            @Override
            public Object invoke(MethodHandle mh, MethodType site, Object[] args) throws Throwable {
                return Objects.requireNonNull(mh).invokeFrom(site, args);
            }
        });
    }

    /**
     * Returns a lookup object with full capabilities to emulate all supported bytecode behaviors of the
     * caller. jrt: a call of it in Java forms is the caller's (jdk.internal.jrt.Invokers.lookup); reached
     * by reflection its caller is the program's class that made the reflective call, or, that not known, the
     * answer is the public lookup.
     */
    public static Lookup lookup() {
        Class<?> caller = Invokers.programCaller();
        return caller == null ? Lookup.PUBLIC_LOOKUP : new Lookup(caller);
    }

    /** Returns a lookup object which is trusted minimally. */
    public static Lookup publicLookup() {
        return Lookup.PUBLIC_LOOKUP;
    }

    /** Returns a lookup object on a target class to emulate all supported bytecode behaviors, including private access. */
    public static Lookup privateLookupIn(Class<?> targetClass, Lookup caller) throws IllegalAccessException {
        Objects.requireNonNull(targetClass);
        Objects.requireNonNull(caller);
        if (targetClass.isPrimitive())
            throw new IllegalArgumentException(targetClass + " is a primitive class");
        if (targetClass.isArray())
            throw new IllegalArgumentException(targetClass + " is an array class");
        if (!caller.hasFullPrivilegeAccess())
            throw new IllegalAccessException("caller does not have PRIVATE and MODULE lookup mode");
        // the Go build: no module boundary (every package is open to every module)
        return new Lookup(targetClass, null, Lookup.FULL_POWER_MODES & ~Lookup.ORIGINAL);
    }

    /** Performs an unchecked "crack" of a direct method handle. */
    public static <T extends Member> T reflectAs(Class<T> expected, MethodHandle target) {
        Objects.requireNonNull(expected);
        if (!(target instanceof DirectMethodHandle d))
            throw newIllegalArgumentException("not a direct method handle");
        return expected.cast(d.member);
    }

    /** A lookup object is a factory for creating method handles, when the creation requires access checking. */
    public static final class Lookup {
        private final Class<?> lookupClass;
        private final Class<?> prevLookupClass;
        private final int allowedModes;

        /** A single-bit mask representing {@code public} access. */
        public static final int PUBLIC = Modifier.PUBLIC;
        /** A single-bit mask representing {@code private} access. */
        public static final int PRIVATE = Modifier.PRIVATE;
        /** A single-bit mask representing {@code protected} access. */
        public static final int PROTECTED = Modifier.PROTECTED;
        /** A single-bit mask representing {@code package} access (default access). */
        public static final int PACKAGE = Modifier.STATIC;
        /** A single-bit mask representing {@code module} access. */
        public static final int MODULE = PACKAGE << 1;
        /** A single-bit mask representing {@code unconditional} access. */
        public static final int UNCONDITIONAL = PACKAGE << 2;
        /** A single-bit mask representing {@code original} access. */
        public static final int ORIGINAL = PACKAGE << 3;

        private static final int ALL_MODES = (PUBLIC | PRIVATE | PROTECTED | PACKAGE | MODULE | UNCONDITIONAL | ORIGINAL);
        static final int FULL_POWER_MODES = (ALL_MODES & ~UNCONDITIONAL);   // with original access
        private static final int TRUSTED   = -1;

        static final Lookup IMPL_LOOKUP = new Lookup(Object.class, null, TRUSTED);
        static final Lookup PUBLIC_LOOKUP = new Lookup(Object.class, null, UNCONDITIONAL);

        /** Tells which class is performing the lookup. */
        public Class<?> lookupClass() {
            return lookupClass;
        }

        /** Reports a lookup class in another module that this lookup object was previously teleported from, or null. */
        public Class<?> previousLookupClass() {
            return prevLookupClass;
        }

        /** Tells which access-protection classes of members this lookup object can produce. */
        public int lookupModes() {
            return allowedModes & ALL_MODES;
        }

        /** Embody the current class (the lookupClass) as a lookup class for method handle creation. */
        Lookup(Class<?> lookupClass) {
            this(lookupClass, null, FULL_POWER_MODES);
        }

        private Lookup(Class<?> lookupClass, Class<?> prevLookupClass, int allowedModes) {
            this.lookupClass = lookupClass;
            this.prevLookupClass = prevLookupClass;
            this.allowedModes = allowedModes;
        }

        private static Lookup newLookup(Class<?> lookupClass, Class<?> prevLookupClass, int allowedModes) {
            return new Lookup(lookupClass, prevLookupClass, allowedModes);
        }

        /** Creates a lookup on the specified new lookup class (jdk26u's rules). */
        public Lookup in(Class<?> requestedLookupClass) {
            Objects.requireNonNull(requestedLookupClass);
            if (requestedLookupClass.isPrimitive())
                throw new IllegalArgumentException(requestedLookupClass + " is a primitive class");
            if (requestedLookupClass.isArray())
                throw new IllegalArgumentException(requestedLookupClass + " is an array class");

            if (allowedModes == TRUSTED)  // IMPL_LOOKUP can make any lookup at all
                return new Lookup(requestedLookupClass, null, FULL_POWER_MODES);
            if (requestedLookupClass == this.lookupClass)
                return this;  // keep same capabilities
            int newModes = (allowedModes & FULL_POWER_MODES) & ~ORIGINAL;
            Class<?> plc = this.previousLookupClass();
            if ((this.allowedModes & UNCONDITIONAL) != 0) {
                newModes = UNCONDITIONAL;
            }
            // the Go build: one module (no teleporting between modules)
            if ((newModes & PACKAGE) != 0
                && !VerifyAccess.isSamePackage(this.lookupClass, requestedLookupClass)) {
                newModes &= ~(PACKAGE|PRIVATE|PROTECTED);
            }
            // Allow nestmate lookups to be created without special privilege:
            if ((newModes & PRIVATE) != 0
                    && !VerifyAccess.isSamePackageMember(this.lookupClass, requestedLookupClass)) {
                newModes &= ~(PRIVATE|PROTECTED);
            }
            if ((newModes & (PUBLIC|UNCONDITIONAL)) != 0
                && !VerifyAccess.isClassAccessible(requestedLookupClass, this.lookupClass, this.prevLookupClass, allowedModes)) {
                // The requested class it not accessible from the lookup class.
                // No permissions.
                newModes = 0;
            }
            return newLookup(requestedLookupClass, plc, newModes);
        }

        /** Creates a lookup on the same lookup class which loses the given mode (jdk26u's rules). */
        public Lookup dropLookupMode(int modeToDrop) {
            int oldModes = lookupModes();
            int newModes = oldModes & ~(modeToDrop | PROTECTED | ORIGINAL);
            switch (modeToDrop) {
                case PUBLIC: newModes &= ~(FULL_POWER_MODES); break;
                case MODULE: newModes &= ~(PACKAGE | PRIVATE); break;
                case PACKAGE: newModes &= ~(PRIVATE); break;
                case PROTECTED:
                case PRIVATE:
                case ORIGINAL:
                case UNCONDITIONAL: break;
                default: throw new IllegalArgumentException(modeToDrop + " is not a valid mode to drop");
            }
            if (newModes == oldModes) return this;  // return self if no change
            return newLookup(lookupClass(), previousLookupClass(), newModes);
        }

        /** Displays the name of the class from which lookups are to be made, with its modes (jdk26u's). */
        @Override
        public String toString() {
            String cname = lookupClass.getName();
            if (prevLookupClass != null)
                cname += "/" + prevLookupClass.getName();
            switch (allowedModes) {
            case 0:  // no privileges
                return cname + "/noaccess";
            case UNCONDITIONAL:
                return cname + "/publicLookup";
            case PUBLIC:
                return cname + "/public";
            case PUBLIC|MODULE:
                return cname + "/module";
            case PUBLIC|PACKAGE:
            case PUBLIC|MODULE|PACKAGE:
                return cname + "/package";
            case PUBLIC|PACKAGE|PRIVATE:
            case PUBLIC|MODULE|PACKAGE|PRIVATE:
                    return cname + "/private";
            case PUBLIC|PACKAGE|PRIVATE|PROTECTED:
            case PUBLIC|MODULE|PACKAGE|PRIVATE|PROTECTED:
            case FULL_POWER_MODES:
                    return cname;
            case TRUSTED:
                return "/trusted";  // internal only; not exported
            default:  // Should not happen, but it's a bitfield...
                cname = cname + "/" + Integer.toHexString(allowedModes);
                assert(false) : cname;
                return cname;
            }
        }

        /** Returns true if this lookup has PRIVATE and MODULE access. */
        public boolean hasFullPrivilegeAccess() {
            return (allowedModes & (PRIVATE|MODULE)) == (PRIVATE|MODULE);
        }

        /** @deprecated jdk26u's: hasFullPrivilegeAccess. */
        @Deprecated(since="14")
        public boolean hasPrivateAccess() {
            return hasFullPrivilegeAccess();
        }

        // -----------------------------------------------------------------------------------
        // resolution (JVMS 5.4.3), over the declared members by reflection

        private static String typeString(MethodType t) {
            return t.toString();
        }

        private static NoSuchMethodException noSuchMethod(Class<?> refc, String name, MethodType type, byte kind) {
            return new NoSuchMethodException("no such method: " + refc.getName() + "." + name + typeString(type)
                                             + "/" + MethodHandleNatives.refKindName(kind));
        }

        private static NoSuchMethodException noSuchConstructor(Class<?> refc, MethodType type) {
            return new NoSuchMethodException("no such constructor: " + refc.getName() + ".<init>" + typeString(type)
                                             + "/newInvokeSpecial");
        }

        private static NoSuchFieldException noSuchField(Class<?> refc, String name, Class<?> type, byte kind) {
            return new NoSuchFieldException("no such field: " + refc.getName() + "." + name + "/" + type.getName()
                                            + "/" + MethodHandleNatives.refKindName(kind));
        }

        private IllegalAccessException accessException(String message, Member m, byte kind) {
            String what = (m instanceof Field f)
                ? f.getDeclaringClass().getName() + "." + f.getName() + "/" + f.getType().getName()
                : m.getDeclaringClass().getName() + "." + m.getName()
                  + typeString(memberType(m)) ;
            return new IllegalAccessException(message + ": " + what + "/" + MethodHandleNatives.refKindName(kind)
                                              + ", from " + this);
        }

        private static Method declaredMethod(Class<?> c, String name, MethodType type) {
            Class<?>[] ps = type.ptypes();
            Method found = null;
            for (Method m : c.getDeclaredMethods()) {
                if (m.getName().equals(name) && m.getReturnType() == type.returnType()
                        && Arrays.equals(m.getParameterTypes(), ps)) {
                    // a bridge loses to the method it bridges to, if both match (they cannot: their return types differ)
                    if (found == null || found.isBridge()) found = m;
                }
            }
            return found;
        }

        /** JVMS 5.4.3.3 and 5.4.3.4: the method name type of refc, or null. */
        static Method resolveMethod(Class<?> refc, String name, MethodType type) {
            for (Class<?> c = refc; c != null; c = c.getSuperclass()) {
                Method m = declaredMethod(c, name, type);
                if (m != null) return m;
            }
            // the superinterfaces, nearest first; a static or private interface method is not inherited
            ArrayDeque<Class<?>> todo = new ArrayDeque<>();
            HashSet<Class<?>> seen = new HashSet<>();
            for (Class<?> c = refc; c != null; c = c.getSuperclass()) todo.addAll(Arrays.asList(c.getInterfaces()));
            while (!todo.isEmpty()) {
                Class<?> i = todo.poll();
                if (!seen.add(i)) continue;
                Method m = declaredMethod(i, name, type);
                if (m != null && (i == refc || !Modifier.isStatic(m.getModifiers()) && !Modifier.isPrivate(m.getModifiers())))
                    return m;
                todo.addAll(Arrays.asList(i.getInterfaces()));
            }
            if (refc.isInterface()) {
                Method m = declaredMethod(Object.class, name, type);
                if (m != null && Modifier.isPublic(m.getModifiers())) return m;
            }
            return null;
        }

        /** JVMS 5.4.3.2: the field name of type of refc, or null. */
        static Field resolveField(Class<?> refc, String name, Class<?> type) {
            for (Field f : refc.getDeclaredFields()) {
                if (f.getName().equals(name) && f.getType() == type) return f;
            }
            for (Class<?> i : refc.getInterfaces()) {
                Field f = resolveField(i, name, type);
                if (f != null) return f;
            }
            Class<?> s = refc.getSuperclass();
            return (s == null) ? null : resolveField(s, name, type);
        }

        static MethodType memberType(Member m) {
            if (m instanceof Method mm) return MethodType.methodType(mm.getReturnType(), mm.getParameterTypes());
            if (m instanceof Constructor<?> c) return MethodType.methodType(void.class, c.getParameterTypes());
            Field f = (Field) m;
            return MethodType.methodType(f.getType());
        }

        // -----------------------------------------------------------------------------------
        // access checks (jdk26u's checkAccess, over VerifyAccess)

        private void checkSymbolicClass(Class<?> refc) throws IllegalAccessException {
            Objects.requireNonNull(refc);
            if (allowedModes == TRUSTED) return;
            if (!VerifyAccess.isClassAccessible(refc, lookupClass, prevLookupClass, allowedModes))
                throw new IllegalAccessException("symbolic reference class is not accessible: class "
                                                 + refc.getName() + ", from " + this);
        }

        private void checkAccess(byte refKind, Class<?> refc, Member m) throws IllegalAccessException {
            if (allowedModes == TRUSTED) return;
            int mods = m.getModifiers();
            if (Modifier.isProtected(mods) && refKind == REF_newInvokeSpecial) {
                // cannot "new" a protected ctor in a different package
                if (!VerifyAccess.isSamePackage(m.getDeclaringClass(), lookupClass))
                    mods ^= Modifier.PROTECTED;
            }
            if (VerifyAccess.isMemberAccessible(refc, m.getDeclaringClass(), mods, lookupClass, prevLookupClass, allowedModes))
                return;
            String message;
            if (Modifier.isPrivate(mods)) message = "member is private";
            else if (Modifier.isProtected(mods)) message = "member is protected";
            else if (Modifier.isPublic(mods)) message = "class is not public";
            else message = "member is private to package";
            throw accessException(message, m, refKind);
        }

        private boolean restrictProtectedReceiver(Member m) {
            // The accessing class only has the right to use a protected member
            // on itself or a subclass.  Enforce that restriction, from JVMS 5.4.4, etc.
            int mods = m.getModifiers();
            if (!Modifier.isProtected(mods) || Modifier.isStatic(mods)
                || allowedModes == TRUSTED
                || m.getDeclaringClass() == lookupClass()
                || VerifyAccess.isSamePackage(m.getDeclaringClass(), lookupClass()))
                return false;
            return true;
        }

        private MethodHandle restrictReceiver(DirectMethodHandle mh, Member m, byte kind) throws IllegalAccessException {
            Class<?> caller = lookupClass();
            if (!m.getDeclaringClass().isAssignableFrom(caller))
                throw accessException("caller class must be a subclass below the method", m, kind);
            MethodType rawType = mh.type();
            if (caller.isAssignableFrom(rawType.parameterType(0))) return mh; // no need to restrict; already narrow
            return mh.withType(rawType.changeParameterType(0, caller));
        }

        // -----------------------------------------------------------------------------------
        // the factories

        /** Produces a method handle for a static method. */
        public MethodHandle findStatic(Class<?> refc, String name, MethodType type) throws NoSuchMethodException, IllegalAccessException {
            checkSymbolicClass(refc);
            Method m = resolveMethod(refc, Objects.requireNonNull(name), Objects.requireNonNull(type));
            if (m == null) throw noSuchMethod(refc, name, type, REF_invokeStatic);
            if (!Modifier.isStatic(m.getModifiers()))
                throw accessException("expected a static field or method", m, REF_invokeStatic);
            checkAccess(REF_invokeStatic, refc, m);
            return isLookup(m) ? boundLookup(type) : direct(type, REF_invokeStatic, m);
        }

        /** Is m MethodHandles.lookup(), the caller-sensitive method whose caller a handle binds? */
        private static boolean isLookup(Method m) {
            return m.getDeclaringClass() == MethodHandles.class && m.getName().equals("lookup") && m.getParameterCount() == 0;
        }

        /** The handle of MethodHandles.lookup() this lookup makes: its lookup class is the caller (findBoundCallerLookup, bindCaller). */
        private MethodHandle boundLookup(MethodType type) throws IllegalAccessException {
            if ((lookupModes() & ORIGINAL) == 0)
                throw new IllegalAccessException("Attempt to lookup caller-sensitive method using restricted lookup object");
            Class<?> caller = lookupClass;
            return adapter(type, args -> new Lookup(caller));
        }

        private static MethodHandle direct(MethodType type, byte kind, Method m) {
            MethodHandle mh = new DirectMethodHandle(type, kind, m.getDeclaringClass(), m.getName(), memberType(m), m);
            return m.isVarArgs() ? mh.asVarargsCollector(type.lastParameterType()) : mh;
        }

        /** Produces a method handle for a virtual method. */
        public MethodHandle findVirtual(Class<?> refc, String name, MethodType type) throws NoSuchMethodException, IllegalAccessException {
            checkSymbolicClass(refc);
            Objects.requireNonNull(name);
            Objects.requireNonNull(type);
            if (refc == MethodHandle.class) {
                // the invokers of the signature polymorphic methods (findVirtualForMH)
                if ("invoke".equals(name)) return invoker(type);
                if ("invokeExact".equals(name)) return exactInvoker(type);
            }
            byte kind = refc.isInterface() ? REF_invokeInterface : REF_invokeVirtual;
            Method m = resolveMethod(refc, name, type);
            if (m == null) throw noSuchMethod(refc, name, type, kind);
            if (Modifier.isStatic(m.getModifiers()))
                throw accessException("expected a non-static field or method", m, kind);
            checkAccess(kind, refc, m);
            // a private method of a nestmate is invoked non-virtually (jdk26u: invokeSpecial, revealed as
            // invokeVirtual or invokeInterface)
            DirectMethodHandle mh = new DirectMethodHandle(type.insertParameterTypes(0, refc), kind,
                                                           m.getDeclaringClass(), m.getName(), memberType(m), m);
            MethodHandle h = restrictProtectedReceiver(m) ? restrictReceiver(mh, m, kind) : mh;
            return m.isVarArgs() ? h.asVarargsCollector(type.lastParameterType()) : h;
        }

        /** Produces a method handle which creates an object and initializes it, using the constructor of the specified type. */
        public MethodHandle findConstructor(Class<?> refc, MethodType type) throws NoSuchMethodException, IllegalAccessException {
            if (refc.isArray()) {
                throw new NoSuchMethodException("no constructor for array class: " + refc.getName());
            }
            checkSymbolicClass(refc);
            if (type.returnType() != void.class) throw noSuchConstructor(refc, type);
            Constructor<?> found = null;
            for (Constructor<?> c : refc.getDeclaredConstructors()) {
                if (Arrays.equals(c.getParameterTypes(), type.ptypes())) found = c;
            }
            if (found == null || Modifier.isAbstract(refc.getModifiers()) || refc.isInterface())
                throw noSuchConstructor(refc, type);
            checkAccess(REF_newInvokeSpecial, refc, found);
            return constructor(refc, type, found);
        }

        private static MethodHandle constructor(Class<?> refc, MethodType type, Constructor<?> c) {
            MethodHandle mh = new DirectMethodHandle(type.changeReturnType(refc), REF_newInvokeSpecial, refc,
                                                     "<init>", memberType(c), c);
            return c.isVarArgs() ? mh.asVarargsCollector(type.lastParameterType()) : mh;
        }

        /** Looks up a class by name from the lookup context defined by this Lookup object. */
        public Class<?> findClass(String targetName) throws ClassNotFoundException, IllegalAccessException {
            Class<?> targetClass = Class.forName(targetName, false, lookupClass.getClassLoader());
            return accessClass(targetClass);
        }

        /** Ensures that targetClass has been initialized. */
        public Class<?> ensureInitialized(Class<?> targetClass) throws IllegalAccessException {
            if (targetClass.isPrimitive())
                throw new IllegalArgumentException(targetClass + " is a primitive class");
            if (targetClass.isArray())
                throw new IllegalArgumentException(targetClass + " is an array class");
            if (!VerifyAccess.isClassAccessible(targetClass, lookupClass, prevLookupClass, allowedModes)) {
                throw new IllegalAccessException("class is not accessible: " + targetClass.getName() + ", from " + this);
            }
            try {
                Class.forName(targetClass.getName(), true, targetClass.getClassLoader());
            } catch (ClassNotFoundException e) {
                throw new InternalError(e);
            }
            return targetClass;
        }

        /** Determines if a class can be accessed from the lookup context defined by this Lookup object. */
        public Class<?> accessClass(Class<?> targetClass) throws IllegalAccessException {
            Class<?> c = targetClass;
            while (c.isArray()) c = c.getComponentType();
            if (!c.isPrimitive() && allowedModes != TRUSTED
                    && !VerifyAccess.isClassAccessible(c, lookupClass, prevLookupClass, allowedModes)) {
                throw new IllegalAccessException("access violation: " + targetClass + ", from " + this);
            }
            return targetClass;
        }

        /** Produces an early-bound method handle for a virtual method, as if called from an invokespecial in specialCaller. */
        public MethodHandle findSpecial(Class<?> refc, String name, MethodType type,
                                        Class<?> specialCaller) throws NoSuchMethodException, IllegalAccessException {
            checkSpecialCaller(specialCaller, refc);
            checkSymbolicClass(refc);
            Method m = resolveMethod(refc, Objects.requireNonNull(name), Objects.requireNonNull(type));
            if (m == null) throw noSuchMethod(refc, name, type, REF_invokeSpecial);
            if (Modifier.isStatic(m.getModifiers()))
                throw accessException("expected a non-static field or method", m, REF_invokeSpecial);
            checkAccess(REF_invokeSpecial, refc, m);
            checkSpecialReceiver(m, specialCaller);
            return special(type, m, specialCaller);
        }

        /** jdk26u's restrictReceiver for invokeSpecial: the method's class a supertype of the special caller. */
        private void checkSpecialReceiver(Method m, Class<?> specialCaller) throws IllegalAccessException {
            if (allowedModes == TRUSTED) return;
            if (!m.getDeclaringClass().isAssignableFrom(specialCaller))
                throw accessException("caller class must be a subclass below the method", m, REF_invokeSpecial);
        }

        private static MethodHandle special(MethodType type, Method m, Class<?> specialCaller) {
            MethodHandle mh = new DirectMethodHandle(type.insertParameterTypes(0, specialCaller), REF_invokeSpecial,
                                                     m.getDeclaringClass(), m.getName(), memberType(m), m);
            return m.isVarArgs() ? mh.asVarargsCollector(type.lastParameterType()) : mh;
        }

        private void checkSpecialCaller(Class<?> specialCaller, Class<?> refc) throws IllegalAccessException {
            if (allowedModes == TRUSTED)  return;
            if ((refc != null && refc.isInterface()) ? !refc.isAssignableFrom(specialCaller) : false)
                throw new IllegalAccessException("no private access for invokespecial: " + specialCaller.getName() + ", from " + this);
            if (!hasFullPrivilegeAccess()
                || (specialCaller != lookupClass()
                       // ensure non-abstract methods in superinterfaces can be special-invoked
                    && !(refc != null && refc.isInterface() && refc.isAssignableFrom(specialCaller))))
                throw new IllegalAccessException("no private access for invokespecial: " + specialCaller.getName() + ", from " + this);
        }

        private MethodHandle fieldHandle(Class<?> refc, String name, Class<?> type, byte kind)
                throws NoSuchFieldException, IllegalAccessException {
            checkSymbolicClass(refc);
            Field f = resolveField(refc, Objects.requireNonNull(name), Objects.requireNonNull(type));
            if (f == null) throw noSuchField(refc, name, type, kind);
            return fieldHandle(refc, f, kind, true);
        }

        private MethodHandle fieldHandle(Class<?> refc, Field f, byte kind, boolean check) throws IllegalAccessException {
            boolean isStatic = Modifier.isStatic(f.getModifiers());
            boolean wantStatic = (kind == REF_getStatic || kind == REF_putStatic);
            if (isStatic != wantStatic)
                throw accessException(isStatic ? "expected a non-static field or method" : "expected a static field or method", f, kind);
            if (check) checkAccess(kind, refc, f);
            if ((kind == REF_putField || kind == REF_putStatic) && Modifier.isFinal(f.getModifiers()))
                throw accessException("member is final", f, kind);
            Class<?> t = f.getType();
            MethodType mt = switch (kind) {
                case REF_getField -> MethodType.methodType(t, refc);
                case REF_getStatic -> MethodType.methodType(t);
                case REF_putField -> MethodType.methodType(void.class, refc, t);
                default -> MethodType.methodType(void.class, t);
            };
            // MethodHandleInfo's type of a field: ()T for a getter, (T)void for a setter
            MethodType info = (kind == REF_getField || kind == REF_getStatic) ? MethodType.methodType(t)
                                                                           : MethodType.methodType(void.class, t);
            DirectMethodHandle mh = new DirectMethodHandle(mt, kind, f.getDeclaringClass(), f.getName(), info, f);
            if (!isStatic && restrictProtectedReceiver(f)) return restrictReceiver(mh, f, kind);
            return mh;
        }

        /** Produces an early-bound method handle for a non-static method: findVirtual on the receiver's class, bound to it. */
        public MethodHandle bind(Object receiver, String name, MethodType type) throws NoSuchMethodException, IllegalAccessException {
            Class<? extends Object> refc = receiver.getClass(); // may get NPE
            MethodHandle mh = findVirtual(refc, name, type);
            boolean varargs = mh.isVarargsCollector();
            MethodHandle fixed = mh.asFixedArity();
            if (!fixed.type().parameterType(0).isAssignableFrom(receiver.getClass())) {
                throw new IllegalAccessException("The restricted defining class " +
                                                 fixed.type().parameterType(0).getName() +
                                                 " is not assignable from receiver class " +
                                                 receiver.getClass().getName());
            }
            MethodHandle bound = fixed.bindTo(receiver);
            return varargs ? bound.asVarargsCollector(type.lastParameterType()) : bound;
        }

        /** Produces a method handle giving read access to a non-static field. */
        public MethodHandle findGetter(Class<?> refc, String name, Class<?> type) throws NoSuchFieldException, IllegalAccessException {
            return fieldHandle(refc, name, type, REF_getField);
        }

        /** Produces a method handle giving write access to a non-static field. */
        public MethodHandle findSetter(Class<?> refc, String name, Class<?> type) throws NoSuchFieldException, IllegalAccessException {
            return fieldHandle(refc, name, type, REF_putField);
        }

        /** Produces a method handle giving read access to a static field. */
        public MethodHandle findStaticGetter(Class<?> refc, String name, Class<?> type) throws NoSuchFieldException, IllegalAccessException {
            return fieldHandle(refc, name, type, REF_getStatic);
        }

        /** Produces a method handle giving write access to a static field. */
        public MethodHandle findStaticSetter(Class<?> refc, String name, Class<?> type) throws NoSuchFieldException, IllegalAccessException {
            return fieldHandle(refc, name, type, REF_putStatic);
        }

        /** Produces a VarHandle giving access to a non-static field name of type type declared in a class of type recv. */
        public VarHandle findVarHandle(Class<?> recv, String name, Class<?> type) throws NoSuchFieldException, IllegalAccessException {
            return varHandle(recv, name, type, false);
        }

        /** Produces a VarHandle giving access to a static field name of type type declared in a class of type decl. */
        public VarHandle findStaticVarHandle(Class<?> decl, String name, Class<?> type) throws NoSuchFieldException, IllegalAccessException {
            return varHandle(decl, name, type, true);
        }

        /**
         * Produces a VarHandle giving access to a reflected field f. Access checking is performed immediately on behalf of
         * the lookup class, regardless of the value of the field's accessible flag (jdk26u's).
         */
        public VarHandle unreflectVarHandle(Field f) throws IllegalAccessException {
            return varHandle(f.getDeclaringClass(), f, Modifier.isStatic(f.getModifiers()));
        }

        /** JB4: the field resolved as findGetter resolves it, then varHandle below. */
        private VarHandle varHandle(Class<?> refc, String name, Class<?> type, boolean wantStatic)
                throws NoSuchFieldException, IllegalAccessException {
            checkSymbolicClass(refc);
            Field f = resolveField(refc, Objects.requireNonNull(name), Objects.requireNonNull(type));
            if (f == null) throw noSuchField(refc, name, type, wantStatic ? REF_getStatic : REF_getField);
            return varHandle(refc, f, wantStatic);
        }

        /**
         * JB4 (jdk26u's getFieldVarHandleCommon): the getter's access checked, the setter's too unless the field is final
         * (a handle of a final field is read-only), a protected field's receiver narrowed to the lookup class.
         */
        private VarHandle varHandle(Class<?> refc, Field f, boolean wantStatic) throws IllegalAccessException {
            byte getKind = wantStatic ? REF_getStatic : REF_getField;
            byte putKind = wantStatic ? REF_putStatic : REF_putField;
            boolean isStatic = Modifier.isStatic(f.getModifiers());
            if (isStatic != wantStatic)
                throw accessException(isStatic ? "expected a non-static field or method" : "expected a static field or method", f, getKind);
            checkAccess(getKind, refc, f);
            boolean isFinal = Modifier.isFinal(f.getModifiers());
            if (!isFinal) checkAccess(putKind, refc, f);
            if (isStatic) return VarHandleImpl.staticField(f, isFinal);
            if (restrictProtectedReceiver(f)) {
                if (!f.getDeclaringClass().isAssignableFrom(lookupClass()))
                    throw accessException("caller class must be a subclass below the method", f, getKind);
                refc = lookupClass();
            }
            return VarHandleImpl.field(refc, f, isFinal);
        }

        /**
         * jdk26u's Lookup.defineClass (java-bytecode-1122, doc/classes/BYTECODE-SURVEY.md): the class of the bytes, in the
         * lookup class's package, defined by its loader (arbace.lang.Bytecode.define, by reflection: the Java forms' class-file
         * loader of the program, which the JDK's world cannot name);
         * IllegalAccessException without PACKAGE access, IllegalArgumentException for another package or bytes that are
         * no class file (jdk26u's ClassFile.of().parse failing), as jdk26u's ClassDefiner.
         */
        public Class<?> defineClass(byte[] bytes) throws IllegalAccessException {
            Objects.requireNonNull(bytes);
            if ((lookupModes() & PACKAGE) == 0)
                throw new IllegalAccessException("Lookup does not have PACKAGE access");
            String name = classFileName(bytes).replace('/', '.');
            int i = name.lastIndexOf('.');
            String pn = i < 0 ? "" : name.substring(0, i);
            if (!pn.equals(lookupClass.getPackageName()))
                throw new IllegalArgumentException(name + " not in same package as lookup class");
            try {
                Method define = Class.forName("arbace.lang.Bytecode").getMethod("define", ClassLoader.class, String.class,
                    byte[].class, int.class, int.class, Object.class);
                return (Class<?>) define.invoke(null, lookupClass.getClassLoader(), name, bytes, 0, bytes.length, null);
            } catch (java.lang.reflect.InvocationTargetException e) {
                Throwable t = e.getCause();
                if (t instanceof RuntimeException r) throw r;
                if (t instanceof Error r) throw r;
                throw new IllegalStateException(t);
            } catch (ReflectiveOperationException e) {
                throw new UnsupportedOperationException("Lookup.defineClass: this program has no class-file loader (arbace.lang.Bytecode)", e);
            }
        }

        /** The internal name of a class file's this_class (JVMS 4.1, 4.4), IllegalArgumentException when it has none. */
        private static String classFileName(byte[] b) {
            try {
                java.nio.ByteBuffer buf = java.nio.ByteBuffer.wrap(b);
                if (buf.getInt() != 0xCAFEBABE)
                    throw new IllegalArgumentException("Bad magic number");
                buf.getShort();
                buf.getShort();
                int n = buf.getShort() & 0xFFFF;
                int[] offsets = new int[n];
                int[] classes = new int[n];
                for (int k = 1; k < n; k++) {
                    int tag = buf.get() & 0xFF;
                    offsets[k] = buf.position();
                    switch (tag) {
                        case 1 -> buf.position(buf.position() + 2 + (buf.getShort(buf.position()) & 0xFFFF));
                        case 7 -> classes[k] = buf.getShort() & 0xFFFF;
                        case 8, 16, 19, 20 -> buf.getShort();
                        case 15 -> { buf.get(); buf.getShort(); }
                        case 3, 4, 9, 10, 11, 12, 17, 18 -> buf.getInt();
                        case 5, 6 -> { buf.getLong(); k++; }
                        default -> throw new IllegalArgumentException("Bad constant pool tag " + tag);
                    }
                }
                buf.getShort();
                int ti = buf.getShort() & 0xFFFF;
                if (ti <= 0 || ti >= n || classes[ti] <= 0 || classes[ti] >= n)
                    throw new IllegalArgumentException("Bad this_class index " + ti);
                int at = offsets[classes[ti]];
                int len = buf.getShort(at) & 0xFFFF;
                return new String(b, at + 2, len, java.nio.charset.StandardCharsets.UTF_8);
            } catch (java.nio.BufferUnderflowException | IndexOutOfBoundsException e) {
                throw new IllegalArgumentException("Truncated class file", e);
            }
        }

        /** Produces a method handle for a reflected method (jdk26u's reference kinds; an accessible one unchecked). */
        public MethodHandle unreflect(Method m) throws IllegalAccessException {
            if (m.getDeclaringClass() == MethodHandle.class) {
                MethodType t = memberType(m);
                if (m.getName().equals("invoke")) return invoker(t).asVarargsCollector(Object[].class);
                if (m.getName().equals("invokeExact")) return exactInvoker(t).asVarargsCollector(Object[].class);
            }
            int mods = m.getModifiers();
            Class<?> refc = m.getDeclaringClass();
            byte kind = Modifier.isStatic(mods) ? REF_invokeStatic
                      : refc.isInterface() ? REF_invokeInterface : REF_invokeVirtual;
            if (!m.isAccessible()) {
                checkSymbolicClass(refc);
                checkAccess(kind, refc, m);
            }
            MethodType type = memberType(m);
            if (kind == REF_invokeStatic) return isLookup(m) ? boundLookup(type) : direct(type, kind, m);
            DirectMethodHandle mh = new DirectMethodHandle(type.insertParameterTypes(0, refc), kind, refc,
                                                           m.getName(), type, m);
            MethodHandle h = (!m.isAccessible() && restrictProtectedReceiver(m)) ? restrictReceiver(mh, m, kind) : mh;
            return m.isVarArgs() ? h.asVarargsCollector(type.lastParameterType()) : h;
        }

        /** Produces a method handle for a reflected method, bypassing an override check in the receiver. */
        public MethodHandle unreflectSpecial(Method m, Class<?> specialCaller) throws IllegalAccessException {
            checkSpecialCaller(specialCaller, m.getDeclaringClass());
            if (Modifier.isStatic(m.getModifiers()))
                throw accessException("expected a non-static field or method", m, REF_invokeSpecial);
            if (!m.isAccessible()) checkAccess(REF_invokeSpecial, m.getDeclaringClass(), m);
            checkSpecialReceiver(m, specialCaller);
            return special(memberType(m), m, specialCaller);
        }

        /** Produces a method handle for a reflected constructor. */
        public MethodHandle unreflectConstructor(Constructor<?> c) throws IllegalAccessException {
            Class<?> refc = c.getDeclaringClass();
            if (!c.isAccessible()) {
                checkSymbolicClass(refc);
                checkAccess(REF_newInvokeSpecial, refc, c);
            }
            return constructor(refc, memberType(c), c);
        }

        /** Produces a method handle giving read access to a reflected field. */
        public MethodHandle unreflectGetter(Field f) throws IllegalAccessException {
            byte kind = Modifier.isStatic(f.getModifiers()) ? REF_getStatic : REF_getField;
            if (!f.isAccessible()) checkSymbolicClass(f.getDeclaringClass());
            return fieldHandle(f.getDeclaringClass(), f, kind, !f.isAccessible());
        }

        /** Produces a method handle giving write access to a reflected field. */
        public MethodHandle unreflectSetter(Field f) throws IllegalAccessException {
            byte kind = Modifier.isStatic(f.getModifiers()) ? REF_putStatic : REF_putField;
            if (!f.isAccessible()) checkSymbolicClass(f.getDeclaringClass());
            return fieldHandle(f.getDeclaringClass(), f, kind, !f.isAccessible());
        }

        /** Cracks a direct method handle created by this lookup object or a similar one. */
        public MethodHandleInfo revealDirect(MethodHandle target) {
            MethodHandle t = target;
            if (t instanceof MethodHandleImpl.AsVarargsCollector v) t = v.asFixedArity();
            if (!(t instanceof DirectMethodHandle d))
                throw newIllegalArgumentException("not a direct method handle");
            byte kind = d.refKind;
            if (kind == REF_invokeSpecial && !hasFullPrivilegeAccess() && allowedModes != TRUSTED)
                throw newIllegalArgumentException("not a direct method handle");
            if (kind == REF_invokeVirtual && d.declaringClass.isInterface()) kind = REF_invokeInterface;
            return new Info(kind, d.declaringClass, d.name, d.memberType, d.member, d.varargs);
        }
    }

    /** jdk26u's InfoFromMemberName: a direct handle's symbolic reference. */
    static final class Info implements MethodHandleInfo {
        private final int kind;
        private final Class<?> declaringClass;
        private final String name;
        private final MethodType type;
        private final Member member;
        private final boolean varargs;

        Info(int kind, Class<?> declaringClass, String name, MethodType type, Member member, boolean varargs) {
            this.kind = kind;
            this.declaringClass = declaringClass;
            this.name = name;
            this.type = type;
            this.member = member;
            this.varargs = varargs;
        }

        @Override public Class<?> getDeclaringClass() { return declaringClass; }
        @Override public String getName() { return name; }
        @Override public MethodType getMethodType() { return type; }
        @Override public int getModifiers() {
            int m = member.getModifiers();
            return varargs ? (m | Modifier.TRANSIENT) : m;
        }
        @Override public int getReferenceKind() { return kind; }

        @Override
        public <T extends Member> T reflectAs(Class<T> expected, Lookup lookup) {
            return expected.cast(member);
        }

        @Override
        public String toString() {
            return MethodHandleInfo.toString(getReferenceKind(), getDeclaringClass(), getName(), getMethodType());
        }
    }

    // ---------------------------------------------------------------------------------------
    // invokers

    /** A method handle to invoke any method handle of type, as by invoke, its trailing arguments from an array. */
    public static MethodHandle spreadInvoker(MethodType type, int leadingArgCount) {
        if (leadingArgCount < 0 || leadingArgCount > type.parameterCount())
            throw newIllegalArgumentException("bad argument count", leadingArgCount);
        type = type.asSpreaderType(Object[].class, leadingArgCount, type.parameterCount() - leadingArgCount);
        return invoker(type).asSpreader(Object[].class, type.parameterCount() - leadingArgCount);
    }

    /** A method handle which invokes any method handle of type exactly: (MethodHandle, A...)R. */
    public static MethodHandle exactInvoker(MethodType type) {
        MethodType t = type.insertParameterTypes(0, MethodHandle.class);
        int n = type.parameterCount();
        return adapter(t, a -> {
            MethodHandle mh = (MethodHandle) Objects.requireNonNull(a[0]);
            return mh.invokeExactFrom(type, Arrays.copyOfRange(a, 1, n + 1));
        });
    }

    /** A method handle which invokes any method handle of type as by invoke: (MethodHandle, A...)R. */
    public static MethodHandle invoker(MethodType type) {
        MethodType t = type.insertParameterTypes(0, MethodHandle.class);
        int n = type.parameterCount();
        return adapter(t, a -> {
            MethodHandle mh = (MethodHandle) Objects.requireNonNull(a[0]);
            return mh.invokeFrom(type, Arrays.copyOfRange(a, 1, n + 1));
        });
    }

    // ---------------------------------------------------------------------------------------
    // arrays

    /** A method handle constructing arrays of arrayClass: (int)T[]. */
    public static MethodHandle arrayConstructor(Class<?> arrayClass) throws IllegalArgumentException {
        if (!arrayClass.isArray()) throw newIllegalArgumentException("not an array class: " + arrayClass.getName());
        Class<?> elem = arrayClass.getComponentType();
        return adapter(MethodType.methodType(arrayClass, int.class), a -> Array.newInstance(elem, (Integer) a[0]));
    }

    /** A method handle returning the length of an array of arrayClass: (T[])int. */
    public static MethodHandle arrayLength(Class<?> arrayClass) throws IllegalArgumentException {
        if (!arrayClass.isArray()) throw newIllegalArgumentException("not an array class: " + arrayClass.getName());
        return adapter(MethodType.methodType(int.class, arrayClass), a -> Array.getLength(Objects.requireNonNull(a[0])));
    }

    /** A method handle giving read access to elements of an array of arrayClass: (T[], int)T. */
    public static MethodHandle arrayElementGetter(Class<?> arrayClass) throws IllegalArgumentException {
        if (!arrayClass.isArray()) throw newIllegalArgumentException("not an array class: " + arrayClass.getName());
        return adapter(MethodType.methodType(arrayClass.getComponentType(), arrayClass, int.class),
                       a -> Array.get(Objects.requireNonNull(a[0]), (Integer) a[1]));
    }

    /** A method handle giving write access to elements of an array of arrayClass: (T[], int, T)void. */
    public static MethodHandle arrayElementSetter(Class<?> arrayClass) throws IllegalArgumentException {
        if (!arrayClass.isArray()) throw newIllegalArgumentException("not an array class: " + arrayClass.getName());
        return adapter(MethodType.methodType(void.class, arrayClass, int.class, arrayClass.getComponentType()),
                       a -> { Array.set(Objects.requireNonNull(a[0]), (Integer) a[1], a[2]); return null; });
    }

    /** Produces a VarHandle giving access to elements of an array of type arrayClass: coordinates (T[], int). */
    public static VarHandle arrayElementVarHandle(Class<?> arrayClass) throws IllegalArgumentException {
        return VarHandleImpl.array(arrayClass);
    }

    /** Produces a VarHandle giving access to elements of a byte[] array viewed as if it were a different primitive array type. */
    public static VarHandle byteArrayViewVarHandle(Class<?> viewArrayClass, ByteOrder byteOrder) throws IllegalArgumentException {
        Objects.requireNonNull(byteOrder);
        return VarHandleImpl.byteArrayView(viewArrayClass, byteOrder);
    }

    /** Produces a VarHandle giving access to elements of a ByteBuffer viewed as if it were an array of elements of a different primitive component type. */
    public static VarHandle byteBufferViewVarHandle(Class<?> viewArrayClass, ByteOrder byteOrder) throws IllegalArgumentException {
        Objects.requireNonNull(byteOrder);
        return VarHandleImpl.byteBufferView(viewArrayClass, byteOrder);
    }

    /** Produces a special invoker method handle which can be used to invoke an access mode method on any VarHandle whose associated access mode type is compatible with the given type: (VarHandle, type's parameters)R. */
    public static MethodHandle varHandleInvoker(VarHandle.AccessMode accessMode, MethodType type) {
        return VarHandle.invoker(accessMode, type, false);
    }

    /** Produces a special invoker method handle which can be used to invoke a signature-polymorphic access mode method on any VarHandle whose associated access mode type matches the given type exactly. */
    public static MethodHandle varHandleExactInvoker(VarHandle.AccessMode accessMode, MethodType type) {
        return VarHandle.invoker(accessMode, type, true);
    }

    // ---------------------------------------------------------------------------------------
    // the combinators

    private static RuntimeException misMatchedTypes(String what, Object t1, Object t2) {
        return newIllegalArgumentException(what + " must match: " + t1 + " != " + t2);
    }

    /** Produces a method handle which adapts the type of target to newType by pairwise explicit casts. */
    public static MethodHandle explicitCastArguments(MethodHandle target, MethodType newType) {
        MethodType oldType = target.type();
        if (oldType == newType || oldType.equals(newType)) return target;
        if (oldType.parameterCount() != newType.parameterCount())
            throw new WrongMethodTypeException("cannot explicitly cast " + target + " to " + newType);
        return MethodHandleImpl.makePairwiseConvert(target.asFixedArity(), newType, true);
    }

    /** Produces a method handle which adapts the calling sequence of target to newType by reordering the arguments. */
    public static MethodHandle permuteArguments(MethodHandle target, MethodType newType, int... reorder) {
        reorder = reorder.clone();  // get a private copy
        MethodType oldType = target.type();
        if (reorder.length != oldType.parameterCount())
            throw newIllegalArgumentException("bad reorder array: " + Arrays.toString(reorder));
        if (newType.returnType() != oldType.returnType())
            throw newIllegalArgumentException("return types do not match", oldType, newType);
        for (int j = 0; j < reorder.length; j++) {
            int i = reorder[j];
            if (i < 0 || i >= newType.parameterCount())
                throw newIllegalArgumentException("index is out of bounds for new type", i, newType);
            if (newType.parameterType(i) != oldType.parameterType(j))
                throw newIllegalArgumentException("parameter types do not match after reorder", oldType, newType);
        }
        int[] r = reorder;
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> {
            Object[] b = new Object[r.length];
            for (int j = 0; j < r.length; j++) b[j] = a[r[j]];
            return t.invokeImpl(b);
        });
    }

    /** Produces a method handle of the requested return type which returns the given constant value every time. */
    public static MethodHandle constant(Class<?> type, Object value) {
        if (Objects.requireNonNull(type) == void.class)
            throw newIllegalArgumentException("void type");
        Object v;
        if (type.isPrimitive()) {
            // jdk26u: Wrapper.convert, a widening of the value's own primitive
            Class<?> vp = MethodHandleImpl.unwrapped(Objects.requireNonNull(value).getClass());
            if (vp == null || vp == void.class) throw new ClassCastException("Cannot cast " + value.getClass().getName() + " to " + type.getName());
            v = convert(value, Object.class, type, false);
        } else {
            v = type.cast(value);
        }
        return adapter(MethodType.methodType(type), a -> v);
    }

    /** Produces a method handle which returns its sole argument when invoked. */
    public static MethodHandle identity(Class<?> type) {
        if (Objects.requireNonNull(type) == void.class)
            throw newIllegalArgumentException("void type");
        return adapter(MethodType.methodType(type, type), a -> a[0]);
    }

    /** Produces a constant method handle of the requested return type which returns the default value for that type. */
    public static MethodHandle zero(Class<?> type) {
        Objects.requireNonNull(type);
        Object z = MethodHandleImpl.zero(type);
        return adapter(MethodType.methodType(type), a -> z);
    }

    /** Produces a method handle of the requested type which ignores any arguments, does nothing, and returns a suitable default. */
    public static MethodHandle empty(MethodType type) {
        Objects.requireNonNull(type);
        Object z = MethodHandleImpl.zero(type.returnType());
        return adapter(type, a -> z);
    }

    /** Provides a target method handle with one or more bound arguments in advance of the method handle's invocation. */
    public static MethodHandle insertArguments(MethodHandle target, int pos, Object... values) {
        int insCount = values.length;
        MethodType oldType = target.type();
        int outargs = oldType.parameterCount();
        int inargs  = outargs - insCount;
        if (inargs < 0)
            throw newIllegalArgumentException("too many values to insert");
        if (pos < 0 || pos > inargs)
            throw newIllegalArgumentException("no argument type to append");
        Object[] vs = new Object[insCount];
        for (int i = 0; i < insCount; i++) {
            Class<?> ptype = oldType.parameterType(pos + i);
            Object value = values[i];
            if (ptype.isPrimitive()) {
                vs[i] = convert(Objects.requireNonNull(value), Object.class, ptype, false);
            } else {
                vs[i] = ptype.cast(value);
            }
        }
        return MethodHandleImpl.insert(target.asFixedArity(), pos, vs);
    }

    /** Produces a method handle which will discard some dummy arguments before calling target. */
    public static MethodHandle dropArguments(MethodHandle target, int pos, List<Class<?>> valueTypes) {
        return dropArguments(target, pos, valueTypes.toArray(new Class<?>[0]));
    }

    /** Produces a method handle which will discard some dummy arguments before calling target. */
    public static MethodHandle dropArguments(MethodHandle target, int pos, Class<?>... valueTypes) {
        MethodType oldType = target.type();  // get NPE
        int dropped = valueTypes.length;
        for (Class<?> c : valueTypes) {
            if (Objects.requireNonNull(c) == void.class)
                throw newIllegalArgumentException("parameter type cannot be void");
        }
        if (dropped == 0) return target;
        int outargs = oldType.parameterCount();
        int inargs  = outargs + dropped;
        if (pos < 0 || pos > outargs)
            throw newIllegalArgumentException("no argument type to remove"
                    + Arrays.asList(oldType, pos, valueTypes, inargs, outargs));
        MethodType newType = oldType.insertParameterTypes(pos, valueTypes);
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> {
            Object[] b = new Object[outargs];
            System.arraycopy(a, 0, b, 0, pos);
            System.arraycopy(a, pos + dropped, b, pos, outargs - pos);
            return t.invokeImpl(b);
        });
    }

    /** Drops the return value of the target handle (if any). */
    public static MethodHandle dropReturn(MethodHandle target) {
        Objects.requireNonNull(target);
        MethodType oldType = target.type();
        Class<?> oldReturnType = oldType.returnType();
        if (oldReturnType == void.class)
            return target;
        MethodType newType = oldType.changeReturnType(void.class);
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> { t.invokeImpl(a); return null; });
    }

    /** Adapts a target method handle by pre-processing one or more of its arguments, each with its own unary filter function. */
    public static MethodHandle filterArguments(MethodHandle target, int pos, MethodHandle... filters) {
        MethodType targetType = target.type();
        int maxPos = targetType.parameterCount();
        if (pos + filters.length > maxPos)
            throw newIllegalArgumentException("too many filters");
        MethodType newType = targetType;
        for (int i = 0; i < filters.length; i++) {
            MethodHandle f = filters[i];
            if (f == null) continue;
            MethodType ft = f.type();
            if (ft.parameterCount() != 1 || ft.returnType() != targetType.parameterType(pos + i))
                throw newIllegalArgumentException("target and filter types do not match", targetType, ft);
            newType = newType.changeParameterType(pos + i, ft.parameterType(0));
        }
        MethodHandle[] fs = filters.clone();
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> {
            Object[] b = MethodHandleImpl.copy(a);
            for (int i = 0; i < fs.length; i++) {
                if (fs[i] != null) b[pos + i] = fs[i].invokeImpl(new Object[] { a[pos + i] });
            }
            return t.invokeImpl(b);
        });
    }

    /** Adapts a target method handle by pre-processing a sub-sequence of its arguments with a filter. */
    public static MethodHandle collectArguments(MethodHandle target, int pos, MethodHandle filter) {
        MethodType targetType = target.type();
        MethodType filterType = filter.type();
        Class<?> rtype = filterType.returnType();
        int k = filterType.parameterCount();
        if (rtype == void.class) {
            if (pos < 0 || pos > targetType.parameterCount())
                throw newIllegalArgumentException("position is out of range for target", target, pos);
        } else if (pos < 0 || pos >= targetType.parameterCount() || targetType.parameterType(pos) != rtype) {
            throw newIllegalArgumentException("target and filter types do not match", targetType, filterType);
        }
        boolean voidF = (rtype == void.class);
        MethodType newType = voidF ? targetType.insertParameterTypes(pos, filterType.parameterArray())
                                   : targetType.dropParameterTypes(pos, pos + 1).insertParameterTypes(pos, filterType.parameterArray());
        int n = targetType.parameterCount();
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> {
            Object r = filter.invokeImpl(Arrays.copyOfRange(a, pos, pos + k));
            Object[] b = new Object[n];
            System.arraycopy(a, 0, b, 0, pos);
            int after = voidF ? pos : pos + 1;
            if (!voidF) b[pos] = r;
            System.arraycopy(a, pos + k, b, after, n - after);
            return t.invokeImpl(b);
        });
    }

    /** Adapts a target method handle by post-processing its return value (if any) with a filter. */
    public static MethodHandle filterReturnValue(MethodHandle target, MethodHandle filter) {
        MethodType targetType = target.type();
        MethodType filterType = filter.type();
        Class<?> rtype = targetType.returnType();
        int filterValues = filterType.parameterCount();
        if (filterValues == 0
                ? (rtype != void.class)
                : (rtype != filterType.parameterType(0) || filterValues != 1))
            throw newIllegalArgumentException("target and filter types do not match", targetType, filterType);
        MethodType newType = targetType.changeReturnType(filterType.returnType());
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> {
            Object r = t.invokeImpl(a);
            return filter.invokeImpl(filterValues == 0 ? new Object[0] : new Object[] { r });
        });
    }

    /** Adapts a target method handle by pre-processing some of its arguments, and then calling the target with the result. */
    public static MethodHandle foldArguments(MethodHandle target, MethodHandle combiner) {
        return foldArguments(target, 0, combiner);
    }

    /** Adapts a target method handle by pre-processing some of its arguments, starting at a given position. */
    public static MethodHandle foldArguments(MethodHandle target, int pos, MethodHandle combiner) {
        MethodType targetType  = target.type();
        MethodType combinerType = combiner.type();
        Class<?> rtype = combinerType.returnType();
        boolean voidC = (rtype == void.class);
        int foldVals = voidC ? 0 : 1;
        int afterInsertPos = pos + foldVals;
        int k = combinerType.parameterCount();
        boolean ok = (targetType.parameterCount() >= afterInsertPos + k);
        if (ok) {
            for (int i = 0; i < k; i++) {
                if (combinerType.parameterType(i) != targetType.parameterType(afterInsertPos + i)) { ok = false; break; }
            }
        }
        if (ok && !voidC && rtype != targetType.parameterType(pos))
            ok = false;
        if (!ok)
            throw misMatchedTypes("target and combiner types", targetType, combinerType);
        MethodType newType = voidC ? targetType : targetType.dropParameterTypes(pos, pos + 1);
        int n = targetType.parameterCount();
        MethodHandle t = target.asFixedArity();
        return adapter(newType, a -> {
            Object r = combiner.invokeImpl(Arrays.copyOfRange(a, pos, pos + k));
            if (voidC) return t.invokeImpl(a);
            Object[] b = new Object[n];
            System.arraycopy(a, 0, b, 0, pos);
            b[pos] = r;
            System.arraycopy(a, pos, b, pos + 1, a.length - pos);
            return t.invokeImpl(b);
        });
    }

    /** The first k of a's arguments, k of the handle's arity: a handle that ignores the trailing arguments. */
    private static Object[] prefix(Object[] a, int k) {
        return (k == a.length) ? a : Arrays.copyOf(a, k);
    }

    /** Do types' first k parameters (from skip) equal the target's? (dropArgumentsToMatch's precondition). */
    private static boolean prefixMatches(MethodType h, int skip, MethodType t) {
        int k = h.parameterCount() - skip;
        if (k < 0 || k > t.parameterCount()) return false;
        for (int i = 0; i < k; i++) if (h.parameterType(skip + i) != t.parameterType(i)) return false;
        return true;
    }

    /** Makes a method handle which adapts a target method handle, by guarding it with a test, a boolean-valued method handle. */
    public static MethodHandle guardWithTest(MethodHandle test,
                               MethodHandle target,
                               MethodHandle fallback) {
        MethodType gtype = test.type();
        MethodType ttype = target.type();
        MethodType ftype = fallback.type();
        if (!ttype.equals(ftype))
            throw misMatchedTypes("target and fallback types", ttype, ftype);
        if (gtype.returnType() != boolean.class)
            throw newIllegalArgumentException("guard type is not a predicate "+gtype);
        if (!prefixMatches(gtype, 0, ttype))
            throw misMatchedTypes("target and test types", ttype, gtype);
        int k = gtype.parameterCount();
        MethodHandle t = target.asFixedArity(), f = fallback.asFixedArity();
        return adapter(ttype, a -> (Boolean) test.invokeImpl(prefix(a, k)) ? t.invokeImpl(a) : f.invokeImpl(a));
    }

    /** Makes a method handle which adapts a target method handle, by running it inside an exception handler. */
    public static MethodHandle catchException(MethodHandle target,
                                Class<? extends Throwable> exType,
                                MethodHandle handler) {
        MethodType ttype = target.type();
        MethodType htype = handler.type();
        if (!Throwable.class.isAssignableFrom(exType))
            throw new ClassCastException(exType.getName());
        if (htype.parameterCount() < 1 ||
            !htype.parameterType(0).isAssignableFrom(exType))
            throw newIllegalArgumentException("handler does not accept exception type "+exType);
        if (htype.returnType() != ttype.returnType())
            throw misMatchedTypes("target and handler return types", ttype, htype);
        if (!prefixMatches(htype, 1, ttype))
            throw misMatchedTypes("target and handler types", ttype, htype);
        int k = htype.parameterCount() - 1;
        MethodHandle t = target.asFixedArity(), h = handler.asFixedArity();
        return adapter(ttype, a -> {
            try {
                return t.invokeImpl(a);
            } catch (Throwable e) {
                if (!exType.isInstance(e)) throw e;
                Object[] b = new Object[k + 1];
                b[0] = e;
                System.arraycopy(a, 0, b, 1, k);
                return h.invokeImpl(b);
            }
        });
    }

    /** Produces a method handle which will throw exceptions of the given exType. */
    public static MethodHandle throwException(Class<?> returnType, Class<? extends Throwable> exType) {
        if (!Throwable.class.isAssignableFrom(exType))
            throw new ClassCastException(exType.getName());
        return adapter(MethodType.methodType(returnType, exType), a -> {
            throw (Throwable) Objects.requireNonNull(a[0]);
        });
    }

    /** Makes a method handle that adapts a target method handle by wrapping it in a try-finally block. */
    public static MethodHandle tryFinally(MethodHandle target, MethodHandle cleanup) {
        MethodType ttype = target.type();
        Class<?> rtype = ttype.returnType();
        MethodType cleanupType = cleanup.type();
        if (rtype != cleanupType.returnType()) {
            throw misMatchedTypes("target and return types", cleanupType.returnType(), rtype);
        }
        if (!Throwable.class.isAssignableFrom(cleanupType.parameterType(0))) {
            throw misMatchedTypes("cleanup first argument and Throwable", cleanupType, Throwable.class);
        }
        if (rtype != void.class && cleanupType.parameterType(1) != rtype) {
            throw misMatchedTypes("cleanup second argument and target return type", cleanupType, rtype);
        }
        int cleanupArgIndex = rtype == void.class ? 1 : 2;
        if (!prefixMatches(cleanupType, cleanupArgIndex, ttype)) {
            throw misMatchedTypes("cleanup parameters after (Throwable,result) and target parameter list prefix",
                    cleanupType, ttype);
        }
        int k = cleanupType.parameterCount() - cleanupArgIndex;
        Class<?> tt = cleanupType.parameterType(0);
        MethodHandle t = target.asFixedArity(), c = cleanup.asFixedArity();
        return adapter(ttype, a -> {
            Object result = MethodHandleImpl.zero(rtype);
            Throwable thrown = null;
            try {
                result = t.invokeImpl(a);
            } catch (Throwable e) {
                thrown = e;
            }
            if (thrown != null && !tt.isInstance(thrown)) throw new ClassCastException(thrown.getClass().getName());
            Object[] b = new Object[cleanupArgIndex + k];
            b[0] = thrown;
            if (cleanupArgIndex == 2) b[1] = result;
            System.arraycopy(a, 0, b, cleanupArgIndex, k);
            Object r = c.invokeImpl(b);
            if (thrown != null) throw thrown;
            return r;
        });
    }

    // ---------------------------------------------------------------------------------------
    // JB4: the loops, tableSwitch and dropArgumentsToMatch (their checks, their order and their exceptions after jdk26u's
    // MethodHandles: loopChecks0-2, whileLoopChecks, countedLoopChecks, iteratedLoopChecks, tableSwitchChecks; each loop
    // interpreted by one adapter over the clauses' handles, each clause's handle given the prefix of (V... A...) it takes)

    /** Adapts a target method handle to match the given parameter type list (the arguments it does not take dropped). */
    public static MethodHandle dropArgumentsToMatch(MethodHandle target, int skip, List<Class<?>> newTypes, int pos) {
        Objects.requireNonNull(target);
        Objects.requireNonNull(newTypes);
        return dropArgumentsToMatch(target, skip, newTypes, pos, false);
    }

    private static MethodHandle dropArgumentsToMatch(MethodHandle target, int skip, List<Class<?>> newTypes, int pos,
                                                     boolean nullCheck) {
        // jdk26u's copyTypes: a null type refused, void left to the match (and to dropArguments)
        List<Class<?>> nt = new ArrayList<>();
        for (Object o : newTypes.toArray()) {
            nt.add((Class<?>) Objects.requireNonNull(o));
        }
        newTypes = List.copyOf(nt);
        List<Class<?>> oldTypes = target.type().parameterList();
        int match = oldTypes.size();
        if (skip != 0) {
            if (skip < 0 || skip > match) {
                throw newIllegalArgumentException("illegal skip", skip, target);
            }
            oldTypes = oldTypes.subList(skip, match);
            match -= skip;
        }
        List<Class<?>> addTypes = newTypes;
        int add = addTypes.size();
        if (pos != 0) {
            if (pos < 0 || pos > add) {
                throw newIllegalArgumentException("illegal pos", pos, newTypes);
            }
            addTypes = addTypes.subList(pos, add);
            add -= pos;
        }
        if (match > add || !oldTypes.equals(addTypes.subList(0, match))) {
            if (nullCheck) {
                return null;
            }
            throw newIllegalArgumentException("argument lists do not match", oldTypes, newTypes);
        }
        addTypes = addTypes.subList(match, add);
        add -= match;
        MethodHandle adapter = target;
        if (add > 0) {
            adapter = dropArguments(adapter, skip + match, addTypes);
        }
        if (pos > 0) {
            adapter = dropArguments(adapter, skip, newTypes.subList(0, pos));
        }
        return adapter;
    }

    /** Creates a table switch method handle, which can be used to switch over a set of target method handles. */
    public static MethodHandle tableSwitch(MethodHandle fallback, MethodHandle... targets) {
        Objects.requireNonNull(fallback);
        Objects.requireNonNull(targets);
        targets = targets.clone();
        if (targets.length == 0)
            throw new IllegalArgumentException("Not enough cases: " + Arrays.toString(targets));
        MethodType type = fallback.type();
        if (!(type.parameterCount() >= 1) || type.parameterType(0) != int.class)
            throw new IllegalArgumentException("Case actions must have int as leading parameter: " + Arrays.toString(targets));
        for (MethodHandle mh : targets) {
            Objects.requireNonNull(mh);
            if (mh.type() != type && !mh.type().equals(type))
                throw new IllegalArgumentException("Case actions must have the same type: " + Arrays.toString(targets));
        }
        MethodHandle f = fallback.asFixedArity();
        MethodHandle[] ts = new MethodHandle[targets.length];
        for (int i = 0; i < ts.length; i++) ts[i] = targets[i].asFixedArity();
        return adapter(type, a -> {
            int sel = (Integer) a[0];
            return (sel >= 0 && sel < ts.length ? ts[sel] : f).invokeImpl(a);
        });
    }

    /** Constructs a method handle representing a loop with several loop variables that are updated and checked upon each iteration. */
    public static MethodHandle loop(MethodHandle[]... clauses) {
        if (clauses == null || clauses.length == 0)
            throw newIllegalArgumentException("null or no clauses passed");
        for (MethodHandle[] c : clauses) {
            if (c == null) throw newIllegalArgumentException("null clauses are not allowed");
        }
        for (MethodHandle[] c : clauses) {
            if (c.length > 4)
                throw newIllegalArgumentException("All loop clauses must be represented as MethodHandle arrays with at most 4 elements.");
        }
        int n = clauses.length;
        List<MethodHandle> init = new ArrayList<>(), step = new ArrayList<>(), pred = new ArrayList<>(), fini = new ArrayList<>();
        for (MethodHandle[] c : clauses) {
            init.add(c.length <= 0 ? null : c[0]);
            step.add(c.length <= 1 ? null : c[1]);
            pred.add(c.length <= 2 ? null : c[2]);
            fini.add(c.length <= 3 ? null : c[3]);
        }
        // 1A: the iteration variables V...
        List<Class<?>> vtypes = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            MethodHandle in = init.get(i), st = step.get(i);
            if (in == null && st == null) {
                vtypes.add(void.class);
            } else if (in != null && st != null) {
                if (in.type().returnType() != st.type().returnType())
                    throw misMatchedTypes("clause " + i + ": init and step return types", in.type().returnType(), st.type().returnType());
                vtypes.add(in.type().returnType());
            } else {
                vtypes.add(in == null ? st.type().returnType() : in.type().returnType());
            }
        }
        List<Class<?>> prefix = new ArrayList<>();
        for (Class<?> t : vtypes) if (t != void.class) prefix.add(t);
        // 1B: the loop parameters A...
        List<MethodHandle> spf = new ArrayList<>(step);
        spf.addAll(pred);
        spf.addAll(fini);
        List<Class<?>> l1 = longestParameterList(spf, prefix.size());
        List<Class<?>> l2 = longestParameterList(init, 0);
        List<Class<?>> suffix = l1.size() >= l2.size() ? l1 : l2;
        for (MethodHandle in : init) {
            if (in != null && !in.type().effectivelyIdenticalParameters(0, suffix))
                throw newIllegalArgumentException("found non-effectively identical init parameter type lists: " + init
                                                  + " (common suffix: " + suffix + ")");
        }
        // 1C, 1D: the return type, the predicates
        Class<?> rtype = void.class;
        for (MethodHandle f : fini) {
            if (f != null) { rtype = f.type().returnType(); break; }
        }
        for (MethodHandle f : fini) {
            if (f != null && f.type().returnType() != rtype)
                throw newIllegalArgumentException("found non-identical finalizer return types: " + fini + " (return type: " + rtype + ")");
        }
        boolean anyPred = false;
        for (MethodHandle p : pred) anyPred |= (p != null);
        if (!anyPred) throw newIllegalArgumentException("no predicate found", pred);
        for (MethodHandle p : pred) {
            if (p != null && p.type().returnType() != boolean.class)
                throw newIllegalArgumentException("predicates must have boolean return type", pred);
        }
        // 2: the parameter lists of step, pred and fini
        List<Class<?>> common = new ArrayList<>(prefix);
        common.addAll(suffix);
        for (MethodHandle h : spf) {
            if (h != null && !h.type().effectivelyIdenticalParameters(0, common))
                throw newIllegalArgumentException("found non-effectively identical parameter type lists:\nstep: " + step
                                                  + "\npred: " + pred + "\nfini: " + fini + " (common parameter sequence: "
                                                  + common + ")");
        }
        MethodHandle[] in = fixed(init), st = fixed(step), pr = fixed(pred), fi = fixed(fini);
        int[] slot = new int[n];  // each clause's iteration variable's place in (V...), -1 for none
        for (int i = 0, k = 0; i < n; i++) slot[i] = (vtypes.get(i) == void.class) ? -1 : k++;
        int nv = prefix.size();
        Class<?>[] vt = vtypes.toArray(new Class<?>[0]);
        Class<?> rt = rtype;
        return adapter(MethodType.methodType(rtype, suffix), a -> {
            Object[] va = new Object[nv + a.length];
            System.arraycopy(a, 0, va, nv, a.length);
            for (int i = 0; i < n; i++) {
                Object v = (in[i] == null) ? MethodHandleImpl.zero(vt[i])
                                           : in[i].invokeImpl(prefix(a, in[i].type().parameterCount()));
                if (slot[i] >= 0) va[slot[i]] = v;
            }
            while (true) {
                for (int i = 0; i < n; i++) {
                    if (st[i] != null) {
                        Object v = st[i].invokeImpl(prefix(va, st[i].type().parameterCount()));
                        if (slot[i] >= 0) va[slot[i]] = v;
                    }
                    if (pr[i] != null && !(Boolean) pr[i].invokeImpl(prefix(va, pr[i].type().parameterCount()))) {
                        // an omitted fini: the loop return type's default value (jdk26u's loop, step 3)
                        if (fi[i] != null) return fi[i].invokeImpl(prefix(va, fi[i].type().parameterCount()));
                        return MethodHandleImpl.zero(rt);
                    }
                }
            }
        });
    }

    /** loop's longest parameter list of the handles hs (their first skip parameters dropped), the first of the longest. */
    private static List<Class<?>> longestParameterList(List<MethodHandle> hs, int skip) {
        List<Class<?>> best = null;
        for (MethodHandle h : hs) {
            if (h == null || h.type().parameterCount() <= skip) continue;
            List<Class<?>> l = h.type().parameterList();
            if (best == null || l.size() > best.size()) best = l;
        }
        return best == null ? List.of() : best.subList(skip, best.size());
    }

    /** The handles of hs at fixed arity (nulls kept). */
    private static MethodHandle[] fixed(List<MethodHandle> hs) {
        MethodHandle[] r = new MethodHandle[hs.size()];
        for (int i = 0; i < r.length; i++) r[i] = (hs.get(i) == null) ? null : hs.get(i).asFixedArity();
        return r;
    }

    /** The identity of t, or a handle of no arguments that returns nothing for void. */
    private static MethodHandle identityOrVoid(Class<?> t) {
        return t == void.class ? zero(t) : identity(t);
    }

    /** Constructs a while loop from an initializer, a body, and a predicate. */
    public static MethodHandle whileLoop(MethodHandle init, MethodHandle pred, MethodHandle body) {
        whileLoopChecks(init, pred, body);
        MethodHandle fini = identityOrVoid(body.type().returnType());
        MethodHandle[] checkExit = { null, null, pred, fini };
        MethodHandle[] varBody = { init, body };
        return loop(checkExit, varBody);
    }

    /** Constructs a do-while loop from an initializer, a body, and a predicate. */
    public static MethodHandle doWhileLoop(MethodHandle init, MethodHandle body, MethodHandle pred) {
        whileLoopChecks(init, pred, body);
        MethodHandle fini = identityOrVoid(body.type().returnType());
        MethodHandle[] clause = { init, body, pred, fini };
        return loop(clause);
    }

    private static void whileLoopChecks(MethodHandle init, MethodHandle pred, MethodHandle body) {
        Objects.requireNonNull(pred);
        Objects.requireNonNull(body);
        MethodType bodyType = body.type();
        Class<?> returnType = bodyType.returnType();
        List<Class<?>> innerList = bodyType.parameterList();
        List<Class<?>> outerList = innerList;
        if (returnType == void.class) {
            // OK
        } else if (innerList.isEmpty() || innerList.get(0) != returnType) {
            throw misMatchedTypes("body function", bodyType, bodyType.insertParameterTypes(0, returnType));
        } else {
            outerList = innerList.subList(1, innerList.size());
        }
        MethodType predType = pred.type();
        if (predType.returnType() != boolean.class || !predType.effectivelyIdenticalParameters(0, innerList)) {
            throw misMatchedTypes("loop predicate", predType, MethodType.methodType(boolean.class, innerList));
        }
        if (init != null) {
            MethodType initType = init.type();
            if (initType.returnType() != returnType || !initType.effectivelyIdenticalParameters(0, outerList)) {
                throw misMatchedTypes("loop initializer", initType, MethodType.methodType(returnType, outerList));
            }
        }
    }

    /** Constructs a loop that runs a given number of iterations. */
    public static MethodHandle countedLoop(MethodHandle iterations, MethodHandle init, MethodHandle body) {
        return countedLoop(empty(iterations.type()), iterations, init, body);
    }

    /** Constructs a loop that counts over a range of numbers. */
    public static MethodHandle countedLoop(MethodHandle start, MethodHandle end, MethodHandle init, MethodHandle body) {
        countedLoopChecks(start, end, init, body);
        Class<?> counterType = start.type().returnType();
        Class<?> returnType = body.type().returnType();
        MethodHandle incr = adapter(MethodType.methodType(int.class, int.class, int.class), a -> (Integer) a[1] + 1);
        MethodHandle pred = adapter(MethodType.methodType(boolean.class, int.class, int.class), a -> (Integer) a[1] < (Integer) a[0]);
        MethodHandle retv = null;
        if (returnType != void.class) {
            incr = dropArguments(incr, 1, returnType);
            pred = dropArguments(pred, 1, returnType);
            retv = dropArguments(identity(returnType), 0, counterType);
        }
        body = dropArguments(body, 0, counterType);
        MethodHandle[] loopLimit = { end, null, pred, retv }, bodyClause = { init, body }, indexVar = { start, incr };
        return loop(loopLimit, bodyClause, indexVar);
    }

    private static void countedLoopChecks(MethodHandle start, MethodHandle end, MethodHandle init, MethodHandle body) {
        Objects.requireNonNull(start);
        Objects.requireNonNull(end);
        Objects.requireNonNull(body);
        Class<?> counterType = start.type().returnType();
        if (counterType != int.class) {
            throw misMatchedTypes("start function", start.type(), start.type().changeReturnType(int.class));
        } else if (end.type().returnType() != counterType) {
            throw misMatchedTypes("end function", end.type(), end.type().changeReturnType(counterType));
        }
        MethodType bodyType = body.type();
        Class<?> returnType = bodyType.returnType();
        List<Class<?>> innerList = bodyType.parameterList();
        int vsize = (returnType == void.class ? 0 : 1);
        if (vsize != 0 && (innerList.isEmpty() || innerList.get(0) != returnType)) {
            throw misMatchedTypes("body function", bodyType, bodyType.insertParameterTypes(0, returnType));
        } else if (innerList.size() <= vsize || innerList.get(vsize) != counterType) {
            throw misMatchedTypes("body function", bodyType, bodyType.insertParameterTypes(vsize, counterType));
        }
        List<Class<?>> outerList = innerList.subList(vsize + 1, innerList.size());
        if (outerList.isEmpty()) {
            outerList = end.type().parameterList();
        }
        MethodType expected = MethodType.methodType(counterType, outerList);
        if (!start.type().effectivelyIdenticalParameters(0, outerList)) {
            throw misMatchedTypes("start parameter types", start.type(), expected);
        }
        if (end.type() != start.type() && !end.type().effectivelyIdenticalParameters(0, outerList)) {
            throw misMatchedTypes("end parameter types", end.type(), expected);
        }
        if (init != null) {
            MethodType initType = init.type();
            if (initType.returnType() != returnType || !initType.effectivelyIdenticalParameters(0, outerList)) {
                throw misMatchedTypes("loop initializer", initType, MethodType.methodType(returnType, outerList));
            }
        }
    }

    /** Constructs a loop that ranges over the values produced by an Iterator. */
    public static MethodHandle iteratedLoop(MethodHandle iterator, MethodHandle init, MethodHandle body) {
        Class<?> iterableType = iteratedLoopChecks(iterator, init, body);
        Class<?> returnType = body.type().returnType();
        MethodHandle hasNext = adapter(MethodType.methodType(boolean.class, Iterator.class),
                                       a -> ((Iterator<?>) a[0]).hasNext());
        MethodHandle nextRaw = adapter(MethodType.methodType(Object.class, Iterator.class),
                                       a -> ((Iterator<?>) a[0]).next());
        MethodHandle startIter;
        MethodHandle nextVal;
        MethodType iteratorType;
        if (iterator == null) {
            startIter = adapter(MethodType.methodType(Iterator.class, Iterable.class),
                                a -> ((Iterable<?>) a[0]).iterator());
            iteratorType = startIter.type().changeParameterType(0, iterableType);
        } else {
            iteratorType = iterator.type().changeReturnType(Iterator.class);
            startIter = iterator;
        }
        Class<?> ttype = body.type().parameterType(returnType == void.class ? 0 : 1);
        MethodType nextValType = nextRaw.type().changeReturnType(ttype);
        try {
            startIter = startIter.asType(iteratorType);
            nextVal = nextRaw.asType(nextValType);
        } catch (WrongMethodTypeException ex) {
            throw new IllegalArgumentException(ex);
        }
        MethodHandle retv = null, step = body;
        if (returnType != void.class) {
            retv = dropArguments(identity(returnType), 0, Iterator.class);
            // the V and T arguments swapped: the loop's (V..., A...) holds the iterator first
            MethodType bt = body.type();
            MethodType st = bt.changeParameterType(0, bt.parameterType(1)).changeParameterType(1, bt.parameterType(0));
            int[] order = new int[bt.parameterCount()];
            for (int i = 0; i < order.length; i++) order[i] = i;
            order[0] = 1;
            order[1] = 0;
            step = permuteArguments(body, st, order);
        }
        MethodHandle[] iterVar = { startIter, null, hasNext, retv }, bodyClause = { init, filterArguments(step, 0, nextVal) };
        return loop(iterVar, bodyClause);
    }

    private static Class<?> iteratedLoopChecks(MethodHandle iterator, MethodHandle init, MethodHandle body) {
        Objects.requireNonNull(body);
        MethodType bodyType = body.type();
        Class<?> returnType = bodyType.returnType();
        List<Class<?>> internalParamList = bodyType.parameterList();
        int vsize = (returnType == void.class ? 0 : 1);
        if (vsize != 0 && (internalParamList.isEmpty() || internalParamList.get(0) != returnType)) {
            throw misMatchedTypes("body function", bodyType, bodyType.insertParameterTypes(0, returnType));
        } else if (internalParamList.size() <= vsize) {
            throw misMatchedTypes("body function", bodyType, bodyType.insertParameterTypes(vsize, Object.class));
        }
        List<Class<?>> externalParamList = internalParamList.subList(vsize + 1, internalParamList.size());
        Class<?> iterableType = null;
        if (iterator != null) {
            if (externalParamList.isEmpty()) {
                externalParamList = iterator.type().parameterList();
            }
            MethodType itype = iterator.type();
            if (!Iterator.class.isAssignableFrom(itype.returnType())) {
                throw newIllegalArgumentException("iteratedLoop first argument must have Iterator return type");
            }
            if (!itype.effectivelyIdenticalParameters(0, externalParamList)) {
                throw misMatchedTypes("iterator parameters", itype, MethodType.methodType(itype.returnType(), externalParamList));
            }
        } else {
            if (externalParamList.isEmpty()) {
                externalParamList = List.of(Iterable.class);
                iterableType = Iterable.class;
            } else {
                iterableType = externalParamList.get(0);
                if (!Iterable.class.isAssignableFrom(iterableType)) {
                    throw newIllegalArgumentException("inferred first loop argument must inherit from Iterable: " + iterableType);
                }
            }
        }
        if (init != null) {
            MethodType initType = init.type();
            if (initType.returnType() != returnType || !initType.effectivelyIdenticalParameters(0, externalParamList)) {
                throw misMatchedTypes("loop initializer", initType, MethodType.methodType(returnType, externalParamList));
            }
        }
        return iterableType;
    }

    // ---------------------------------------------------------------------------------------
    // JB4: VarHandle's combinators (VarHandleImpl.Indirect)

    /** Adapts a target var handle by pre-processing incoming and outgoing values using a pair of filter functions. */
    public static VarHandle filterValue(VarHandle target, MethodHandle filterToTarget, MethodHandle filterFromTarget) {
        return VarHandleImpl.filterValue(target, filterToTarget, filterFromTarget);
    }

    /** Adapts a target var handle by pre-processing incoming coordinate values using unary filter functions. */
    public static VarHandle filterCoordinates(VarHandle target, int pos, MethodHandle... filters) {
        return VarHandleImpl.filterCoordinates(target, pos, filters);
    }

    /** Provides a target var handle with one or more bound coordinates in advance of the var handle's invocation. */
    public static VarHandle insertCoordinates(VarHandle target, int pos, Object... values) {
        return VarHandleImpl.insertCoordinates(target, pos, values);
    }

    /** Provides a var handle which adapts the coordinate values of the target var handle, by re-arranging them. */
    public static VarHandle permuteCoordinates(VarHandle target, List<Class<?>> newCoordinates, int... reorder) {
        return VarHandleImpl.permuteCoordinates(target, newCoordinates, reorder);
    }

    /** Adapts a target var handle by pre-processing a sub-sequence of its coordinate values with a filter (a method handle). */
    public static VarHandle collectCoordinates(VarHandle target, int pos, MethodHandle filter) {
        return VarHandleImpl.collectCoordinates(target, pos, filter);
    }

    /** Returns a var handle which will discard some dummy coordinates before delegating to the target var handle. */
    public static VarHandle dropCoordinates(VarHandle target, int pos, Class<?>... valueTypes) {
        return VarHandleImpl.dropCoordinates(target, pos, valueTypes);
    }
}
