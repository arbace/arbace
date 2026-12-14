public class X {
    static Object res;
    static void g() {}
    static void twoArms(int k) {
        Object req = new Object();
        try {
            switch (k) {
                case 0: return;
                case 1: g(); break;
            }
            res = req;
        } finally { res = null; }
    }
    static void noTail(int k) {
        Object req = new Object();
        try {
            switch (k) {
                case 0: return;
                case 1: g(); break;
                case 2: g(); break;
            }
        } finally { res = null; }
    }
    static void ifReturn(int k) {
        Object req = new Object();
        try {
            if (k == 0) return;
            g();
            res = req;
        } finally { res = null; }
    }
}
