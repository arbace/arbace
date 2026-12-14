package repro;

public class DroppedQualifier {
    static final int K = 7;
    static final String NAME = "dq";
    static int s;
    static DroppedQualifier self = new DroppedQualifier();
    DroppedQualifier next;

    static int constants(DroppedQualifier q) {
        return q.K + q.NAME.length();
    }

    static void writes(DroppedQualifier q) {
        q.s = 3;
        self.next.s = 4;
    }

    static int reads(DroppedQualifier q) {
        return q.s + 1;
    }

    void viaThis() {
        this.s = 5;
    }
}
