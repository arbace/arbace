/*
 * @test
 * @summary java.lang.invoke's ConstantBootstraps, MethodHandleProxies and SwitchPoint (JB4, doc/go/J2G-SPEC.md
 *          section 8.5, "As built: JB4"), called as library methods: the bootstrap methods of dynamic constants (null,
 *          primitive classes, enum constants, static finals, invocations, var handles, explicit casts) with the errors
 *          they map lookups to; single-method interfaces implemented by method handles, the wrapper's target and type,
 *          the interfaces refused; switch points guarding a target until invalidated. Each line a check's value or the
 *          class of the exception it threw
 */
import java.lang.invoke.ConstantBootstraps;
import java.lang.invoke.MethodHandle;
import java.lang.invoke.MethodHandleProxies;
import java.lang.invoke.MethodHandles;
import java.lang.invoke.MethodType;
import java.lang.invoke.SwitchPoint;
import java.lang.invoke.VarHandle;
import java.util.Comparator;
import java.util.Iterator;
import java.util.function.Function;
import java.util.function.IntBinaryOperator;
import java.util.function.Supplier;

public class InvokeExtras {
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

    enum Color { RED, GREEN }

    static class Box {
        static final int ANSWER = 42;
        static int counter = 1;
        int x = 3;
        static int sy = 4;
    }

    public interface Greeter { String greet(String who); }

    static String hello(String who) { return "hello " + who; }

    static int calls;
    static void tick() { calls++; }

    static final MethodHandles.Lookup L = MethodHandles.lookup();

    static void bootstraps() throws Throwable {
        t("nullConstant", () -> ConstantBootstraps.nullConstant(L, "_", String.class));
        t("nullConstant primitive", () -> ConstantBootstraps.nullConstant(L, "_", int.class));
        t("primitiveClass I", () -> ConstantBootstraps.primitiveClass(L, "I", Class.class));
        t("primitiveClass V", () -> ConstantBootstraps.primitiveClass(L, "V", Class.class));
        t("primitiveClass Z", () -> ConstantBootstraps.primitiveClass(L, "Z", Class.class));
        t("primitiveClass X", () -> ConstantBootstraps.primitiveClass(L, "X", Class.class));
        t("primitiveClass II", () -> ConstantBootstraps.primitiveClass(L, "II", Class.class));
        t("enumConstant", () -> ConstantBootstraps.enumConstant(L, "GREEN", Color.class));
        t("enumConstant missing", () -> ConstantBootstraps.enumConstant(L, "BLUE", Color.class));
        t("getStaticFinal", () -> ConstantBootstraps.getStaticFinal(L, "ANSWER", int.class, Box.class));
        t("getStaticFinal wrapper", () -> ConstantBootstraps.getStaticFinal(L, "MAX_VALUE", long.class));
        t("getStaticFinal Boolean", () -> ConstantBootstraps.getStaticFinal(L, "TRUE", Boolean.class));
        t("getStaticFinal not final", () -> ConstantBootstraps.getStaticFinal(L, "counter", int.class, Box.class));
        t("getStaticFinal missing", () -> ConstantBootstraps.getStaticFinal(L, "nope", int.class, Box.class));
        t("getStaticFinal wrong type", () -> ConstantBootstraps.getStaticFinal(L, "ANSWER", long.class, Box.class));
        MethodHandle max = L.findStatic(Math.class, "max", MethodType.methodType(int.class, int.class, int.class));
        t("invoke", () -> ConstantBootstraps.invoke(L, "_", int.class, max, 3, 7));
        t("invoke converted", () -> ConstantBootstraps.invoke(L, "_", long.class, max, 3, 7));
        t("invoke Object", () -> ConstantBootstraps.invoke(L, "_", Object.class, max, 3, 7));
        t("invoke wrong arity", () -> ConstantBootstraps.invoke(L, "_", int.class, max, 3));
        t("invoke bad return", () -> ConstantBootstraps.invoke(L, "_", String.class, max, 3, 7));
        t("fieldVarHandle", () -> { VarHandle v = ConstantBootstraps.fieldVarHandle(L, "x", VarHandle.class, Box.class, int.class);
                                    Box b = new Box(); return (int) v.getAndAdd(b, 2) + " " + b.x; });
        t("fieldVarHandle missing", () -> ConstantBootstraps.fieldVarHandle(L, "nope", VarHandle.class, Box.class, int.class));
        t("fieldVarHandle static", () -> ConstantBootstraps.fieldVarHandle(L, "sy", VarHandle.class, Box.class, int.class));
        t("staticFieldVarHandle", () -> { VarHandle v = ConstantBootstraps.staticFieldVarHandle(L, "sy", VarHandle.class, Box.class, int.class);
                                          return (int) v.getAndSet(9) + " " + Box.sy; });
        t("staticFieldVarHandle instance", () -> ConstantBootstraps.staticFieldVarHandle(L, "x", VarHandle.class, Box.class, int.class));
        t("arrayVarHandle", () -> { VarHandle v = ConstantBootstraps.arrayVarHandle(L, "_", VarHandle.class, int[].class);
                                    int[] a = {1, 2}; return (int) v.getAndAdd(a, 1, 5) + " " + a[1]; });
        t("arrayVarHandle not an array", () -> ConstantBootstraps.arrayVarHandle(L, "_", VarHandle.class, int.class));
        t("explicitCast widening", () -> ConstantBootstraps.explicitCast(L, "_", long.class, 5));
        t("explicitCast narrowing", () -> ConstantBootstraps.explicitCast(L, "_", byte.class, 300));
        t("explicitCast to boolean", () -> ConstantBootstraps.explicitCast(L, "_", boolean.class, 3));
        t("explicitCast null to int", () -> ConstantBootstraps.explicitCast(L, "_", int.class, null));
        t("explicitCast reference", () -> ConstantBootstraps.explicitCast(L, "_", CharSequence.class, "s"));
        t("explicitCast bad reference", () -> ConstantBootstraps.explicitCast(L, "_", Integer.class, "s"));
        t("explicitCast void", () -> ConstantBootstraps.explicitCast(L, "_", void.class, 1));
    }

