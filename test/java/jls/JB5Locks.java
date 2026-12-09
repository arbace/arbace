/*
 * @test
 * @summary JB5 (doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"): the monitoring members of java.base's locks and
 *          semaphores (ReentrantLock's getOwner, getQueuedThreads, getQueueLength, hasQueuedThread(s),
 *          getWaitingThreads; ReentrantReadWriteLock's isFair, getOwner, getQueued(Reader|Writer)Threads,
 *          hasWaiters, getWaitQueueLength, getWaitingThreads, the ReadLock and WriteLock constructors;
 *          Condition.awaitUntil; Semaphore.getQueuedThreads), against the JDK's run
 */
import java.util.Collection;
import java.util.Date;
import java.util.concurrent.Semaphore;
import java.util.concurrent.locks.Condition;
import java.util.concurrent.locks.ReentrantLock;
import java.util.concurrent.locks.ReentrantReadWriteLock;
import java.util.function.BooleanSupplier;

public class JB5Locks {
    static class Lock2 extends ReentrantLock {
        Thread owner() { return getOwner(); }
        Collection<Thread> queued() { return getQueuedThreads(); }
        Collection<Thread> waiting(Condition c) { return getWaitingThreads(c); }
    }

    static class RW2 extends ReentrantReadWriteLock {
        RW2(boolean fair) { super(fair); }
        Thread owner() { return getOwner(); }
        Collection<Thread> readers() { return getQueuedReaderThreads(); }
        Collection<Thread> writers() { return getQueuedWriterThreads(); }
        Collection<Thread> queued() { return getQueuedThreads(); }
        Collection<Thread> waiting(Condition c) { return getWaitingThreads(c); }
    }

    static class Sem2 extends Semaphore {
        Sem2(int n) { super(n); }
        Collection<Thread> queued() { return getQueuedThreads(); }
    }

    static class RL extends ReentrantReadWriteLock.ReadLock { RL(ReentrantReadWriteLock l) { super(l); } }
    static class WL extends ReentrantReadWriteLock.WriteLock { WL(ReentrantReadWriteLock l) { super(l); } }

    static void until(String what, BooleanSupplier ok) throws InterruptedException {
        for (int i = 0; i < 20000 && !ok.getAsBoolean(); i++) Thread.sleep(1);
        if (!ok.getAsBoolean()) System.out.println("timed out: " + what);
    }

    static void reentrant() throws Exception {
        Lock2 l = new Lock2();
        Condition c = l.newCondition();
        System.out.println("owner before: " + l.owner());
        l.lock();
        System.out.println("owner is the holder: " + (l.owner() == Thread.currentThread()));
        Thread t = new Thread(() -> { l.lock(); l.unlock(); }, "queued");
        t.start();
        until("queued", () -> l.hasQueuedThread(t));
        System.out.println("queued: " + l.queued().contains(t) + " " + l.queued().size() + " " + l.getQueueLength()
                           + " " + l.hasQueuedThreads());
        l.unlock();
        t.join();
        System.out.println("after: " + l.hasQueuedThreads() + " " + l.queued().isEmpty() + " " + l.owner());
        Thread w = new Thread(() -> {
            l.lock();
            try { c.await(); } catch (InterruptedException e) { System.out.println("interrupted"); } finally { l.unlock(); }
        }, "waiter");
        w.start();
        until("waiter", () -> { l.lock(); try { return l.hasWaiters(c); } finally { l.unlock(); } });
        l.lock();
        System.out.println("waiting: " + l.waiting(c).contains(w) + " " + l.waiting(c).size() + " " + l.getWaitQueueLength(c));
        c.signal();
        l.unlock();
        w.join();
        l.lock();
        System.out.println("awaitUntil a past date: " + c.awaitUntil(new Date(System.currentTimeMillis() - 1000)));
        try { c.awaitUntil(null); } catch (NullPointerException e) { System.out.println("awaitUntil(null): NullPointerException"); }
        l.unlock();
        try { l.waiting(c); } catch (IllegalMonitorStateException e) { System.out.println("waiting, not held: IllegalMonitorStateException"); }
        try { c.awaitUntil(new Date()); } catch (IllegalMonitorStateException e) { System.out.println("awaitUntil, not held: IllegalMonitorStateException"); }
        try { l.hasQueuedThread(null); } catch (NullPointerException e) { System.out.println("hasQueuedThread(null): NullPointerException"); }
        Lock2 other = new Lock2();
        other.lock();
        try { other.waiting(c); } catch (IllegalArgumentException e) { System.out.println("another lock's condition: " + e.getMessage()); }
        other.unlock();
    }

