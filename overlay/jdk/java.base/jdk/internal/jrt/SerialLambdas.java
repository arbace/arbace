/*
 * Arbace (overlay/jdk, doc/classes/JAVA-DEFERRED-TRIAGE.md, JCS169 (a), "As built: JCS169 (write-ahead)"):
 * serializable lambdas and method references in the Go build. On the JVM javac compiles a serializable
 * lambda into an invokedynamic of LambdaMetafactory.altMetafactory with FLAG_SERIALIZABLE, whose class's
 * writeReplace answers a java.lang.invoke.SerializedLambda (InnerClassLambdaMetafactory), and a
 * $deserializeLambda$ in the capturing class, a switch over the SerializedLambda's implementation method
 * and functional interface that makes the lambda again from its captured arguments (LambdaToMethod), which
 * SerializedLambda.readResolve calls by reflection. The Go build has no invokedynamic and no class made at
 * run time for a translated lambda: each serializable lambda's site registers here what the two know of it
 * (the SerializedLambda's fields and a Factory making the lambda's object from captured values: j2g for a
 * translated class, when the site runs or a stream asks for it first; the interpreter for an interpreted one, when it builds
 * the site), each serializable lambda's object holds an Instance (its site and captured values), its
 * class's writeReplace is replace(instance), and SerializedLambda's readResolve (jrt's variant,
 * overlay/jdk/variants/SerializedLambda.ae) is deserialize: the site found by javac's $deserializeLambda$
 * tests (the capturing class, the implementation method's name and signature, the functional interface's
 * class, method and signature, the implementation's kind and class), else jdk26u's InvalidObjectException
 * around javac's IllegalArgumentException "Invalid lambda deserialization". Since java-small-1128 several sites may
 * share a capturing class and an implementation method (I1::hashCode and I2::hashCode, both Object's hashCode()I:
 * SerializableObjectMethods), as one case of javac's $deserializeLambda$ holds several tests: each is kept, the
 * deserialized one the site all of whose tests pass.
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

import java.io.InvalidObjectException;
import java.io.ObjectStreamException;
import java.lang.invoke.SerializedLambda;
import java.lang.reflect.InvocationTargetException;
import java.util.List;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.CopyOnWriteArrayList;

/** Serializable lambdas' sites, their objects' serial state and their deserialization. */
public final class SerialLambdas {

    private SerialLambdas() {
    }

    /** A site's way to make its lambda's object from the captured values (javac's indy in $deserializeLambda$). */
    @FunctionalInterface
    public interface Factory {
        Object make(Object[] capturedArgs);
    }

    /** A serializable lambda's site: what its SerializedLambda holds besides the captured values. */
    public static final class Site {
        final Class<?> capturingClass;
        final String functionalInterfaceClass;
        final String functionalInterfaceMethodName;
        final String functionalInterfaceMethodSignature;
        final int implMethodKind;
        final String implClass;
        final String implMethodName;
        final String implMethodSignature;
        final String instantiatedMethodType;
        final Factory factory;

        Site(Class<?> capturingClass, String functionalInterfaceClass, String functionalInterfaceMethodName,
             String functionalInterfaceMethodSignature, int implMethodKind, String implClass, String implMethodName,
             String implMethodSignature, String instantiatedMethodType, Factory factory) {
            this.capturingClass = capturingClass;
            this.functionalInterfaceClass = functionalInterfaceClass;
            this.functionalInterfaceMethodName = functionalInterfaceMethodName;
            this.functionalInterfaceMethodSignature = functionalInterfaceMethodSignature;
            this.implMethodKind = implMethodKind;
            this.implClass = implClass;
            this.implMethodName = implMethodName;
            this.implMethodSignature = implMethodSignature;
            this.instantiatedMethodType = instantiatedMethodType;
            this.factory = factory;
        }
    }

    /** A serializable lambda's object's serial state: its site and its captured values. */
    public static final class Instance {
        final Site site;
        final Object[] capturedArgs;

        Instance(Site site, Object[] capturedArgs) {
            this.site = site;
            this.capturedArgs = capturedArgs;
        }
    }

    // the sites by capturing class and implementation method, each list's sites differing by another test
    private static final ConcurrentHashMap<String, List<Site>> SITES = new ConcurrentHashMap<>();

    /** Whether site s passes $deserializeLambda$'s tests beside the key's (the kind, the interface, its method, the class). */
    private static boolean matches(Site s, int implMethodKind, String functionalInterfaceClass,
                                   String functionalInterfaceMethodName, String functionalInterfaceMethodSignature,
                                   String implClass) {
        return s.implMethodKind == implMethodKind
                && s.functionalInterfaceClass.equals(functionalInterfaceClass)
                && s.functionalInterfaceMethodName.equals(functionalInterfaceMethodName)
                && s.functionalInterfaceMethodSignature.equals(functionalInterfaceMethodSignature)
                && s.implClass.equals(implClass);
    }

