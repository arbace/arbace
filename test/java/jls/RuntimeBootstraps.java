/*
 * @test
 * @summary java.lang.runtime's bootstraps called directly (Java SE API): ObjectMethods.bootstrap's equals,
 *          hashCode and toString for a record class, as call sites and as method handles, the order its
 *          getters are called in, its argument checks; SwitchBootstraps.typeSwitch and enumSwitch's targets
 *          (labels of Class, String and Integer, restart indexes, null) and their argument checks
 */
import java.lang.invoke.CallSite;
import java.lang.invoke.MethodHandle;
import java.lang.invoke.MethodHandles;
import java.lang.invoke.MethodType;
import java.lang.runtime.ObjectMethods;
import java.lang.runtime.SwitchBootstraps;

public class RuntimeBootstraps {
    record Point(int x, String name, double d) {}

    static final StringBuilder log = new StringBuilder();

    record Logged(int a, int b) {
        public int a() { log.append("a "); return a; }
        public int b() { log.append("b "); return b; }
    }

    record Empty() {}

    static MethodHandle[] getters(MethodHandles.Lookup l) throws Exception {
        return new MethodHandle[] {
            l.findVirtual(Point.class, "x", MethodType.methodType(int.class)),
            l.findVirtual(Point.class, "name", MethodType.methodType(String.class)),
            l.findVirtual(Point.class, "d", MethodType.methodType(double.class)) };
    }

    static void bad(String what, ThrowingRunnable r) {
        try {
            r.run();
            System.out.println(what + ": no exception");
        } catch (Throwable t) {
            // a NullPointerException's message is the VM's helpful message, an implementation's detail
            System.out.println(what + ": " + t.getClass().getName()
                               + (t instanceof NullPointerException ? "" : ": " + t.getMessage()));
        }
    }

    interface ThrowingRunnable {
        void run() throws Throwable;
    }

    static int sw(MethodHandle h, Object o, int restart) throws Throwable {
        return (int) h.invokeWithArguments(o, restart);
    }