    static void readWrite() throws Exception {
        RW2 rw = new RW2(false);
        System.out.println("fair: " + rw.isFair() + " " + new RW2(true).isFair());
        System.out.println("owner before: " + rw.owner());
        rw.writeLock().lock();
        System.out.println("owner is the writer: " + (rw.owner() == Thread.currentThread()));
        Thread r = new Thread(() -> { rw.readLock().lock(); rw.readLock().unlock(); }, "reader");
        r.start();
        until("reader", () -> rw.hasQueuedThread(r));
        System.out.println("readers " + rw.readers().size() + " writers " + rw.writers().size() + " all " + rw.queued().size()
                           + " length " + rw.getQueueLength() + " " + rw.hasQueuedThreads());
        Thread wr = new Thread(() -> { rw.writeLock().lock(); rw.writeLock().unlock(); }, "writer");
        wr.start();
        until("writer", () -> rw.hasQueuedThread(wr));
        System.out.println("readers " + rw.readers().size() + " writers " + rw.writers().contains(wr) + " all " + rw.queued().size()
                           + " length " + rw.getQueueLength());
        rw.writeLock().unlock();
        r.join();
        wr.join();
        Condition c = rw.writeLock().newCondition();
        Thread w = new Thread(() -> {
            rw.writeLock().lock();
            try { c.await(); } catch (InterruptedException e) { System.out.println("interrupted"); } finally { rw.writeLock().unlock(); }
        }, "waiter");
        w.start();
        until("waiter", () -> { rw.writeLock().lock(); try { return rw.hasWaiters(c); } finally { rw.writeLock().unlock(); } });
        rw.writeLock().lock();
        System.out.println("waiting: " + rw.waiting(c).contains(w) + " " + rw.getWaitQueueLength(c) + " " + rw.hasWaiters(c));
        c.signalAll();
        System.out.println("awaitUntil a past date: " + c.awaitUntil(new Date(0)));
        rw.writeLock().unlock();
        w.join();
        try { rw.hasWaiters(c); } catch (IllegalMonitorStateException e) { System.out.println("hasWaiters, not held: IllegalMonitorStateException"); }
        RL rl = new RL(rw);
        WL wl = new WL(rw);
        rl.lock();
        System.out.println("a ReadLock subclass locks the lock's read lock: " + rw.getReadLockCount());
        rl.unlock();
        wl.lock();
        System.out.println("a WriteLock subclass its write lock: " + rw.isWriteLocked() + " " + rw.isWriteLockedByCurrentThread()
                           + " " + wl.isHeldByCurrentThread() + " " + wl.getHoldCount());
        wl.unlock();
        System.out.println("released: " + rw.isWriteLocked() + " " + rw.getReadLockCount());
    }

    static void semaphore() throws Exception {
        Sem2 s = new Sem2(0);
        System.out.println("semaphore queued before: " + s.queued().isEmpty());
        Thread a = new Thread(() -> {
            try { s.acquire(); } catch (InterruptedException e) { System.out.println("interrupted"); }
        }, "permit");
        a.start();
        until("permit", s::hasQueuedThreads);
        System.out.println("semaphore queued: " + s.queued().contains(a) + " " + s.getQueueLength());
        s.release();
        a.join();
        System.out.println("semaphore after: " + s.queued().isEmpty() + " " + s.availablePermits());
    }

    public static void main(String[] args) throws Exception {
        reentrant();
        readWrite();
        semaphore();
    }
}
