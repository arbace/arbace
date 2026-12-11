package repro;

// the decompiler route's t05976, t05977, t05980 (patch 0015): try-with-resources' exits javac lays out apart from the body: a
// body that only throws (no exit closes the resource), a return of a local assigned in the body (its close before the
// handler, its return after), a break written after the try (javac's goto onto the break's own goto), and a body that
// protects no instruction (the handler after the return dead code, no range left)
public class ResourceExits {
    static class R implements AutoCloseable {
        public void close() {
        }
    }

    static void onlyThrows() throws Exception {
        try (AutoCloseable r = null) {
            throw new java.io.IOException();
        }
    }

    static String returnAfter() {
        String ret = null;
        try (R r = new R()) {
            String a = r.toString();
            ret = a + "!";
        }
        return ret;
    }

    static String breakAfter(int k) {
        String ret = null;
        switch (k) {
            case 1:
                try (R r = new R()) {
                    ret = r.toString();
                }
                break;
            default:
                ret = "";
        }
        return ret;
    }

    static void protectsNothing() {
        try (AutoCloseable r = null) {
            return;
        } catch (Exception e) {
            throw new AssertionError(e);
        }
    }
}
