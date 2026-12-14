// A37 of the G4 case study (Ghidra's commons-lang3 ClassUtils$1 calls AtomicReference.getAndUpdate; doc/go/JRT-NOTES.md,
// "As built: G4's A37"): the family getAndUpdate, updateAndGet, getAndAccumulate and accumulateAndGet on AtomicInteger, AtomicLong,
// AtomicReference, AtomicIntegerArray, AtomicLongArray, AtomicReferenceArray, and the field updaters, their results (the previous or the
// next value), a function called again only for a retry under contention, a null function a NullPointerException; and
// LongAdder, DoubleAdder, LongAccumulator, DoubleAccumulator, AtomicBoolean's and AtomicMarkableReference's neighbours. Prints "ok".
package jrtg4;

import java.util.concurrent.*;
import java.util.concurrent.atomic.*;

public class Atomics {
    static int fails;

    static void check(boolean ok, String what) {
        if (!ok) {
            fails++;
            System.out.println("FAIL: " + what);
        }
    }

    interface Body {
        void run() throws Exception;
    }

    static boolean npe(Body b) {
        try {
            b.run();
            return false;
        } catch (NullPointerException e) {
            return true;
        } catch (Throwable t) {
            return false;
        }
    }

    volatile int vi = 1;
    volatile long vl = 1;
    volatile String vs = "a";