    public static void main(String[] args) throws Throwable {
        MethodHandles.Lookup l = MethodHandles.lookup();
        MethodHandle[] gs = getters(l);

        // ObjectMethods: call sites (invokedynamic's form)
        CallSite eqSite = (CallSite) ObjectMethods.bootstrap(l, "equals",
            MethodType.methodType(boolean.class, Point.class, Object.class), Point.class, "x;name;d", gs);
        CallSite hashSite = (CallSite) ObjectMethods.bootstrap(l, "hashCode",
            MethodType.methodType(int.class, Point.class), Point.class, "x;name;d", gs);
        CallSite strSite = (CallSite) ObjectMethods.bootstrap(l, "toString",
            MethodType.methodType(String.class, Point.class), Point.class, "x;name;d", gs);
        MethodHandle eq = eqSite.getTarget(), hash = hashSite.getTarget(), str = strSite.getTarget();
        System.out.println("types: " + eq.type() + " " + hash.type() + " " + str.type());

        Point p = new Point(1, "one", 2.5), q = new Point(1, "one", 2.5), r = new Point(2, "one", 2.5);
        Point n1 = new Point(1, null, Double.NaN), n2 = new Point(1, null, Double.NaN);
        Point z1 = new Point(0, "z", 0.0), z2 = new Point(0, "z", -0.0);
        System.out.println("equals: " + eq.invokeWithArguments(p, q) + " " + eq.invokeWithArguments(p, r) + " "
                           + eq.invokeWithArguments(p, p) + " " + eq.invokeWithArguments(p, null) + " "
                           + eq.invokeWithArguments(p, "one") + " " + eq.invokeWithArguments(n1, n2) + " "
                           + eq.invokeWithArguments(z1, z2));
        System.out.println("equals as the record's: " + p.equals(q) + " " + p.equals(r) + " " + n1.equals(n2) + " " + z1.equals(z2));
        boolean exact = (boolean) eq.invokeExact(p, (Object) q);
        System.out.println("invokeExact: " + exact);
        System.out.println("hashCode: " + hash.invokeWithArguments(p) + " record's " + p.hashCode()
                           + " nulls " + hash.invokeWithArguments(n1) + " record's " + n1.hashCode());
        System.out.println("toString: " + str.invokeWithArguments(p) + " | " + str.invokeWithArguments(n1)
                           + " | record's " + p);

        // the dynamic constant's form: the method handle itself
        MethodHandle strHandle = (MethodHandle) ObjectMethods.bootstrap(l, "toString", MethodHandle.class,
            Point.class, "x;name;d", gs);
        System.out.println("handle: " + strHandle.type() + " " + strHandle.invokeWithArguments(r));

        // no components
        MethodHandle emptyStr = (MethodHandle) ObjectMethods.bootstrap(l, "toString", MethodHandle.class, Empty.class, "");
        MethodHandle emptyHash = (MethodHandle) ObjectMethods.bootstrap(l, "hashCode", MethodHandle.class, Empty.class, "");
        MethodHandle emptyEq = (MethodHandle) ObjectMethods.bootstrap(l, "equals", MethodHandle.class, Empty.class, "");
        System.out.println("empty: " + emptyStr.invokeWithArguments(new Empty()) + " " + emptyHash.invokeWithArguments(new Empty())
                           + " " + emptyEq.invokeWithArguments(new Empty(), new Empty()));

        // the getters' order
        MethodHandle la = l.findVirtual(Logged.class, "a", MethodType.methodType(int.class));
        MethodHandle lb = l.findVirtual(Logged.class, "b", MethodType.methodType(int.class));
        MethodHandle leq = (MethodHandle) ObjectMethods.bootstrap(l, "equals", MethodHandle.class, Logged.class, "a;b", la, lb);
        MethodHandle lhash = (MethodHandle) ObjectMethods.bootstrap(l, "hashCode", MethodHandle.class, Logged.class, "a;b", la, lb);
        MethodHandle lstr = (MethodHandle) ObjectMethods.bootstrap(l, "toString", MethodHandle.class, Logged.class, "a;b", la, lb);
        Logged g1 = new Logged(1, 2), g2 = new Logged(1, 3);
        log.setLength(0);
        System.out.println("order equals: " + leq.invokeWithArguments(g1, g2) + " " + log.toString().trim());
        log.setLength(0);
        System.out.println("order equals same: " + leq.invokeWithArguments(g1, new Logged(1, 2)) + " " + log.toString().trim());
        log.setLength(0);
        System.out.println("order hashCode: " + lhash.invokeWithArguments(g1) + " " + log.toString().trim());
        log.setLength(0);
        System.out.println("order toString: " + lstr.invokeWithArguments(g1) + " " + log.toString().trim());

        // ObjectMethods' argument checks
        bad("bad name", () -> ObjectMethods.bootstrap(l, "compareTo", MethodHandle.class, Point.class, "x;name;d", gs));
        bad("bad type", () -> ObjectMethods.bootstrap(l, "hashCode", MethodType.methodType(long.class, Point.class),
                                                      Point.class, "x;name;d", gs));
        bad("bad equals type", () -> ObjectMethods.bootstrap(l, "equals", MethodType.methodType(boolean.class, Point.class, Point.class),
                                                             Point.class, "x;name;d", gs));
        bad("names", () -> ObjectMethods.bootstrap(l, "toString", MethodHandle.class, Point.class, "x;name", gs));
        bad("type class", () -> ObjectMethods.bootstrap(l, "toString", String.class, Point.class, "x;name;d", gs));
        bad("null getter", () -> ObjectMethods.bootstrap(l, "toString", MethodHandle.class, Point.class, "x", (MethodHandle) null));
        bad("null name", () -> ObjectMethods.bootstrap(l, null, MethodHandle.class, Point.class, "", new MethodHandle[0]));

        // SwitchBootstraps.typeSwitch
        MethodType objectSwitch = MethodType.methodType(int.class, Object.class, int.class);
        Object[] labels = { "hello", String.class, 42, Integer.class, CharSequence.class, Number.class };
        CallSite ts = SwitchBootstraps.typeSwitch(l, "", objectSwitch, labels);
        MethodHandle t = ts.getTarget();
        System.out.println("typeSwitch type: " + t.type());
        Object[] targets = { "hello", "world", 42, 7, 'x', '*', new StringBuilder("sb"), 3L, 2.5, new Object(), null };
        for (int restart = 0; restart <= labels.length; restart += 2) {
            StringBuilder sb = new StringBuilder();
            for (Object o : targets) sb.append(sw(t, o, restart)).append(' ');
            System.out.println("restart " + restart + ": " + sb.toString().trim());
        }
        int exactIdx = (int) t.invokeExact((Object) "hello", 1);
        System.out.println("invokeExact: " + exactIdx);
        bad("restart out of range", () -> sw(t, "x", labels.length + 1));
        bad("restart negative", () -> sw(t, "x", -1));
        System.out.println("no labels: " + sw(SwitchBootstraps.typeSwitch(l, "", objectSwitch).getTarget(), "x", 0)
                           + " " + sw(SwitchBootstraps.typeSwitch(l, "", objectSwitch).getTarget(), null, 0));

        // a selector of a narrower type, labels of a hierarchy
        CallSite cs = SwitchBootstraps.typeSwitch(l, null, MethodType.methodType(int.class, CharSequence.class, int.class),
                                                  String.class, StringBuilder.class, CharSequence.class);
        StringBuilder sb2 = new StringBuilder();
        for (Object o : new Object[] { "s", new StringBuilder(), new StringBuffer(), null })
            sb2.append(sw(cs.getTarget(), o, 0)).append(' ');
        System.out.println("CharSequence selector: " + sb2.toString().trim());

        // a primitive selector and primitive class labels
        CallSite ints = SwitchBootstraps.typeSwitch(l, "", MethodType.methodType(int.class, int.class, int.class),
                                                    byte.class, char.class, int.class);
        StringBuilder sb3 = new StringBuilder();
        for (int v : new int[] { 5, 200, 70000, -1 }) sb3.append(sw(ints.getTarget(), v, 0)).append(' ');
        System.out.println("int selector: " + sb3.toString().trim());

        // typeSwitch's argument checks
        bad("illegal invocation type", () -> SwitchBootstraps.typeSwitch(l, "", MethodType.methodType(int.class, Object.class), "a"));
        bad("illegal return type", () -> SwitchBootstraps.typeSwitch(l, "", MethodType.methodType(long.class, Object.class, int.class), "a"));
        bad("null label", () -> SwitchBootstraps.typeSwitch(l, "", objectSwitch, "a", null));
        bad("Long label", () -> SwitchBootstraps.typeSwitch(l, "", objectSwitch, 1L));
        bad("Object label", () -> SwitchBootstraps.typeSwitch(l, "", objectSwitch, new Object()));
        bad("null labels", () -> SwitchBootstraps.typeSwitch(l, "", objectSwitch, (Object[]) null));

        // SwitchBootstraps.enumSwitch, on Thread.State (NEW RUNNABLE BLOCKED WAITING TIMED_WAITING TERMINATED)
        MethodType stateSwitch = MethodType.methodType(int.class, Thread.State.class, int.class);
        MethodHandle es = SwitchBootstraps.enumSwitch(l, "", stateSwitch, "WAITING", "NEW", "NOT_A_STATE", "TERMINATED").getTarget();
        for (int restart = 0; restart <= 4; restart++) {
            StringBuilder sb = new StringBuilder();
            for (Thread.State s : Thread.State.values()) sb.append(sw(es, s, restart)).append(' ');
            sb.append(sw(es, null, restart));
            System.out.println("enumSwitch restart " + restart + ": " + sb);
        }
        MethodHandle mixed = SwitchBootstraps.enumSwitch(l, "", stateSwitch, "BLOCKED", Thread.State.class).getTarget();
        StringBuilder sb4 = new StringBuilder();
        for (Thread.State s : Thread.State.values()) sb4.append(sw(mixed, s, 0)).append(sw(mixed, s, 1)).append(' ');
        System.out.println("enumSwitch mixed: " + sb4.toString().trim() + " null " + sw(mixed, null, 0));
        System.out.println("enumSwitch no labels: " + sw(SwitchBootstraps.enumSwitch(l, "", stateSwitch).getTarget(), Thread.State.NEW, 0));
        bad("enumSwitch null, restart 9", () -> sw(es, null, 9));
        bad("enumSwitch restart 9", () -> sw(es, Thread.State.NEW, 9));
        bad("mixed restart 9", () -> sw(mixed, Thread.State.NEW, 9));

        // enumSwitch's argument checks
        bad("not an enum", () -> SwitchBootstraps.enumSwitch(l, "", objectSwitch, "A"));
        bad("wrong Class label", () -> SwitchBootstraps.enumSwitch(l, "", stateSwitch, String.class));
        bad("Integer label", () -> SwitchBootstraps.enumSwitch(l, "", stateSwitch, 1));
        bad("empty name", () -> SwitchBootstraps.enumSwitch(l, "", stateSwitch, ""));
        bad("dotted name", () -> SwitchBootstraps.enumSwitch(l, "", stateSwitch, "a.b"));
        bad("null label", () -> SwitchBootstraps.enumSwitch(l, "", stateSwitch, "NEW", null));
    }
}
