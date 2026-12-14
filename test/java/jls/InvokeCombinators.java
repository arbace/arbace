/*
 * @test
 * @summary java.lang.invoke's loops, tableSwitch, dropArgumentsToMatch and VarHandle's combinators (JB4,
 *          doc/go/J2G-SPEC.md section 8.5, "As built: JB4"), called as library methods: the generic loop's clauses,
 *          whileLoop, doWhileLoop, both countedLoops and iteratedLoop with their checks; table switches over their cases
 *          and fallback; argument lists matched by dropping; var handles whose values are filtered (with and without
 *          extra coordinates) and whose coordinates are filtered, inserted, permuted, collected and dropped, every
 *          kind of access mode through them, their types, their refusals and the filters' checked exceptions. Each
 *          line a check's value, or the class of the exception it threw (with its message where the check asks)
 */
import java.io.IOException;
import java.lang.invoke.MethodHandle;
import java.lang.invoke.MethodHandles;
import java.lang.invoke.MethodType;
import java.lang.invoke.VarHandle;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Iterator;
import java.util.List;

public class InvokeCombinators {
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

    /** The value, or the exception's class and message. */
    static void tm(String name, Check c) {
        String v;
        try {
            v = String.valueOf(c.run());
        } catch (Throwable e) {
            v = e.getClass().getSimpleName() + " " + e.getMessage();
        }
        System.out.println(name + ": " + v);
    }

    static final MethodHandles.Lookup L = MethodHandles.lookup();

    static MethodHandle st(String name, Class<?> r, Class<?>... ps) throws Throwable {
        return L.findStatic(InvokeCombinators.class, name, MethodType.methodType(r, ps));
    }

    // the loops' clauses
    static int zero() { return 0; }
    static int one() { return 1; }
    static int inc(int i) { return i + 1; }
    static int mul(int acc, int i) { return acc * i; }
    static int incAcc(int acc, int i) { return i + 1; }
    static boolean below(int acc, int i, int n) { return i <= n; }
    static boolean lessThan(int i, int n) { return i < n; }
    static int fact(int acc, int i, int n) { return acc; }
    static int initN(int n) { return n; }
    static int step(int k, int n) { return k - 1; }
    static boolean positive(int k, int n) { return k > 0; }
    static int sumBody(int s, int i) { return s + i; }
    static int sumBodyN(int s, int i, int n) { return s + i * n; }
    static int start(int n) { return 2; }
    static int end(int n) { return n; }
    static StringBuilder log = new StringBuilder();
    static void logBody(int i) { log.append(i).append(';'); }
    static String concat(String acc, String s) { return acc + s; }
    static String emptyS() { return ""; }
    static void sink(String s) { log.append(s).append(','); }
    static int count(int c) { return c + 1; }
    static boolean countPred(int c) { return c < 5; }

    // the table switch's cases
    static String c0(int i, String s) { return "zero " + s; }
    static String c1(int i, String s) { return "one " + s; }
    static String fb(int i, String s) { return "fallback " + i + " " + s; }

    // the combinators' filters
    static int parse(String s) { return Integer.parseInt(s); }
    static String show(int v) { return "#" + v; }
    static int parseR(int radix, String s) { return Integer.parseInt(s, radix); }
    static String showR(int radix, int v) { return Integer.toString(v, radix); }
    static int len(String s) { return s.length(); }
    static Holder pick(Holder[] hs, int i) { return hs[i]; }
    static int sum2(int a, int b) { return a + b; }
    static int throwsChecked(String s) throws IOException { throw new IOException(s); }
    static String throwsUnchecked(int v) { throw new IllegalArgumentException("bad " + v); }

    static class Holder {
        int v;
        long w;
        String s;
        Holder(int v) { this.v = v; }
    }

