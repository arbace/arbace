package p738;

import java.io.*;
import java.util.*;
import java.util.concurrent.*;

/* A package-private method of a JDK class and a method of the same name and types in a class of another package: the class's own overrides
   nothing (JVMS 5.4.5), so the JDK's code calls its own. The protected and public ones beside them are overridden. */
public class PkgPrivate {
  static final StringBuilder log = new StringBuilder();
  static void hit(String s) { log.append(' ').append(s); }
  static void row(String name, Object v) { System.out.println(name + " = " + v + " |" + log); log.setLength(0); }

  static class M extends HashMap<String, String> {
    void afterNodeInsertion(boolean evict) { hit("M.afterNodeInsertion"); }
    void reinitialize() { hit("M.reinitialize"); }
  }
  static class Lru extends LinkedHashMap<String, String> {
    void afterNodeInsertion(boolean evict) { hit("Lru.afterNodeInsertion"); }
    @Override protected boolean removeEldestEntry(Map.Entry<String, String> e) { hit("removeEldestEntry"); return size() > 2; }
  }
  static class Lru2 extends Lru {
    @Override void afterNodeInsertion(boolean evict) { hit("Lru2.afterNodeInsertion"); }
  }
  static class Al extends ArrayList<String> {
    Object elementData(int i) { hit("Al.elementData"); return "mine"; }
  }
  static class Pq extends PriorityQueue<String> {
    Object removeAt(int i) { hit("Pq.removeAt"); return null; }
  }
  static class Tm extends TreeMap<String, String> {
    public int compare(Object a, Object b) { hit("Tm.compare"); return ((String) b).compareTo((String) a); }
    Iterator<String> keyIterator() { hit("Tm.keyIterator"); return null; }
  }
  static class Bw extends BufferedWriter {
    Bw(Writer w) { super(w); }
    void flushBuffer() { hit("Bw.flushBuffer"); }
  }
  static class Ex extends ThreadPoolExecutor {
    Ex() { super(1, 1, 1, TimeUnit.SECONDS, new LinkedBlockingQueue<Runnable>()); }
    void onShutdown() { hit("Ex.onShutdown"); }
    boolean isStopped() { hit("Ex.isStopped"); return false; }
    @Override protected void terminated() { hit("terminated"); }
  }
  static class Tl extends ThreadLocal<String> {
    Object childValue(Object p) { hit("Tl.childValue"); return p; }
    @Override protected String initialValue() { hit("initialValue"); return "first"; }
  }
  static class Th extends Thread {
    boolean alive() { hit("Th.alive"); return true; }
    Thread.State threadState() { hit("Th.threadState"); return Thread.State.BLOCKED; }
    public boolean isTerminated() { hit("Th.isTerminated"); return false; }
    @Override public void run() { }
  }

  static class Dq extends ArrayDeque<String> {
    boolean delete(int i) { hit("Dq.delete"); return false; }
    public void checkInvariants() { hit("Dq.checkInvariants"); }
  }
  static class Cf<T> extends CompletableFuture<T> {
    boolean completeThrowable(Throwable t) { hit("Cf.completeThrowable"); return false; }
    boolean completeValue(Object v) { hit("Cf.completeValue"); return false; }
    void postComplete() { hit("Cf.postComplete"); }
    @Override public <U> CompletableFuture<U> newIncompleteFuture() { hit("newIncompleteFuture"); return new Cf<U>(); }
  }

  public static void main(String[] args) throws Exception {
    M m = new M();
    m.put("a", "1"); m.putIfAbsent("b", "2"); m.merge("c", "3", String::concat);
    row("HashMap.put", m.size());
    m.afterNodeInsertion(true);
    row("own call", m.size());
    Object c = m.clone();
    row("HashMap.clone", ((M) c).size() + " " + m.size());

    for (Lru l : new Lru[] {new Lru(), new Lru2()}) {
      l.put("a", "1"); l.put("b", "2"); l.put("c", "3");
      row(l.getClass().getSimpleName() + " LinkedHashMap.put", l.keySet());
      l.afterNodeInsertion(true);
      row(l.getClass().getSimpleName() + " own call", l.size());
    }

    Al al = new Al();
    al.add("p"); al.add("q");
    row("ArrayList.get", al.get(0) + al.set(1, "r") + al.remove(1) + al);

    Pq pq = new Pq();
    Collections.addAll(pq, "c", "a", "b");
    row("PriorityQueue.remove", pq.remove("a") + " " + pq.size() + " " + pq.peek());

    Tm tm = new Tm();
    tm.put("b", "1"); tm.put("a", "2"); tm.put("c", "3");
    row("TreeMap.put", tm.firstKey() + tm.lastKey());
    StringBuilder ks = new StringBuilder();
    for (String k : tm.keySet()) ks.append(k);
    row("TreeMap.keySet", ks);

    StringWriter sw = new StringWriter();
    Bw bw = new Bw(sw);
    bw.write("text"); bw.flush();
    row("BufferedWriter.flush", sw);

    Ex ex = new Ex();
    Future<String> r = ex.submit(() -> "ran");
    String rv = r.get();
    ex.shutdown();
    boolean t = ex.awaitTermination(10, TimeUnit.SECONDS);
    row("ThreadPoolExecutor.shutdown", rv + " " + t);

    Tl tl = new Tl();
    row("ThreadLocal.get", tl.get());

    Th th = new Th();
    String s0 = th.isAlive() + " " + th.getState();
    th.start(); th.join();
    row("Thread.isAlive, getState", s0 + " " + th.isAlive() + " " + th.getState());

    Dq d = new Dq();
    d.add("x"); d.add("y"); d.add("z"); d.add("y");
    row("ArrayDeque.removeFirstOccurrence", d.removeFirstOccurrence("y") + " " + d);
    row("ArrayDeque.removeLastOccurrence", d.removeLastOccurrence("y") + " " + d);
    Iterator<String> di = d.iterator(); di.next(); di.remove();
    row("ArrayDeque iterator.remove", d);
    row("own call", d.delete(0));

    Cf<String> f = new Cf<>();
    CompletableFuture<Integer> g = f.thenApply(String::length);
    f.complete("four");
    row("CompletableFuture.thenApply", g.isDone() + " " + g.getNow(-1));
    Cf<String> f2 = new Cf<>();
    CompletableFuture<Integer> g2 = f2.thenApply(s -> { throw new IllegalStateException("no"); });
    f2.complete("four");
    row("CompletableFuture, a throw", g2.isCompletedExceptionally());
  }
}
