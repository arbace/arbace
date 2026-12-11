package repro;

// the control of TrailingTryAfterCatch: a try nested in a handler that reads the handler's parameter, a handler with code of
// its own before a plain statement, and a try whose body completes normally
public class TrailingTryAfterCatchControl {
    static int n;

    static void m(int i) {
        if (i > 0) throw new IllegalStateException();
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
        }

        n += i;
    }

    static void normal(int i) {
        try {
            m(i);
        } catch (IllegalStateException e) {
        }

        try {
            m(i + 1);
        } catch (IllegalStateException e) {
        }
    }
}
