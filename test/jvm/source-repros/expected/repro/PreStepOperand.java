package repro;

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
