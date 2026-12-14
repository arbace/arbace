package repro;

public class DroppedQualifierControl {
    static final int K = 7;
    static int s;

    static int m() {
        return s;
    }

    static int constants() {
        return 14;
    }

    static void writes() {
        s = 3;
        s = 4;
    }

    static int popped() {
        m();
        return s;
    }
}
