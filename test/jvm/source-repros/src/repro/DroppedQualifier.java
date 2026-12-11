package repro;

// the decompiler route's t05905, t05923 (patch 0013): a static member through an expression, q.s, q.s = v, q.K: javac evaluates
// the expression and pops it before the member; the pop was dropped, printed s, s = v and K's value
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
