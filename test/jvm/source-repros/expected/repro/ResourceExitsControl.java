package repro;

public class ResourceExitsControl {
    static void normal() throws Exception {
        try (AutoCloseable r = null) {
            System.out.println(r);
        }
    }

    static String returnInside() {
        try (ResourceExitsControl.R r = new ResourceExitsControl.R()) {
            String a = r.toString();
            return new StringBuilder().append(a).append("!").toString();
        }
    }

    static String breakInside(int k) {
        String ret = null;
        switch (k) {
            case 1:
                try (ResourceExitsControl.R r = new ResourceExitsControl.R()) {
                    ret = r.toString();
                    break;
                }
            default:
                ret = "";
        }

        return ret;
    }

    static class R implements AutoCloseable {
        @Override
        public void close() {
        }
    }
}