    public static void main(String[] args) throws Exception {
        AtomicInteger ai = new AtomicInteger(3);
        check(ai.getAndUpdate(x -> x * 2) == 3 && ai.get() == 6, "AtomicInteger.getAndUpdate");
        check(ai.updateAndGet(x -> x * 2) == 12, "AtomicInteger.updateAndGet");
        check(ai.getAndAccumulate(5, Integer::sum) == 12 && ai.get() == 17, "AtomicInteger.getAndAccumulate");
        check(ai.accumulateAndGet(3, Math::max) == 17, "AtomicInteger.accumulateAndGet");
        AtomicLong al = new AtomicLong(3);
        check(al.getAndUpdate(x -> x + 1) == 3 && al.updateAndGet(x -> x + 1) == 5, "AtomicLong update");
        check(al.getAndAccumulate(5, Long::sum) == 5 && al.accumulateAndGet(5, Long::sum) == 15, "AtomicLong accumulate");
        AtomicReference<String> ar = new AtomicReference<>("a");
        check(ar.getAndUpdate(s -> s + "!").equals("a") && ar.get().equals("a!"), "AtomicReference.getAndUpdate");
        check(ar.updateAndGet(s -> s + "!").equals("a!!"), "AtomicReference.updateAndGet");
        check(ar.getAndAccumulate("x", String::concat).equals("a!!") && ar.get().equals("a!!x"), "AtomicReference.getAndAccumulate");
        check(ar.accumulateAndGet("y", String::concat).equals("a!!xy"), "AtomicReference.accumulateAndGet");
        check(npe(() -> ar.getAndUpdate(null)) && npe(() -> ar.updateAndGet(null)) && npe(() -> ar.getAndAccumulate("a", null))
                && npe(() -> ar.accumulateAndGet("a", null)), "AtomicReference: a null function");
        check(npe(() -> ai.getAndUpdate(null)) && npe(() -> al.accumulateAndGet(1, null)), "numbers: a null function");

        AtomicIntegerArray aia = new AtomicIntegerArray(new int[] {1, 2, 3});
        check(aia.getAndUpdate(1, x -> x * 10) == 2 && aia.updateAndGet(1, x -> x + 1) == 21
                && aia.getAndAccumulate(2, 4, Integer::sum) == 3 && aia.accumulateAndGet(2, 4, Integer::sum) == 11, "AtomicIntegerArray family");
        AtomicLongArray ala = new AtomicLongArray(new long[] {1, 2});
        check(ala.getAndUpdate(0, x -> x + 9) == 1 && ala.updateAndGet(0, x -> x * 2) == 20
                && ala.getAndAccumulate(1, 5, Long::sum) == 2 && ala.accumulateAndGet(1, 5, Long::sum) == 12, "AtomicLongArray family");
        AtomicReferenceArray<String> ara = new AtomicReferenceArray<>(new String[] {"a", "b"});
        check(ara.getAndUpdate(0, s -> s + s).equals("a") && ara.updateAndGet(0, s -> s + "!").equals("aa!")
                && ara.getAndAccumulate(1, "c", String::concat).equals("b") && ara.accumulateAndGet(1, "d", String::concat).equals("bcd"),
                "AtomicReferenceArray family");

        Atomics o = new Atomics();
        AtomicIntegerFieldUpdater<Atomics> fi = AtomicIntegerFieldUpdater.newUpdater(Atomics.class, "vi");
        AtomicLongFieldUpdater<Atomics> fl = AtomicLongFieldUpdater.newUpdater(Atomics.class, "vl");
        AtomicReferenceFieldUpdater<Atomics, String> fs = AtomicReferenceFieldUpdater.newUpdater(Atomics.class, String.class, "vs");
        check(fi.getAndUpdate(o, x -> x + 1) == 1 && fi.updateAndGet(o, x -> x + 1) == 3 && fi.getAndAccumulate(o, 4, Integer::sum) == 3
                && fi.accumulateAndGet(o, 4, Integer::sum) == 11, "AtomicIntegerFieldUpdater family");
        check(fl.getAndUpdate(o, x -> x + 1) == 1 && fl.updateAndGet(o, x -> x + 1) == 3 && fl.getAndAccumulate(o, 4, Long::sum) == 3
                && fl.accumulateAndGet(o, 4, Long::sum) == 11, "AtomicLongFieldUpdater family");
        check(fs.getAndUpdate(o, s -> s + "1").equals("a") && fs.updateAndGet(o, s -> s + "2").equals("a12")
                && fs.getAndAccumulate(o, "3", String::concat).equals("a12") && fs.accumulateAndGet(o, "4", String::concat).equals("a1234"),
                "AtomicReferenceFieldUpdater family");

        // under contention: every update applied once
        AtomicReference<Integer> cr = new AtomicReference<>(0);
        AtomicInteger calls = new AtomicInteger();
        ExecutorService pool = Executors.newFixedThreadPool(8);
        CountDownLatch done = new CountDownLatch(8);
        for (int t = 0; t < 8; t++) {
            pool.execute(() -> {
                for (int i = 0; i < 2000; i++) cr.getAndUpdate(v -> { calls.incrementAndGet(); return v + 1; });
                done.countDown();
            });
        }
        done.await();
        pool.shutdown();
        check(cr.get() == 16000 && calls.get() >= 16000, "contended AtomicReference.getAndUpdate: " + cr.get() + " (" + calls.get() + " calls)");

        LongAdder la = new LongAdder();
        la.add(5);
        la.increment();
        DoubleAdder da = new DoubleAdder();
        da.add(1.5);
        LongAccumulator lacc = new LongAccumulator(Long::max, Long.MIN_VALUE);
        lacc.accumulate(3);
        lacc.accumulate(9);
        DoubleAccumulator dacc = new DoubleAccumulator(Double::sum, 0);
        dacc.accumulate(1.25);
        dacc.accumulate(2.5);
        check(la.sum() == 6 && da.sum() == 1.5 && lacc.get() == 9 && dacc.get() == 3.75, "adders and accumulators");
        AtomicMarkableReference<String> mr = new AtomicMarkableReference<>("a", false);
        String cur = mr.getReference();
        check(mr.compareAndSet(cur, "b", false, true) && mr.isMarked() && mr.getReference().equals("b"), "AtomicMarkableReference");
        AtomicStampedReference<String> sr = new AtomicStampedReference<>("a", 1);
        cur = sr.getReference();
        check(sr.compareAndSet(cur, "b", 1, 2) && sr.getStamp() == 2, "AtomicStampedReference");
        check(fails == 0, "no failures");
        System.out.println(fails == 0 ? "ok" : "FAILED " + fails);
        if (fails != 0) System.exit(1);
    }
}
