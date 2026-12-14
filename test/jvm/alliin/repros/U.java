import java.util.Iterator;
public class U {
    static int fallthrough(int s, Iterator<Runnable> it) {
        int r = 0;
        switch (s) {
            case 0:
                Runnable t;
                while ((t = it.next()) != null) { t.run(); }
            case 1:
                r = 1;
                break;
            case 2:
                r = 2;
                break;
        }
        return r;
    }
    static int broken(int s, Iterator<Runnable> it) {
        int r = 0;
        switch (s) {
            case 0:
                Runnable t;
                while ((t = it.next()) != null) { t.run(); }
                break;
            case 1:
                r = 1;
                break;
            case 2:
                r = 2;
                break;
        }
        return r;
    }
    static int ifFallthrough(int s, boolean b) {
        int r = 0;
        switch (s) {
            case 0:
                if (b) { r = 9; }
            case 1:
                r = 1;
                break;
            case 2:
                r = 2;
                break;
        }
        return r;
    }
}