    static void loops() throws Throwable {
        // the generic loop: n! by (acc, i) clauses
        MethodHandle[] accClause = { st("one", int.class), st("mul", int.class, int.class, int.class) };
        MethodHandle[] iClause = { st("one", int.class), st("incAcc", int.class, int.class, int.class),
                                   st("below", boolean.class, int.class, int.class, int.class),
                                   st("fact", int.class, int.class, int.class, int.class) };
        MethodHandle factorial = MethodHandles.loop(accClause, iClause);
        t("loop type", () -> factorial.type());
        t("loop 5!", () -> (int) factorial.invokeExact(5));
        t("loop 0!", () -> (int) factorial.invokeExact(0));
        t("loop 10!", () -> (int) factorial.invoke(10));
        tm("loop no clauses", () -> MethodHandles.loop());
        tm("loop null clause", () -> MethodHandles.loop((MethodHandle[]) null));
        tm("loop too long", () -> MethodHandles.loop(new MethodHandle[5]));
        tm("loop no predicate", () -> MethodHandles.loop(new MethodHandle[] { st("one", int.class) }));
        tm("loop init and step differ", () -> MethodHandles.loop(new MethodHandle[] {
                st("one", int.class), MethodHandles.identity(long.class), null }));
        // the loop counter only
        MethodHandle counter = MethodHandles.loop(new MethodHandle[] {
                st("zero", int.class), st("count", int.class, int.class), st("countPred", boolean.class, int.class) });
        t("loop counter type", () -> counter.type());
        t("loop counter", () -> (int) counter.invokeExact());
        // an omitted fini: the loop type's default value (clause 0 exits without one, clause 1's fini makes the type int)
        MethodHandle omitted = MethodHandles.loop(new MethodHandle[] {
                st("zero", int.class), st("count", int.class, int.class), st("countPred", boolean.class, int.class) },
                new MethodHandle[] { null, null, null, st("count", int.class, int.class) });
        t("loop omitted fini type", () -> omitted.type());
        t("loop omitted fini", () -> (int) omitted.invokeExact());
        // whileLoop: sum of n-1 .. 1 by (k, n)
        MethodHandle wl = MethodHandles.whileLoop(st("initN", int.class, int.class),
                                                  st("positive", boolean.class, int.class, int.class),
                                                  st("step", int.class, int.class, int.class));
        t("whileLoop type", () -> wl.type());
        t("whileLoop 3", () -> (int) wl.invokeExact(3));
        MethodHandle dwl = MethodHandles.doWhileLoop(st("initN", int.class, int.class),
                                                     st("step", int.class, int.class, int.class),
                                                     st("positive", boolean.class, int.class, int.class));
        t("doWhileLoop 3", () -> (int) dwl.invokeExact(3));
        t("doWhileLoop 0", () -> (int) dwl.invokeExact(0));
        MethodHandle wl0 = MethodHandles.whileLoop(null, st("positive", boolean.class, int.class, int.class),
                                                   st("step", int.class, int.class, int.class));
        t("whileLoop no init", () -> (int) wl0.invokeExact(3));
        tm("whileLoop bad body", () -> MethodHandles.whileLoop(null, st("positive", boolean.class, int.class, int.class),
                                                               st("initN", int.class, int.class).asType(
                                                                       MethodType.methodType(long.class, int.class))));
        tm("whileLoop bad pred", () -> MethodHandles.whileLoop(null, st("countPred", boolean.class, int.class),
                                                               st("step", int.class, int.class, int.class)));
        tm("whileLoop null pred", () -> MethodHandles.whileLoop(null, null, st("step", int.class, int.class, int.class)));
        // countedLoop: a sum of 0..n-1, a void body, a range
        MethodHandle cl = MethodHandles.countedLoop(MethodHandles.identity(int.class), st("zero", int.class),
                                                    st("sumBody", int.class, int.class, int.class));
        t("countedLoop type", () -> cl.type());
        t("countedLoop 5", () -> (int) cl.invokeExact(5));
        t("countedLoop -1", () -> (int) cl.invokeExact(-1));
        MethodHandle clv = MethodHandles.countedLoop(MethodHandles.identity(int.class), null, st("logBody", void.class, int.class));
        t("countedLoop void", () -> { log.setLength(0); clv.invokeExact(4); return log; });
        MethodHandle clr = MethodHandles.countedLoop(st("start", int.class, int.class), st("end", int.class, int.class),
                                                     null, st("sumBodyN", int.class, int.class, int.class, int.class));
        t("countedLoop range type", () -> clr.type());
        t("countedLoop range 5", () -> (int) clr.invokeExact(5));
        tm("countedLoop long", () -> MethodHandles.countedLoop(MethodHandles.identity(long.class), null,
                                                               st("logBody", void.class, int.class)));
        tm("countedLoop bad body", () -> MethodHandles.countedLoop(MethodHandles.identity(int.class), null,
                                                                   st("concat", String.class, String.class, String.class)));
        // iteratedLoop: over an Iterable, with an iterator handle, with a void body
        MethodHandle il = MethodHandles.iteratedLoop(null, st("emptyS", String.class),
                                                     st("concat", String.class, String.class, String.class));
        t("iteratedLoop type", () -> il.type());
        t("iteratedLoop", () -> (String) il.invoke(List.of("a", "b", "c")));
        MethodHandle iter = L.findVirtual(List.class, "iterator", MethodType.methodType(Iterator.class));
        MethodHandle il2 = MethodHandles.iteratedLoop(iter, null, st("sink", void.class, String.class));
        t("iteratedLoop iterator type", () -> il2.type());
        t("iteratedLoop iterator", () -> { log.setLength(0); il2.invoke(Arrays.asList("x", "y")); return log; });
        tm("iteratedLoop not Iterator", () -> MethodHandles.iteratedLoop(MethodHandles.identity(String.class), null,
                                                                         st("sink", void.class, String.class)));
        tm("iteratedLoop bad body", () -> MethodHandles.iteratedLoop(null, null, st("one", int.class)));
    }

