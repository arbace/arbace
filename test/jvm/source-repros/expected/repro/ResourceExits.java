package repro;

import java.io.IOException;

public class ResourceExits {
    static void onlyThrows() throws Exception {
        try (AutoCloseable r = null) {
            throw new IOException();
        }
    }

    static String returnAfter() {
        String ret = null;

        try (ResourceExits.R r = new ResourceExits.R()) {
            String a = r.toString();
            ret = new StringBuilder().append(a).append("!").toString();
        }

        return ret;
    }

    static String breakAfter(int k) {
        String ret = null;
        switch (k) {
            case 1:
                try (ResourceExits.R r = new ResourceExits.R()) {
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

    static class R implements AutoCloseable {
        @Override
        public void close() {
        }
    }
}