    private static String key(String capturingClass, String implMethodName, String implMethodSignature) {
        return capturingClass + " " + implMethodName + " " + implMethodSignature;
    }

    /**
     * Registers a serializable lambda's site (class names with slashes, as SerializedLambda holds them; the
     * kind a MethodHandleInfo REF_ kind) and returns it. A site registered again (the REPL's class made
     * anew) replaces the earlier one of the same tests; another of the same key is kept beside it.
     */
    public static Site register(Class<?> capturingClass, String functionalInterfaceClass,
                                String functionalInterfaceMethodName, String functionalInterfaceMethodSignature,
                                int implMethodKind, String implClass, String implMethodName,
                                String implMethodSignature, String instantiatedMethodType, Factory factory) {
        Site s = new Site(capturingClass, functionalInterfaceClass, functionalInterfaceMethodName,
                          functionalInterfaceMethodSignature, implMethodKind, implClass, implMethodName,
                          implMethodSignature, instantiatedMethodType, factory);
        List<Site> l = SITES.computeIfAbsent(key(capturingClass.getName().replace('.', '/'), implMethodName,
                                                 implMethodSignature), k -> new CopyOnWriteArrayList<>());
        synchronized (l) {
            for (int k = 0; k < l.size(); k++) {
                if (matches(l.get(k), implMethodKind, functionalInterfaceClass, functionalInterfaceMethodName,
                            functionalInterfaceMethodSignature, implClass)) {
                    l.set(k, s);
                    return s;
                }
            }
            l.add(s);
        }
        return s;
    }

    /** The serial state of a lambda's object made at site s with these captured values. */
    public static Object instance(Site s, Object[] capturedArgs) {
        return new Instance(s, capturedArgs);
    }

    /** writeReplace of a serializable lambda's object whose serial state is instance: its SerializedLambda. */
    public static Object replace(Object instance) throws ObjectStreamException {
        if (!(instance instanceof Instance i)) {
            // an object of a serializable functional interface's adapter made without a site (a Clojure
            // fn adapted to the interface): no lambda the JVM would have serialized
            throw new java.io.NotSerializableException("a functional interface's adapter of a function");
        }
        Site s = i.site;
        return new SerializedLambda(s.capturingClass, s.functionalInterfaceClass, s.functionalInterfaceMethodName,
                                    s.functionalInterfaceMethodSignature, s.implMethodKind, s.implClass,
                                    s.implMethodName, s.implMethodSignature, s.instantiatedMethodType,
                                    i.capturedArgs.clone());
    }

    private static Site find(SerializedLambda sl) {
        List<Site> l = SITES.get(key(sl.getCapturingClass(), sl.getImplMethodName(), sl.getImplMethodSignature()));
        if (l != null) {
            for (Site c : l) {
                if (matches(c, sl.getImplMethodKind(), sl.getFunctionalInterfaceClass(),
                            sl.getFunctionalInterfaceMethodName(), sl.getFunctionalInterfaceMethodSignature(),
                            sl.getImplClass())) {
                    return c;
                }
            }
        }
        return null;
    }

    /**
     * Initializes the translated class of that name and registers its sites, which its own code may not have run
     * yet (jrt's RegisterSerialSites, go/arbace/jrt/serial.ae), as the JVM finds a class's $deserializeLambda$
     * from its loading on; false when it has none.
     */
    private static native boolean registerSites0(String capturingClass);

    /** SerializedLambda.readResolve: the lambda made again by its site's factory, as $deserializeLambda$. */
    public static Object deserialize(SerializedLambda sl) throws ObjectStreamException {
        Site s = find(sl);
        if (s == null && registerSites0(sl.getCapturingClass().replace('/', '.'))) {
            s = find(sl);
        }
        if (s == null) {
            // javac's $deserializeLambda$ throws IllegalArgumentException, which readResolve gets through
            // Method.invoke (InvocationTargetException, a ReflectiveOperationException)
            throw new InvalidObjectException("ReflectiveOperationException during deserialization",
                    new InvocationTargetException(new IllegalArgumentException("Invalid lambda deserialization")));
        }
        Object[] caps = new Object[sl.getCapturedArgCount()];
        for (int k = 0; k < caps.length; k++) {
            caps[k] = sl.getCapturedArg(k);
        }
        return s.factory.make(caps);
    }
}
