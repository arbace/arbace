/*
 * @test
 * @summary java.lang.ClassValue (Java SE API): computeValue once per class, the value cached, remove and
 *          recomputation, a recursive remove from computeValue, a remove by another thread during a
 *          computation, an exception from computeValue, and concurrent gets agreeing on one value
 */
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.atomic.AtomicInteger;

public class ClassValues {
    static final AtomicInteger computed = new AtomicInteger();

    static final ClassValue<String> NAMES = new ClassValue<>() {
        @Override
        protected String computeValue(Class<?> type) {
            computed.incrementAndGet();
            return "v" + computed.get() + ":" + type.getSimpleName();
        }
    };

    public static void main(String[] args) throws Exception {
        // compute and cache
        String a = NAMES.get(String.class);
        String b = NAMES.get(String.class);
        System.out.println("cached: " + a + " " + (a == b) + " computed=" + computed.get());
        String c = NAMES.get(Integer.class);
        System.out.println("other class: " + c + " computed=" + computed.get());

        // remove, then the next get computes again
        NAMES.remove(String.class);
        String d = NAMES.get(String.class);
        System.out.println("after remove: " + d + " " + (a == d) + " computed=" + computed.get());
        NAMES.remove(Long.class); // no value: nothing happens
        System.out.println("Integer kept: " + (NAMES.get(Integer.class) == c) + " computed=" + computed.get());

        // null
        try {
            NAMES.get(null);
            System.out.println("get(null): no exception");
        } catch (NullPointerException e) {
            System.out.println("get(null): NullPointerException");
        }
        try {
            NAMES.remove(null);
            System.out.println("remove(null): no exception");
        } catch (NullPointerException e) {
            System.out.println("remove(null): NullPointerException");
        }

        // a null value is a value
        AtomicInteger nulls = new AtomicInteger();
        ClassValue<Object> nothing = new ClassValue<>() {
            @Override
            protected Object computeValue(Class<?> type) {
                nulls.incrementAndGet();
                return null;
            }
        };
        System.out.println("null value: " + nothing.get(Object.class) + " " + nothing.get(Object.class) + " computed=" + nulls.get());

        // a recursive remove from computeValue is a no-op: the value is still associated
        AtomicInteger recursive = new AtomicInteger();
        ClassValue<Integer>[] self = new ClassValue[1];
        self[0] = new ClassValue<>() {
            @Override
            protected Integer computeValue(Class<?> type) {
                self[0].remove(type);
                return recursive.incrementAndGet();
            }
        };
        System.out.println("recursive remove: " + self[0].get(Runnable.class) + " " + self[0].get(Runnable.class)
                           + " computed=" + recursive.get());

        // a recursive get for the same class: the inner value is the one associated
        AtomicInteger depth = new AtomicInteger();
        ClassValue<String>[] rec = new ClassValue[1];
        rec[0] = new ClassValue<>() {
            @Override
            protected String computeValue(Class<?> type) {
                int n = depth.incrementAndGet();
                if (n == 1) {
                    String inner = rec[0].get(type);
                    return "outer(" + inner + ")";
                }
                return "inner" + n;
            }
        };
        System.out.println("recursive get: " + rec[0].get(Thread.class) + " then " + rec[0].get(Thread.class));

        // an exception from computeValue: nothing associated, the next get computes again
        AtomicInteger tries = new AtomicInteger();
        ClassValue<String> failing = new ClassValue<>() {
            @Override
            protected String computeValue(Class<?> type) {
                if (tries.incrementAndGet() == 1) throw new IllegalStateException("first try fails");
                return "ok after " + tries.get();
            }
        };
        try {
            failing.get(Number.class);
        } catch (IllegalStateException e) {
            System.out.println("exception: " + e.getMessage());
        }
        System.out.println("retry: " + failing.get(Number.class) + ", " + failing.get(Number.class));

        // a remove by another thread during a computation: the computed value is discarded and computed again
        CountDownLatch entered = new CountDownLatch(1);
        CountDownLatch removed = new CountDownLatch(1);
        AtomicInteger runs = new AtomicInteger();
        ClassValue<String> slow = new ClassValue<>() {
            @Override
            protected String computeValue(Class<?> type) {
                int n = runs.incrementAndGet();
                if (n == 1) {
                    entered.countDown();
                    try {
                        removed.await();
                    } catch (InterruptedException e) {
                        throw new RuntimeException(e);
                    }
                }
                return "run" + n;
            }
        };
        String[] got = new String[1];
        Thread t = new Thread(() -> got[0] = slow.get(Double.class));
        t.start();
        entered.await();
        slow.remove(Double.class);
        removed.countDown();
        t.join();
        System.out.println("remove during compute: " + got[0] + " runs=" + runs.get() + " now " + slow.get(Double.class));

        // concurrent gets: every thread sees the same value
        AtomicInteger made = new AtomicInteger();
        ClassValue<Object> shared = new ClassValue<>() {
            @Override
            protected Object computeValue(Class<?> type) {
                made.incrementAndGet();
                return new Object();
            }
        };
        int n = 8;
        CountDownLatch start = new CountDownLatch(1);
        Object[] seen = new Object[n];
        List<Thread> threads = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            int k = i;
            Thread th = new Thread(() -> {
                try {
                    start.await();
                } catch (InterruptedException e) {
                    throw new RuntimeException(e);
                }
                for (int j = 0; j < 1000; j++) {
                    Object v = shared.get(Character.class);
                    if (seen[k] == null) seen[k] = v;
                    else if (seen[k] != v) seen[k] = "differs";
                }
            });
            threads.add(th);
            th.start();
        }
        start.countDown();
        for (Thread th : threads) th.join();
        boolean same = true;
        for (Object v : seen) same &= (v == seen[0]) && v != null;
        System.out.println("concurrent: same=" + same + " final=" + (shared.get(Character.class) == seen[0])
                           + " computed at least once=" + (made.get() >= 1));
    }
}
