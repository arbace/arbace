package repro;

// the control of DroppedQualifier: static members through their class or unqualified, and an invocation's value popped before
// a static field is read
public class DroppedQualifierControl {
    static final int K = 7;
    static int s;

    static int m() {
        return s;
    }

    static int constants() {
        return DroppedQualifierControl.K + K;
    }

    static void writes() {
        DroppedQualifierControl.s = 3;
        s = 4;
    }

    static int popped() {
        m();
        return s;
    }
}
