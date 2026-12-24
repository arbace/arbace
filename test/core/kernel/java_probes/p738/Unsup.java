package p738;

import java.util.AbstractList;
import java.util.concurrent.locks.AbstractQueuedSynchronizer;

// A protected method of a class of the world that throws UnsupportedOperationException itself: the exception is the
// call's, by plain inheritance as by super, never taken for a method the world lacks (jvm-super-unsupported-1224).
public class Unsup extends AbstractQueuedSynchronizer {
    static class Li extends AbstractList<String> {
        public String get(int i) { return "e" + i; }
        public int size() { return 4; }
        void cut(int a, int b) { removeRange(a, b); }
        void cutSuper(int a, int b) { super.removeRange(a, b); }
    }

    static class Own extends Unsup {
        @Override protected boolean tryAcquire(int n) { return n == 1; }
    }

    static void t(String what, Runnable r) {
        try {
            r.run();
            System.out.println(what + ": none");
        } catch (Throwable e) {
            System.out.println(what + ": " + e);
        }
    }

    void inherited() { tryAcquire(1); }
    void bySuper() { super.tryAcquire(1); }

    public static void main(String[] args) {
        Unsup u = new Unsup();
        Li l = new Li();
        t("inherited", u::inherited);
        t("super", u::bySuper);
        t("overridden", new Own()::inherited);
        t("overridden, super", new Own()::bySuper);
        t("removeRange", () -> l.cut(1, 2));
        t("removeRange, super", () -> l.cutSuper(1, 2));
        t("removeRange of none", () -> l.cut(1, 1));
    }
}
