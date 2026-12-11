package repro;

public class TrailingTryAfterCatchControl {
    static int n;

    static void m(int i) {
        if (i > 0) {
            throw new IllegalStateException();
        }
    }

    static void nested(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
            try {
                m(i + 1);
            } catch (IllegalStateException f) {
                f.addSuppressed(e);
            }
        }
    }

    static void plain(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
            n++;
            n += i;
        }
    }

    static void normal(int i) {
        try {
            m(i);
        } catch (IllegalStateException var3) {
        }

        try {
            m(i + 1);
        } catch (IllegalStateException var2) {
        }
    }
}
