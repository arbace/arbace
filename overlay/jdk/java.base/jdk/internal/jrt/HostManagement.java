/*
 * Arbace (overlay/jdk, doc/classes/JAVA-DEFERRED-TRIAGE.md, F13, "As built: F13 (write-ahead)"; JCS161 (a)):
 * what java.lang.management asks of the runtime, the natives HotSpot's management interface (jmm) answers in
 * the JDK through sun.management.VMManagementImpl and ThreadImpl: here jrt's (go/arbace/jrt/management.ae),
 * which the variants of those two classes call (overlay/jdk/variants/VMManagementImpl.ae, ThreadImpl.ae). The
 * threads are jrt's live threads (started and not ended, and the main thread); the counts are the JVM's
 * ThreadService's: live, daemon, peak (reset to the live count), ever started. The settings the beans enable
 * (contention monitoring, CPU time, allocated memory) are kept here. Since slice 2 what a thread waits for: the
 * object, its owner, the blocked and waited counts and times (go/arbace/jrt/management.ae's waitBegin).
 * Since n-java-f13 the classes, the memory pools and the collector (go/arbace/jrt/memory.ae), under
 * sun.management.JrtManagement, and the factory of com.sun.management.GcInfo's private constructor. Since
 * n-java-thresh the events of JrtManagement's low memory detector and the collector's notifications.
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

/** The runtime's management facts. */
public final class HostManagement {

    private HostManagement() {
    }

    /** The live threads, in start order. */
    public static native Thread[] threads0();

    /** The live threads' count. */
    public static native int liveCount0();

    /** The live daemon threads' count. */
    public static native int daemonCount0();

    /** The most live threads at once since the start or the last reset. */
    public static native int peakCount0();

    /** Makes the peak the current live count. */
    public static native void resetPeakCount0();

    /** The threads ever started. */
    public static native long totalStarted0();

    /** The runtime's start, in milliseconds since the epoch. */
    public static native long startTime0();

    /** The milliseconds since the runtime's start. */
    public static native long uptime0();

    /** The process id. */
    public static native int pid0();

    private static volatile boolean cpuTime;
    private static volatile boolean allocatedMemory;

    private static volatile boolean contentionMonitoring;

    /** Thread contention monitoring as ThreadMXBean set it (jrt measures the times while it is on). */
    public static boolean contentionMonitoring() {
        return contentionMonitoring;
    }

    public static void setContentionMonitoring(boolean on) {
        contentionMonitoring = on;
        setContentionMonitoring0(on);
    }

    private static native void setContentionMonitoring0(boolean on);

    /** The object t is blocked to enter, or waits on (a monitor's or a lock's, park's blocker), or null. */
    public static native Object waitOn0(Thread t);

    /** The thread holding x's monitor or lock, or null. */
    public static native Thread lockOwner0(Object x);

    /** The threads deadlocked on object monitors (cycles of BLOCKED threads), or null (slice 3). */
    public static native Thread[] findMonitorDeadlocked0();

    /** The threads deadlocked on monitors or ownable synchronizers, or null (slice 3). */
    public static native Thread[] findDeadlocked0();

    /**
     * Starts recording the threads' held monitors and synchronizers (slice 3b), when ThreadMXBean is made: what
     * a thread locked before is not known.
     */
    public static native void trackLocks0();

    /** The monitors t holds, the latest entered first, each once, not the one it waits on (slice 3b). */
    public static native Object[] lockedMonitors0(Thread t);

    /**
     * The ownable synchronizers t holds (jrt's ReentrantLocks; slice 3b; since java-small-1128 also every
     * AbstractOwnableSynchronizer t is the exclusive owner of, ownerChanged0).
     */
    public static native Object[] lockedSynchronizers0(Thread t);

    /**
     * java-small-1128: the exclusive owner of the ownable synchronizer s changed from old to nu
     * (AbstractOwnableSynchronizer.setExclusiveOwnerThread's variant), recorded once trackLocks0 ran: s held by nu,
     * no longer by old (a synchronizer owned before is not known, as a monitor entered before).
     */
    public static native void ownerChanged0(Object s, Thread old, Thread nu);

    /**
     * t's stack as ThreadInfo reports it (slice 4): the current thread's own; a waiting thread's as it began to
     * wait (recorded once trackLocks0 ran); a running thread's none (its goroutine's stack cannot be read).
     */
    public static native StackTraceElement[] stackTrace0(Thread t);

    /**
     * For each of t's locked monitors (lockedMonitors0's order), the depth in a stack of n frames of the frame
     * that locked it, -1 when not known (slice 4).
     */
    public static native int[] lockedMonitorDepths0(Thread t, int n);

    /**
     * The operating system's fact of kind k (slice 5): 0 the committed virtual memory, 1 the free and 2 the total
     * memory, 3 the free and 4 the total swap, 5 the process's CPU time (ns), 6 the open and 7 the most file
     * descriptors, 8 the configured and 9 the online CPUs, 10 the CPUs' total ticks (ns); -1 when unknown.
     */
    public static native long os0(int k);

    /** The recent CPU load of cpu (-1: the system) since the previous call, in [0, 1]; -1 when unknown. */
    public static native double cpuLoad0(int cpu);

    /** The process's recent share of the CPUs, in [0, 1]; -1 when unknown. */
    public static native double processCpuLoad0();

    /** The one-minute load average; -1 when unknown. */
    public static native double loadAverage0();

    // n-java-f13 (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: n-java-f13"): the classes, the pools, the collector

    /** The classes ever defined (the loaded and the unloaded). */
    public static native long classCount0();

