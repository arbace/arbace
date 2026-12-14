package repro;

public class PreStepOperandControl {
    static int post(int i1, int i3) {
        i3 += i1++;
        return i3 + i1;
    }

    static int apart(int i, int y) {
        i--;
        int x = y - i;
        return x + i;
    }
}
