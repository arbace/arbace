// A33 of the Ghidra case study's G4 plan (doc/go/JRT-NOTES.md, "As built: G4's A33"): thread pools and daemon threads
// at the end of a program, as Ghidra's analysis pool, XML parser's pool, GTimer and log4j's scheduler leave them: pools
// and timers of daemon threads never shut down, a daemon thread blocked forever, a pool of non-daemon threads shut
// down without waiting, and a non-daemon thread still running when main returns. The program ends when the non-daemon
// threads have ended, the shutdown hook runs, the status is 0, the daemon threads are not waited for.
// Run as the program's main (test/jrt/g4/check daemons): the same output, in the same order, on the JDK.
package jrtg4;

import java.util.*;
import java.util.concurrent.*;
import java.util.concurrent.atomic.*;

public class Daemons {
    static void say(String s) {
        System.out.println(s);
        System.out.flush();
    }

    public static void main(String[] args) throws Exception {
        AtomicInteger n = new AtomicInteger();
        ThreadFactory daemons = r -> {
            Thread t = new Thread(r, "Analysis-pool-" + n.incrementAndGet());
            t.setDaemon(true);
            return t;
        };
        Runtime.getRuntime().addShutdownHook(new Thread(() -> say("hook ran"), "hook"));

        // a pool of daemon threads, never shut down (the analysis pool)
        ThreadPoolExecutor pool = new ThreadPoolExecutor(2, 4, 60, TimeUnit.SECONDS, new LinkedBlockingQueue<>(), daemons);
        List<Future<String>> fs = new ArrayList<>();
        for (int i = 0; i < 8; i++) {
            fs.add(pool.submit(() -> Thread.currentThread().getName() + ":" + Thread.currentThread().isDaemon()));
        }
        boolean named = true;
        for (Future<String> f : fs) {
            String s = f.get(10, TimeUnit.SECONDS);
            named &= s.startsWith("Analysis-pool-") && s.endsWith(":true");
        }
        // a task's uncaught exception ends its worker, a new one takes its place; stderr only
        pool.execute(() -> { throw new IllegalStateException("boom, as a task of a pool throws"); });
        Thread.sleep(50);
        String again = pool.submit(() -> "alive").get(10, TimeUnit.SECONDS);
        say("pool: " + (named && again.equals("alive") && pool.getPoolSize() >= 1 ? "ok" : "FAILED " + named + again));

        // a scheduled pool of daemon threads running a periodic task (log4j's scheduler)
        ScheduledThreadPoolExecutor sched = new ScheduledThreadPoolExecutor(1, daemons);
        CountDownLatch ticks = new CountDownLatch(3);
        sched.scheduleAtFixedRate(ticks::countDown, 5, 10, TimeUnit.MILLISECONDS);
        ScheduledFuture<Integer> once = sched.schedule(() -> 42, 20, TimeUnit.MILLISECONDS);
        say("scheduled: " + (ticks.await(10, TimeUnit.SECONDS) && once.get(10, TimeUnit.SECONDS) == 42 ? "ok" : "FAILED"));

        // java.util.Timer with a daemon thread (GTimer, GhidraSwinglessTimer)
        Timer timer = new Timer("daemon-timer", true);
        CountDownLatch timed = new CountDownLatch(3);
        String[] who = new String[1];
        timer.schedule(new TimerTask() {
            public void run() {
                who[0] = Thread.currentThread().getName() + ":" + Thread.currentThread().isDaemon();
                timed.countDown();
            }
        }, 5, 10);
        say("timer: " + (timed.await(10, TimeUnit.SECONDS) && "daemon-timer:true".equals(who[0]) ? "ok" : "FAILED " + who[0]));

        // a daemon thread blocked forever (the file system listener)
        BlockingQueue<String> never = new LinkedBlockingQueue<>();
        CountDownLatch started = new CountDownLatch(1);
        Thread listener = new Thread(() -> {
            started.countDown();
            try {
                never.take();
            } catch (InterruptedException e) {
                // never interrupted
            }
        }, "File System Listener");
        listener.setDaemon(true);
        listener.start();
        started.await();
        say("listener: " + (listener.isAlive() && listener.isDaemon() ? "ok" : "FAILED"));

        // the common pool's threads are daemons
        String common = CompletableFuture.supplyAsync(() -> Thread.currentThread().isDaemon() ? "daemon" : "user")
                .get(10, TimeUnit.SECONDS);
        say("common: " + common);

        // a pool of non-daemon threads shut down by its owner, not awaited: its workers end by themselves
        ExecutorService fixed = Executors.newFixedThreadPool(2);
        Future<Integer> sq = fixed.submit(() -> 7 * 6);
        fixed.shutdown();
        say("fixed: " + (sq.get(10, TimeUnit.SECONDS) == 42 ? "ok" : "FAILED"));
        ExecutorService cached = Executors.newCachedThreadPool();
        cached.execute(() -> { });
        cached.shutdown();
        say("cached: " + (cached.awaitTermination(10, TimeUnit.SECONDS) ? "ok" : "FAILED"));

        // a non-daemon thread still running when main returns: the program waits for it
        Thread slow = new Thread(() -> {
            try {
                Thread.sleep(300);
            } catch (InterruptedException e) {
                // none
            }
            say("non-daemon done");
        }, "slow");
        slow.start();
        say("main returns");
    }
}
