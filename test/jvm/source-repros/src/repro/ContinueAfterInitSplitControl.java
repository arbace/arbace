package repro;

// the control of ContinueAfterInitSplit: the outer for's variable declared in its init
public class ContinueAfterInitSplitControl {
    static boolean stop;
    static int[] cells = new int[20];

    static long run() {
        int i6 = 1;
        do {
            for (int i7 = 1; i7 < 9; ++i7) {
                for (int i11 = 2; i6 < i11; i11 -= 2) {
                    if (stop) {
                        break;
                    }
                    cells[i11 % 20] = 3;
                }
            }
        } while (++i6 < 8);
        return i6;
    }

    public static void main(String[] args) {
        System.out.println(run());
    }
}
