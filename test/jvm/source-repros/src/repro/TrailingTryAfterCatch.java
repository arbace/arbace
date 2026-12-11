package repro;

// the decompiler route's t04221, t04599, t05040, t05402, t05414 (patch 0011): try statements one after another whose bodies
// always throw, the last at the method's end; its handler's code the parameter's store alone, the range of the statement that
// follows the previous handler left that store out, so the last try stayed nested in the previous catch, its parameter a slot up
// (also after a handler with code of its own)
public class TrailingTryAfterCatch {
    static void m(int i) {
        if (i > 0) throw new IllegalStateException();
    }

    static void two(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
        }

        try {
            m(i + 1);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
        }
    }

    static void three(int i) throws Exception {
        try {
            m(i);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
        }

        try {
            m(i + 1);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
        }

        try {
            m(i + 2);
            throw new Exception("not thrown");
        } catch (IllegalStateException e) {
        }
    }

    static int n;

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
        } catch (IllegalStateException e) {
        }
    }
}
