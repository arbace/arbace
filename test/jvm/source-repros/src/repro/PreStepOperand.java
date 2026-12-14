package repro;

// the decompiler route's t03439 (patch 0003): a compound assignment whose right operand pre-steps a local loads the left
// operand before the iinc; the step printed as a statement of its own, i1--; i3 -= i1;, makes javac step first (in a loop too,
// where the stepped local's type is not known yet)
public class PreStepOperand {
    static boolean flag;

    static int compound(int i1, int i3) {
        i3 -= --i1;
        return i3 + i1;
    }

    static int loop(int i1) {
        int i3 = 0;
        for (int k = 0; k < 4; k++) {
            i3 -= --i1;
            if (flag) {
                i1 = 5;
            }
        }
        return i3;
    }
}
