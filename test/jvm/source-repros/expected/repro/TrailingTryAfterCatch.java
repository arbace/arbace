package repro;

public class TrailingTryAfterCatch {
    static int n;

    static void m(int i) {
        if (i > 0) {
            throw new IllegalStateException();
        }
    }

    static void two(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException var3) {
        }

        try {
            m(i + 1);
            throw new Exception("not thrown");
        } catch (IllegalStateException var2) {
        }
    }

    static void three(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException var4) {
        }

        try {
            m(i + 1);
            throw new Exception("not thrown");
        } catch (IllegalStateException var3) {
        }

        try {
            m(i + 2);
            throw new Exception("not thrown");
        } catch (IllegalStateException var2) {
        }
    }

    static void handled(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
            n++;
        }

        try {
            m(i + 1);
            throw new Exception("not thrown");
        } catch (IllegalStateException var2) {
        }
    }
}
