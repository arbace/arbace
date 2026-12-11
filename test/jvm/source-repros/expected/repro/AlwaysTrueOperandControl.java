package repro;

public class AlwaysTrueOperandControl {
    static int pick(String s, boolean c) {
        if (c) {
        }

        return s.indexOf(97);
    }

    static int pick2(boolean c, int x) {
        int r = (c ? x : 0) + 1;
        return r;
    }
}