    static void switches() throws Throwable {
        MethodHandle ts = MethodHandles.tableSwitch(st("fb", String.class, int.class, String.class),
                                                    st("c0", String.class, int.class, String.class),
                                                    st("c1", String.class, int.class, String.class));
        t("tableSwitch type", () -> ts.type());
        for (int i = -1; i <= 2; i++) {
            int k = i;
            t("tableSwitch " + i, () -> (String) ts.invokeExact(k, "s"));
        }
        tm("tableSwitch no cases", () -> MethodHandles.tableSwitch(st("fb", String.class, int.class, String.class)));
        tm("tableSwitch not int", () -> MethodHandles.tableSwitch(MethodHandles.identity(String.class),
                                                                  MethodHandles.identity(String.class)));
        tm("tableSwitch types differ", () -> MethodHandles.tableSwitch(st("fb", String.class, int.class, String.class),
                                                                       st("inc", int.class, int.class)).type());
        t("tableSwitch null", () -> MethodHandles.tableSwitch(null, st("c0", String.class, int.class, String.class)));
        t("tableSwitch null case", () -> MethodHandles.tableSwitch(st("fb", String.class, int.class, String.class),
                                                                   (MethodHandle) null));
    }

    static void drops() throws Throwable {
        MethodHandle cat = st("concat", String.class, String.class, String.class);
        List<Class<?>> nt = List.of(int.class, String.class, String.class, long.class);
        MethodHandle d1 = MethodHandles.dropArgumentsToMatch(cat, 0, nt, 1);
        t("dropArgumentsToMatch type", () -> d1.type());
        t("dropArgumentsToMatch", () -> (String) d1.invokeExact(1, "a", "b", 2L));
        MethodHandle d2 = MethodHandles.dropArgumentsToMatch(cat, 1, List.of(String.class, double.class), 0);
        t("dropArgumentsToMatch skip type", () -> d2.type());
        t("dropArgumentsToMatch skip", () -> (String) d2.invokeExact("p", "q", 1.5));
        t("dropArgumentsToMatch same", () -> MethodHandles.dropArgumentsToMatch(cat, 0, List.of(String.class, String.class), 0) == cat);
        tm("dropArgumentsToMatch mismatch", () -> MethodHandles.dropArgumentsToMatch(cat, 0, List.of(int.class), 0));
        tm("dropArgumentsToMatch skip", () -> MethodHandles.dropArgumentsToMatch(cat, 3, nt, 0));
        tm("dropArgumentsToMatch pos", () -> MethodHandles.dropArgumentsToMatch(cat, 0, nt, 5));
        tm("dropArgumentsToMatch void", () -> MethodHandles.dropArgumentsToMatch(cat, 0, List.of(void.class), 0));
        t("dropArgumentsToMatch null", () -> MethodHandles.dropArgumentsToMatch(cat, 0, null, 0));
    }