    static void proxies() throws Throwable {
        MethodHandle h = L.findStatic(InvokeExtras.class, "hello", MethodType.methodType(String.class, String.class));
        Greeter g = MethodHandleProxies.asInterfaceInstance(Greeter.class, h);
        t("asInterfaceInstance", () -> g.greet("you"));
        t("isWrapperInstance", () -> MethodHandleProxies.isWrapperInstance(g) + " " + MethodHandleProxies.isWrapperInstance("g"));
        t("wrapperInstanceType", () -> MethodHandleProxies.wrapperInstanceType(g).getSimpleName());
        t("wrapperInstanceTarget", () -> MethodHandleProxies.wrapperInstanceTarget(g).type());
        t("wrapperInstanceTarget not a wrapper", () -> MethodHandleProxies.wrapperInstanceTarget("g"));
        t("wrapper equals itself", () -> g.equals(g) + " " + g.equals(MethodHandleProxies.asInterfaceInstance(Greeter.class, h)));
        t("wrapper hashCode", () -> g.hashCode() == System.identityHashCode(g));
        Runnable r = MethodHandleProxies.asInterfaceInstance(Runnable.class, L.findStatic(InvokeExtras.class, "tick", MethodType.methodType(void.class)));
        t("Runnable", () -> { r.run(); r.run(); return calls; });
        MethodHandle cmp = L.findVirtual(String.class, "compareTo", MethodType.methodType(int.class, String.class));
        @SuppressWarnings("unchecked")
        Comparator<String> c = MethodHandleProxies.asInterfaceInstance(Comparator.class, cmp);
        t("Comparator", () -> Integer.signum(c.compare("a", "b")) + " " + Integer.signum(c.compare("b", "a")));
        @SuppressWarnings({"rawtypes", "unchecked"})
        Comparator raw = c;
        t("Comparator wrong class", () -> raw.compare("a", 1));
        MethodHandle len = L.findVirtual(String.class, "length", MethodType.methodType(int.class));
        @SuppressWarnings("unchecked")
        Function<String, Integer> f = MethodHandleProxies.asInterfaceInstance(Function.class, len);
        t("Function boxed", () -> f.apply("four"));
        IntBinaryOperator op = MethodHandleProxies.asInterfaceInstance(IntBinaryOperator.class,
                L.findStatic(Math.class, "max", MethodType.methodType(int.class, int.class, int.class)));
        t("IntBinaryOperator", () -> op.applyAsInt(4, 9));
        @SuppressWarnings("unchecked")
        Supplier<Object> thrower = MethodHandleProxies.asInterfaceInstance(Supplier.class,
                MethodHandles.throwException(Object.class, IllegalStateException.class).bindTo(new IllegalStateException("x")));
        t("Supplier throws", () -> thrower.get());
        t("not an interface", () -> MethodHandleProxies.asInterfaceInstance(String.class, h));
        t("two abstract methods", () -> MethodHandleProxies.asInterfaceInstance(Iterator.class, h));
        t("incompatible type", () -> MethodHandleProxies.asInterfaceInstance(Runnable.class, h));
        t("null handle", () -> MethodHandleProxies.asInterfaceInstance(Runnable.class, null));
    }

