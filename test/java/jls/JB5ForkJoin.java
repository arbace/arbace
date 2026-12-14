/*
 * @test
 * @summary JB5 (doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"): the members of java.base's fork-join pool and tasks
 *          that jrt's ForkJoinPool and ForkJoinTask gained (a task class of the program's own over exec,
 *          getRawResult and setRawResult; lazySubmit, externalSubmit, awaitQuiescence, the queue counts,
 *          drainTasksTo, pollSubmission, getAsyncMode, getUncaughtExceptionHandler, setParallelism,
 *          isTerminating; invokeAll(Collection) and invokeAll(ForkJoinTask...), quietlyJoin(long, TimeUnit),
 *          quietlyJoinUninterruptibly, reinitialize, adaptInterruptible, helpQuiesce and the static polls outside
 *          a pool), against the JDK's run
 */
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.ForkJoinPool;
import java.util.concurrent.ForkJoinTask;
import java.util.concurrent.TimeUnit;

public class JB5ForkJoin {
    static class Twice extends ForkJoinTask<Integer> {
        final int v;
        Integer r;
        Twice(int v) { this.v = v; }
        public Integer getRawResult() { return r; }
        protected void setRawResult(Integer x) { r = x; }
        protected boolean exec() { r = v * 2; return true; }
    }

    static class Pool2 extends ForkJoinPool {
        Pool2() { super(2); }
        int drain() { return drainTasksTo(new ArrayList<>()); }
        ForkJoinTask<?> poll() { return pollSubmission(); }
    }

    // ForkJoinTask's protected statics, called outside a pool
    static class Probe extends ForkJoinTask<Void> {
        public Void getRawResult() { return null; }
        protected void setRawResult(Void v) {}
        protected boolean exec() { return true; }
        static String outside() {
            return getQueuedTaskCount() + " " + peekNextLocalTask() + " " + pollNextLocalTask() + " " + pollTask() + " "
                   + pollSubmission();
        }
    }

    public static void main(String[] args) throws Exception {
        Pool2 p = new Pool2();
        System.out.println("parallelism " + p.getParallelism() + " async " + p.getAsyncMode() + " handler "
                           + p.getUncaughtExceptionHandler() + " terminating " + p.isTerminating());
        System.out.println("invoke: " + p.invoke(new Twice(21)));
        // lazySubmit is for a caller that is a worker of the pool (it signals no worker: an external join could wait
        // forever, as the JDK's run of the call from main did), so it is called, and its task joined, inside a task
        ForkJoinTask<Integer> viaWorker = ForkJoinTask.adapt(() -> p.lazySubmit(new Twice(5)).join());
        System.out.println("lazySubmit: " + p.invoke(viaWorker));
        System.out.println("externalSubmit: " + p.externalSubmit(new Twice(6)).join());
        System.out.println("quiescent: " + p.awaitQuiescence(30, TimeUnit.SECONDS));
        System.out.println("queued " + p.getQueuedTaskCount() + " " + p.getQueuedSubmissionCount() + " "
                           + p.hasQueuedSubmissions() + " drained " + p.drain() + " poll " + p.poll());
        List<Twice> ts = List.of(new Twice(1), new Twice(2), new Twice(3));
        System.out.println("invokeAll(Collection): " + (ForkJoinTask.invokeAll(ts) == ts) + " "
                           + ts.stream().map(ForkJoinTask::join).toList());
        Twice a = new Twice(10), b = new Twice(11), c = new Twice(12);
        ForkJoinTask.invokeAll(a, b, c);
        System.out.println("invokeAll(ForkJoinTask...): " + a.join() + " " + b.join() + " " + c.join());
        System.out.println("quietlyJoin: " + a.quietlyJoin(1, TimeUnit.SECONDS) + " "
                           + a.quietlyJoinUninterruptibly(1, TimeUnit.SECONDS));
        a.reinitialize();
        System.out.println("reinitialized: " + a.isDone() + " " + a.isCompletedNormally() + " " + a.getRawResult());
        System.out.println("invoked again: " + p.invoke(a) + " " + a.isDone());
        ForkJoinTask<String> ac = ForkJoinTask.adaptInterruptible(() -> "callable");
        System.out.println("adaptInterruptible(Callable): " + p.invoke(ac));
        ForkJoinTask<?> ar = ForkJoinTask.adaptInterruptible(() -> {});
        System.out.println("adaptInterruptible(Runnable): " + p.invoke(ar) + " " + ar.isCompletedNormally());
        ForkJoinTask<String> arv = ForkJoinTask.adaptInterruptible(() -> {}, "value");
        System.out.println("adaptInterruptible(Runnable, T): " + p.invoke(arv));
        ForkJoinTask<String> thrower = ForkJoinTask.adaptInterruptible(() -> { throw new IllegalStateException("from the callable"); });
        // the class alone: a task that failed in another thread rethrows a new exception of its class with it as the cause
        try { p.invoke(thrower); } catch (RuntimeException e) { System.out.println("its exception: " + e.getClass().getSimpleName()); }
        ForkJoinTask.helpQuiesce();
        System.out.println("outside a pool: " + Probe.outside());
        System.out.println("setParallelism: " + p.setParallelism(3) + " " + p.getParallelism());
        try { p.setParallelism(0); } catch (IllegalArgumentException e) { System.out.println("setParallelism(0): IllegalArgumentException"); }
        p.shutdown();
        System.out.println("terminating or terminated: " + (p.isTerminating() || p.isTerminated()));
        System.out.println("awaitTermination: " + p.awaitTermination(30, TimeUnit.SECONDS) + " " + p.isTerminating());
    }
}