    static void combinators() throws Throwable {
        VarHandle vh = L.findVarHandle(Holder.class, "v", int.class);
        VarHandle arr = MethodHandles.arrayElementVarHandle(int[].class);
        MethodHandle parse = st("parse", int.class, String.class), show = st("show", String.class, int.class);

        // filterValue: the variable seen as a String
        VarHandle fv = MethodHandles.filterValue(vh, parse, show);
        t("filterValue", () -> fv);
        t("filterValue varType", () -> fv.varType());
        t("filterValue coordinates", () -> fv.coordinateTypes());
        t("filterValue exact", () -> fv.hasInvokeExactBehavior());
        t("filterValue desc", () -> fv.describeConstable().isPresent());
        Holder h = new Holder(7);
        t("filterValue get", () -> (String) fv.get(h));
        t("filterValue set", () -> { fv.set(h, "12"); return h.v; });
        t("filterValue getAndAdd", () -> (String) fv.getAndAdd(h, "3") + " " + h.v);
        t("filterValue getAndSet", () -> (String) fv.getAndSet(h, "40") + " " + h.v);
        t("filterValue cas", () -> (boolean) fv.compareAndSet(h, "40", "41") + " " + h.v);
        t("filterValue cas fails", () -> (boolean) fv.compareAndSet(h, "40", "42") + " " + h.v);
        t("filterValue cae", () -> (String) fv.compareAndExchange(h, "41", "50") + " " + h.v);
        t("filterValue getAndBitwiseOr", () -> (String) fv.getAndBitwiseOr(h, "1") + " " + h.v);
        t("filterValue volatile", () -> { fv.setVolatile(h, "9"); return (String) fv.getVolatile(h); });
        t("filterValue bad value", () -> { fv.set(h, "x"); return h.v; });
        t("filterValue wrong type", () -> { fv.set(h, 3); return h.v; });
        t("filterValue accessModeType", () -> fv.accessModeType(VarHandle.AccessMode.COMPARE_AND_EXCHANGE));
        t("filterValue toMethodHandle", () -> (String) fv.toMethodHandle(VarHandle.AccessMode.GET).invokeExact(h));
        VarHandle fvx = fv.withInvokeExactBehavior();
        t("filterValue withInvokeExact", () -> fvx.hasInvokeExactBehavior());
        t("filterValue exact get", () -> (String) fvx.get(h));
        t("filterValue exact mismatch", () -> (Object) fvx.get(h));
        // with an extra coordinate: the radix
        VarHandle fr = MethodHandles.filterValue(arr, st("parseR", int.class, int.class, String.class),
                                                 st("showR", String.class, int.class, int.class));
        int[] a = { 255, 8 };
        t("filterValue radix coordinates", () -> fr.coordinateTypes());
        t("filterValue radix get", () -> (String) fr.get(a, 0, 16));
        t("filterValue radix set", () -> { fr.set(a, 1, 2, "1010"); return a[1]; });
        t("filterValue radix getAndAdd", () -> (String) fr.getAndAdd(a, 1, 8, "7") + " " + a[1]);
        t("filterValue radix cas", () -> (boolean) fr.compareAndSet(a, 0, 16, "ff", "10") + " " + a[0]);
        t("filterValue radix cae", () -> (String) fr.compareAndExchange(a, 0, 2, "10000", "1") + " " + a[0]);
        t("filterValue radix bounds", () -> (String) fr.get(a, 2, 10));
        // the refusals
        tm("filterValue arity", () -> MethodHandles.filterValue(vh, parse, st("showR", String.class, int.class, int.class)));
        tm("filterValue types", () -> MethodHandles.filterValue(vh, parse, st("len", int.class, String.class)));
        tm("filterValue target type", () -> MethodHandles.filterValue(L.findVarHandle(Holder.class, "w", long.class), parse, show));
        tm("filterValue checked", () -> MethodHandles.filterValue(vh, st("throwsChecked", int.class, String.class), show));
        t("filterValue null", () -> MethodHandles.filterValue(vh, null, show));
        VarHandle ft = MethodHandles.filterValue(vh, parse, st("throwsUnchecked", String.class, int.class));
        tm("filterValue unchecked thrown", () -> (String) ft.get(h));
        MethodHandle thrower = MethodHandles.throwException(int.class, IOException.class);
        MethodHandle checkedTo = MethodHandles.foldArguments(MethodHandles.dropArguments(thrower, 1, String.class),
                                                             L.findConstructor(IOException.class,
                                                                     MethodType.methodType(void.class, String.class)));
        VarHandle fc = MethodHandles.filterValue(vh, checkedTo, show);
        tm("filterValue checked thrown", () -> { fc.set(h, "boom"); return h.v; });
        t("filterValue checked cause", () -> {
            try {
                fc.set(h, "boom");
                return "none";
            } catch (IllegalStateException e) {
                return e.getCause().getClass().getSimpleName() + " " + e.getCause().getMessage();
            }
        });
        VarHandle bv = MethodHandles.filterValue(MethodHandles.byteArrayViewVarHandle(int[].class, java.nio.ByteOrder.LITTLE_ENDIAN),
                                                 parse, show);
        t("filterValue view supports get", () -> bv.isAccessModeSupported(VarHandle.AccessMode.GET));
        t("filterValue view supports cas", () -> bv.isAccessModeSupported(VarHandle.AccessMode.COMPARE_AND_SET));
        t("filterValue view cas", () -> (boolean) bv.compareAndSet(new byte[8], 0, "0", "1"));

        // filterCoordinates: the receiver from an array of holders and an index
        Holder[] hs = { new Holder(1), new Holder(2) };
        MethodHandle first = MethodHandles.insertArguments(MethodHandles.arrayElementGetter(Holder[].class), 1, 0)
                                          .asType(MethodType.methodType(Holder.class, Holder[].class));
        VarHandle fcv = MethodHandles.filterCoordinates(vh, 0, first);
        t("filterCoordinates coordinates", () -> fcv.coordinateTypes());
        t("filterCoordinates get", () -> (int) fcv.get(hs));
        t("filterCoordinates getAndAdd", () -> (int) fcv.getAndAdd(hs, 10) + " " + hs[0].v);
        VarHandle fca = MethodHandles.filterCoordinates(arr, 1, st("len", int.class, String.class));
        t("filterCoordinates index", () -> (int) fca.get(a, "x"));
        t("filterCoordinates index set", () -> { fca.set(a, "xx", 5); return Arrays.toString(a); });
        t("filterCoordinates none", () -> MethodHandles.filterCoordinates(vh, 0) == vh);
        tm("filterCoordinates pos", () -> MethodHandles.filterCoordinates(vh, 1, first));
        tm("filterCoordinates too many", () -> MethodHandles.filterCoordinates(arr, 1, parse, parse));
        tm("filterCoordinates type", () -> MethodHandles.filterCoordinates(arr, 1, show));
        tm("filterCoordinates arity", () -> MethodHandles.filterCoordinates(arr, 1, st("sum2", int.class, int.class, int.class)));

        // insertCoordinates
        VarHandle ia = MethodHandles.insertCoordinates(arr, 0, (Object) a);
        t("insertCoordinates coordinates", () -> ia.coordinateTypes());
        t("insertCoordinates get", () -> (int) ia.get(1));
        t("insertCoordinates cas", () -> (boolean) ia.compareAndSet(1, 5, 6) + " " + a[1]);
        VarHandle ib = MethodHandles.insertCoordinates(arr, 0, a, 0);
        t("insertCoordinates both", () -> ib.coordinateTypes() + " " + (int) ib.get());
        VarHandle iw = MethodHandles.insertCoordinates(arr, 1, (short) 1);
        t("insertCoordinates widened", () -> (int) iw.get(a));
        tm("insertCoordinates long", () -> MethodHandles.insertCoordinates(arr, 1, 1L));
        tm("insertCoordinates type", () -> MethodHandles.insertCoordinates(arr, 0, "no"));
        tm("insertCoordinates pos", () -> MethodHandles.insertCoordinates(arr, 2, 1));
        tm("insertCoordinates too many", () -> MethodHandles.insertCoordinates(arr, 1, 1, 2));
        t("insertCoordinates none", () -> MethodHandles.insertCoordinates(arr, 1) == arr);

        // permuteCoordinates: (int, int[]) and a duplicated coordinate
        VarHandle pa = MethodHandles.permuteCoordinates(arr, List.of(int.class, int[].class), 1, 0);
        t("permuteCoordinates coordinates", () -> pa.coordinateTypes());
        t("permuteCoordinates get", () -> (int) pa.get(0, a));
        t("permuteCoordinates cae", () -> (int) pa.compareAndExchange(0, a, a[0], 99) + " " + a[0]);
        t("permuteCoordinates accessModeType", () -> pa.accessModeType(VarHandle.AccessMode.GET_AND_ADD));
        tm("permuteCoordinates length", () -> MethodHandles.permuteCoordinates(arr, List.of(int.class, int[].class), 1));
        tm("permuteCoordinates index", () -> MethodHandles.permuteCoordinates(arr, List.of(int.class, int[].class), 1, 2));
        tm("permuteCoordinates types", () -> MethodHandles.permuteCoordinates(arr, List.of(int.class, int[].class), 0, 1));

        // collectCoordinates: the index as a sum, the receiver picked
        VarHandle ca = MethodHandles.collectCoordinates(arr, 1, st("sum2", int.class, int.class, int.class));
        t("collectCoordinates coordinates", () -> ca.coordinateTypes());
        t("collectCoordinates get", () -> (int) ca.get(a, 0, 1));
        t("collectCoordinates getAndAdd", () -> (int) ca.getAndAdd(a, 1, 0, 1) + " " + a[1]);
        VarHandle cr = MethodHandles.collectCoordinates(vh, 0, st("pick", Holder.class, Holder[].class, int.class));
        t("collectCoordinates receiver", () -> (int) cr.get(hs, 1));
        tm("collectCoordinates void", () -> MethodHandles.collectCoordinates(arr, 1, st("logBody", void.class, int.class)));
        tm("collectCoordinates type", () -> MethodHandles.collectCoordinates(arr, 1, show));
        tm("collectCoordinates pos", () -> MethodHandles.collectCoordinates(arr, 2, parse));

        // dropCoordinates
        VarHandle da = MethodHandles.dropCoordinates(arr, 1, String.class, long.class);
        t("dropCoordinates coordinates", () -> da.coordinateTypes());
        t("dropCoordinates get", () -> (int) da.get(a, "ignored", 5L, 0));
        t("dropCoordinates set", () -> { da.setRelease(a, null, 0L, 1, 77); return a[1]; });
        t("dropCoordinates none", () -> MethodHandles.dropCoordinates(arr, 1) == arr);
        tm("dropCoordinates pos", () -> MethodHandles.dropCoordinates(arr, 3, String.class));

        // combined: a final field through a combinator stays read-only
        VarHandle fin = L.findStaticVarHandle(InvokeCombinators.class, "FINAL", int.class);
        VarHandle fd = MethodHandles.dropCoordinates(fin, 0, String.class);
        t("combined final get", () -> (int) fd.get("x"));
        t("combined final set supported", () -> fd.isAccessModeSupported(VarHandle.AccessMode.SET));
        t("combined final set", () -> { fd.set("x", 2); return FINAL; });
        VarHandle chain = MethodHandles.filterValue(MethodHandles.insertCoordinates(arr, 0, (Object) a), parse, show);
        t("combined chain", () -> chain + " " + (String) chain.get(1));
    }

    static final int FINAL = 1;

    public static void main(String[] args) throws Throwable {
        loops();
        switches();
        drops();
        combinators();
    }
}