    static void switchPoints() throws Throwable {
        MethodHandle a = MethodHandles.constant(String.class, "target");
        MethodHandle b = MethodHandles.constant(String.class, "fallback");
        SwitchPoint sp = new SwitchPoint();
        SwitchPoint sp2 = new SwitchPoint();
        MethodHandle g = sp.guardWithTest(a, b);
        MethodHandle g2 = sp2.guardWithTest(a, b);
        t("before", () -> (String) g.invokeExact() + " " + sp.hasBeenInvalidated());
        t("guard type", () -> g.type());
        SwitchPoint.invalidateAll(new SwitchPoint[] {sp});
        t("after", () -> (String) g.invokeExact() + " " + sp.hasBeenInvalidated());
        t("other", () -> (String) g2.invokeExact() + " " + sp2.hasBeenInvalidated());
        t("guard after invalidation", () -> (String) sp.guardWithTest(a, b).invokeExact());
        t("invalidate again", () -> { SwitchPoint.invalidateAll(new SwitchPoint[] {sp, sp2}); return (String) g2.invokeExact(); });
        t("invalidateAll null element", () -> { SwitchPoint.invalidateAll(new SwitchPoint[] {new SwitchPoint(), null}); return "none"; });
        t("invalidateAll empty", () -> { SwitchPoint.invalidateAll(new SwitchPoint[0]); return "ok"; });
        t("guard types differ", () -> new SwitchPoint().guardWithTest(a, MethodHandles.constant(Object.class, "x")));
        MethodHandle twoArgs = L.findStatic(Math.class, "max", MethodType.methodType(int.class, int.class, int.class));
        MethodHandle twoArgsMin = L.findStatic(Math.class, "min", MethodType.methodType(int.class, int.class, int.class));
        SwitchPoint sp3 = new SwitchPoint();
        MethodHandle g3 = sp3.guardWithTest(twoArgs, twoArgsMin);
        t("arguments passed", () -> (int) g3.invokeExact(2, 5));
        SwitchPoint.invalidateAll(new SwitchPoint[] {sp3});
        t("arguments passed after", () -> (int) g3.invokeExact(2, 5));
    }

    public static void main(String[] args) throws Throwable {
        bootstraps();
        proxies();
        switchPoints();
    }
}
