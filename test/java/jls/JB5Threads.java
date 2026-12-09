/*
 * @test
 * @summary JB5 (doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"): Thread's members jrt's Thread gained (join(Duration),
 *          sleep(Duration), checkAccess), the thread builders' setters through Thread.Builder and
 *          Thread.Builder.OfVirtual (name, inheritInheritableThreadLocals, uncaughtExceptionHandler), and
 *          ThreadGroup.list, against the JDK's run
 */
import java.time.Duration;
import java.util.concurrent.CountDownLatch;

public class JB5Threads {
    static final InheritableThreadLocal<String> ITL = new InheritableThreadLocal<>();

    static void durations() throws Exception {
        Thread t = new Thread(() -> {});
        try { t.join(Duration.ofMillis(1)); } catch (IllegalThreadStateException e) { System.out.println("join(Duration), not started: " + e.getMessage()); }
        try { t.join((Duration) null); } catch (NullPointerException e) { System.out.println("join(null): NullPointerException"); }
        CountDownLatch go = new CountDownLatch(1);
        Thread u = new Thread(() -> {
            try { go.await(); } catch (InterruptedException e) { System.out.println("interrupted"); }
        });
        u.start();
        System.out.println("join(1 ms), alive: " + u.join(Duration.ofMillis(1)));
        System.out.println("join(ZERO), alive: " + u.join(Duration.ZERO));
        System.out.println("join(-1 s), alive: " + u.join(Duration.ofSeconds(-1)));
        go.countDown();
        System.out.println("join(1 min): " + u.join(Duration.ofMinutes(1)));
        System.out.println("join(-1 s), ended: " + u.join(Duration.ofSeconds(-1)));
        System.out.println("join(the longest), ended: " + u.join(Duration.ofSeconds(Long.MAX_VALUE)));
        Thread.sleep(Duration.ofMillis(1));
        Thread.sleep(Duration.ofNanos(1));
        Thread.sleep(Duration.ofSeconds(-1));
        Thread.sleep(Duration.ZERO);
        System.out.println("slept");
        try { Thread.sleep((Duration) null); } catch (NullPointerException e) { System.out.println("sleep(null): NullPointerException"); }
        Thread.currentThread().checkAccess();
        u.checkAccess();
        System.out.println("checkAccess: nothing thrown");
    }

    static String run(Thread.Builder b, String name) throws Exception {
        String[] seen = new String[1];
        Thread t = b.unstarted(() -> seen[0] = Thread.currentThread().getName() + " " + ITL.get());
        t.start();
        t.join();
        return name + ": " + seen[0];
    }

    static void builders() throws Exception {
        ITL.set("inherited");
        Thread.Builder v = Thread.ofVirtual();
        v = v.name("v-", 3);
        System.out.println(run(v, "virtual, counter"));
        System.out.println(run(v, "virtual, counter again"));
        v = v.name("vn").inheritInheritableThreadLocals(false);
        System.out.println(run(v, "virtual, no inheritance"));
        Thread.Builder p = Thread.ofPlatform();
        p = p.name("p-", 0).inheritInheritableThreadLocals(true);
        System.out.println(run(p, "platform"));
        p = p.inheritInheritableThreadLocals(false);
        System.out.println(run(p, "platform, no inheritance"));
        Thread.UncaughtExceptionHandler h = (t, e) -> System.out.println("handler: " + t.getName() + " " + e.getMessage());
        Thread.Builder.OfVirtual ov = Thread.ofVirtual().inheritInheritableThreadLocals(false).uncaughtExceptionHandler(h);
        Thread t = ov.name("thrower").unstarted(() -> { throw new IllegalStateException("from the virtual thread"); });
        t.start();
        t.join();
        Thread.Builder ph = Thread.ofPlatform().name("pthrower").uncaughtExceptionHandler(h);
        Thread t2 = ph.unstarted(() -> { throw new IllegalStateException("from the platform thread"); });
        System.out.println("its handler: " + (t2.getUncaughtExceptionHandler() == h));
        t2.start();
        t2.join();
        try { Thread.ofVirtual().uncaughtExceptionHandler(null); } catch (NullPointerException e) { System.out.println("uncaughtExceptionHandler(null): NullPointerException"); }
        try { Thread.ofVirtual().name("x", -1); } catch (IllegalArgumentException e) { System.out.println("name(x, -1): IllegalArgumentException"); }
    }

    static void list() {
        ThreadGroup g = new ThreadGroup("jb5");
        ThreadGroup s1 = new ThreadGroup(g, "jb5-a");
        ThreadGroup s2 = new ThreadGroup(g, "jb5-b");
        ThreadGroup s3 = new ThreadGroup(s1, "jb5-a-1");
        s2.setMaxPriority(7);
        g.list();
        System.out.println("listed " + s1.getName() + " " + s2.getName() + " " + s3.getName());
    }

    public static void main(String[] args) throws Exception {
        durations();
        builders();
        list();
    }
}