    /** The classes unloaded (a class made at run time replaced by another of its name). */
    public static native long unloadedClassCount0();

    /** Pool p's usage (0 Go's heap, 1 the runtime's own memory): init, used, committed, max (-1 none). */
    public static native long[] memory0(int p);

    /** Pool p's peak usage since the start or its reset, as memory0. */
    public static native long[] peak0(int p);

    /** Makes pool p's peak its usage now. */
    public static native void resetPeak0(int p);

    /** The collector's completed cycles. */
    public static native long gcCount0();

    /** The collector's accumulated pauses, in milliseconds. */
    public static native long gcTime0();

    /** The collector's estimated CPU time, in nanoseconds; -1 when unknown. */
    public static native long gcCpuTime0();

    /** Starts watching the collector's cycles (their usage before and after, the pools' peaks), once. */
    public static native void watchGc0();

    /**
     * The latest cycle, null before the first: its number, its start and end in milliseconds since the start,
     * the heap's used bytes before and after it.
     */
    public static native long[] lastGc0();

    /**
     * GcInfo's private constructor, as the JVM reaches it (GcInfo's static initializer sets it): the builder a
     * com.sun.management.internal.GcInfoBuilder, the usages java.lang.management.MemoryUsage[] (named as Object here:
     * java.base reads neither module).
     */
    public interface GcInfoFactory {
        Object newGcInfo(Object builder, long index, long startTime, long endTime,
                         Object[] muBeforeGc, Object[] muAfterGc, Object[] extAttributes);
    }

    private static GcInfoFactory gcInfoFactory;

    public static void setGcInfoFactory(GcInfoFactory f) {
        gcInfoFactory = f;
    }

    /** The factory, GcInfo initialized first. */
    public static GcInfoFactory gcInfoFactory() {
        GcInfoFactory f = gcInfoFactory;
        if (f == null) {
            try {
                Class.forName("com.sun.management.GcInfo");
            } catch (ClassNotFoundException e) {
                throw new InternalError(e);
            }
            f = gcInfoFactory;
        }
        return f;
    }

    // n-java-thresh (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: n-java-thresh"): the events of
    // sun.management.JrtManagement's low memory detector and the collector's notifications

    /**
     * Starts the notifier, once: a goroutine (not a live thread, as HotSpot's hidden Notification Thread) running r,
     * a java.lang.Runnable, at each event: a cycle queued, a tick of the usage sampler, notify0.
     */
    public static native void setNotifier0(Object r);

    /** Wakes the notifier. */
    public static native void notify0();

    /** Turns the usage sampler on or off: while on, it wakes the notifier every 20 ms. */
    public static native void sampleUsage0(boolean on);

    /** Turns the watcher's queue of the cycles on or off (off: emptied); a queued cycle wakes the notifier. */
    public static native void gcEvents0(boolean on);

    /**
     * The oldest queued cycle, taken from the queue, or null: its number, its start and end in milliseconds since
     * the start, the heap's used bytes before and after it, the wall clock's milliseconds when it was seen, 1 when
     * it was forced (else 0).
     */
    public static native long[] nextGc0();

    /** The times t blocked to enter a monitor or a lock. */
    public static native long blockedCount0(Thread t);

    /** The times t waited. */
    public static native long waitedCount0(Thread t);

    /** t's milliseconds blocked while contention monitoring was on; -1 when it is off. */
    public static native long blockedTime0(Thread t);

    /** t's milliseconds waited while contention monitoring was on; -1 when it is off. */
    public static native long waitedTime0(Thread t);

    /** Thread CPU time measurement as ThreadMXBean set it. */
    public static boolean cpuTime() {
        return cpuTime;
    }

    public static void setCpuTime(boolean on) {
        cpuTime = on;
    }

    /** Thread allocated memory measurement as com.sun.management.ThreadMXBean set it. */
    public static boolean allocatedMemory() {
        return allocatedMemory;
    }

    public static void setAllocatedMemory(boolean on) {
        allocatedMemory = on;
    }

    /** ThreadInfo's private constructors, as the JVM reaches them (ThreadInfo's static initializer sets it). */
    public interface ThreadInfoFactory {
        java.lang.management.ThreadInfo newThreadInfo(Thread t, int state, Object lockObj, Thread lockOwner,
                                                      long blockedCount, long blockedTime,
                                                      long waitedCount, long waitedTime,
                                                      StackTraceElement[] stackTrace,
                                                      Object[] monitors, int[] stackDepths,
                                                      Object[] synchronizers);
    }

    private static ThreadInfoFactory threadInfoFactory;

    public static void setThreadInfoFactory(ThreadInfoFactory f) {
        threadInfoFactory = f;
    }

    /** The factory, ThreadInfo initialized first. */
    public static ThreadInfoFactory threadInfoFactory() {
        ThreadInfoFactory f = threadInfoFactory;
        if (f == null) {
            try {
                Class.forName("java.lang.management.ThreadInfo");
            } catch (ClassNotFoundException e) {
                throw new InternalError(e);
            }
            f = threadInfoFactory;
        }
        return f;
    }

    /** A thread's state as jmm reports it (jvmti.h's bits): alive, and runnable, blocked, waiting or timed. */
    public static int jmmState(Thread t) {
        switch (t.getState()) {
            case NEW: return 0;
            case TERMINATED: return 0x0002;
            case BLOCKED: return 0x0001 | 0x0400;
            case WAITING: return 0x0001 | 0x0010;
            case TIMED_WAITING: return 0x0001 | 0x0020;
            default: return 0x0001 | 0x0004;
        }
    }
}
