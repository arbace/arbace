/*
 * Arbace (overlay/jdk, J2G-SPEC section 8.5, "As built: JB4"): jrt's java.lang.invoke.MethodHandleProxies. jdk26u's
 * (https://github.com/openjdk/jdk26u at baf63fb, src/java.base/share/classes/java/lang/invoke/MethodHandleProxies.java)
 * spins a hidden class implementing the interface; jrt's wrapper is a java.lang.reflect.Proxy (a class made at run time,
 * jrt's Proxy over the evaluator's Dyn) whose handler invokes the target converted to each abstract method's type
 * (asType at creation, WrongMethodTypeException there as the JDK's), Object's toString, hashCode and equals answered as
 * the JDK's wrapper answers them. Its checks and messages are jdk26u's (LICENSE.md). Divergences: the wrapper's class is
 * a proxy class (Proxy.isProxyClass answers true, the JDK's hidden class false), and a default method of the interface
 * throws UnsupportedOperationException (jrt has no InvocationHandler.invokeDefault; JBS proposal in the JB4 report).
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.invoke;

import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;
import java.lang.reflect.Proxy;
import java.util.ArrayList;
import java.util.Objects;

/** This class consists exclusively of static methods that help adapt method handles to other JVM types, such as interfaces. */
public class MethodHandleProxies {

    private MethodHandleProxies() { }  // do not instantiate

    /** The handler of a wrapper instance: its interface, its target and the target adapted to each method. */
    private static final class Handler implements InvocationHandler {
        final Class<?> intfc;
        final MethodHandle target;
        final Method[] methods;
        final MethodHandle[] targets;

        Handler(Class<?> intfc, MethodHandle target, Method[] methods, MethodHandle[] targets) {
            this.intfc = intfc;
            this.target = target;
            this.methods = methods;
            this.targets = targets;
        }

        @Override
        public Object invoke(Object proxy, Method method, Object[] args) throws Throwable {
            for (int i = 0; i < methods.length; i++) {
                if (method.equals(methods[i])) {
                    return targets[i].invokeWithArguments(args == null ? new Object[0] : args);
                }
            }
            if (isObjectMethod(method)) {
                switch (method.getName()) {
                    case "toString":
                        return proxy.getClass().getName() + "@" + Integer.toHexString(System.identityHashCode(proxy));
                    case "hashCode":
                        return System.identityHashCode(proxy);
                    default:
                        return proxy == args[0];
                }
            }
            if (method.isDefault()) {
                throw new UnsupportedOperationException("jrt: default method " + method.getName() + " of a wrapper instance of "
                                                        + intfc.getName());
            }
            throw new InternalError("bad proxy method: " + method);
        }
    }

    /** Produces an instance of the given single-method interface which redirects its calls to the given method handle. */
    public static <T> T asInterfaceInstance(final Class<T> intfc, final MethodHandle target) {
        if (!intfc.isInterface() || !Modifier.isPublic(intfc.getModifiers())) {
            throw new IllegalArgumentException("not a public interface: " + intfc.getName());
        }
        if (intfc.isSealed()) {
            throw new IllegalArgumentException("a sealed interface: " + intfc.getName());
        }
        if (intfc.isHidden()) {
            throw new IllegalArgumentException("a hidden interface: " + intfc.getName());
        }
        Objects.requireNonNull(target);
        Method[] methods = getSingleNameMethods(intfc);
        if (methods == null) {
            throw new IllegalArgumentException("not a single-method interface: " + intfc.getName());
        }
        MethodHandle[] targets = new MethodHandle[methods.length];
        for (int i = 0; i < methods.length; i++) {
            Method sm = methods[i];
            targets[i] = target.asType(MethodType.methodType(sm.getReturnType(), sm.getParameterTypes()));  // make throw WMT
        }
        ClassLoader loader = intfc.getClassLoader();
        if (loader == null) {
            ClassLoader cl = Thread.currentThread().getContextClassLoader();
            loader = (cl != null) ? cl : ClassLoader.getSystemClassLoader();
        }
        Object proxy = Proxy.newProxyInstance(loader, new Class<?>[] {intfc}, new Handler(intfc, target, methods, targets));
        return intfc.cast(proxy);
    }

    /** The handler of x when x is a wrapper instance, else null. */
    private static Handler handler(Object x) {
        if (x == null || !Proxy.isProxyClass(x.getClass())) {
            return null;
        }
        InvocationHandler h = Proxy.getInvocationHandler(x);
        return (h instanceof Handler w) ? w : null;
    }

    /** Determines if the given object was produced by a call to asInterfaceInstance. */
    public static boolean isWrapperInstance(Object x) {
        return handler(x) != null;
    }

    /** Produces or recovers a target method handle which is behaviorally equivalent to the unique method of this wrapper instance. */
    public static MethodHandle wrapperInstanceTarget(Object x) {
        Handler h = handler(x);
        if (h == null) {
            throw new IllegalArgumentException("not a wrapper instance: " + x);
        }
        return h.target;
    }

    /** Recovers the unique single-method interface type for which this wrapper instance was created. */
    public static Class<?> wrapperInstanceType(Object x) {
        Handler h = handler(x);
        if (h == null) {
            throw new IllegalArgumentException("not a wrapper instance: " + x);
        }
        return h.intfc;
    }

    private static boolean isObjectMethod(Method m) {
        switch (m.getName()) {
            case "toString":
                return m.getReturnType() == String.class && m.getParameterCount() == 0;
            case "hashCode":
                return m.getReturnType() == int.class && m.getParameterCount() == 0;
            case "equals":
                return m.getReturnType() == boolean.class && m.getParameterCount() == 1
                       && m.getParameterTypes()[0] == Object.class;
            default:
                return false;
        }
    }

    /** The interface's abstract methods (not Object's), all of one name, or null. */
    private static Method[] getSingleNameMethods(Class<?> intfc) {
        ArrayList<Method> methods = new ArrayList<>();
        String uniqueName = null;
        for (Method m : intfc.getMethods()) {
            if (isObjectMethod(m)) {
                continue;
            }
            if (!Modifier.isAbstract(m.getModifiers())) {
                continue;
            }
            String mname = m.getName();
            if (uniqueName == null) {
                uniqueName = mname;
            } else if (!uniqueName.equals(mname)) {
                return null;  // too many abstract methods
            }
            methods.add(m);
        }
        if (uniqueName == null) {
            return null;
        }
        return methods.toArray(new Method[0]);
    }
}
