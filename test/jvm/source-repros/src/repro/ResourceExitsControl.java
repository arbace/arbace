package repro;

// the control of ResourceExits: a body that completes normally (it protects a call), a return inside the body and a break
// inside the body
public class ResourceExitsControl {
    static class R implements AutoCloseable {
        public void close() {
        }
    }

    static void normal() throws Exception {
        try (AutoCloseable r = null) {
            System.out.println(r);
        }
    }

    static String returnInside() {
        try (R r = new R()) {
            String a = r.toString();
            return a + "!";
        }
    }

    static String breakInside(int k) {
        String ret = null;
        switch (k) {
            case 1:
                try (R r = new R()) {
                    ret = r.toString();
                    break;
                }
            default:
                ret = "";
        }
        return ret;
    }
}
