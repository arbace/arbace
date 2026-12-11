package repro;

// the control of AlwaysTrueOperand: an empty if with nothing on the stack across it, and the conditional as a statement's
// first operand
public class AlwaysTrueOperandControl {
    static int pick(String s, boolean c) {
        if (c) {
        }
        return s.indexOf('a');
    }

    static int pick2(boolean c, int x) {
        int r = (c ? x : 0) + 1;
        return r;
    }
}
