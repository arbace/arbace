package repro;

public class ContinueAfterInitSplit {
    static boolean stop;
    static int[] cells = new int[20];

    static long run() {
        int i6 = 1;

        int i7;
        do {
            i7 = 1;

            int i11;
            for (; i7 < 9; i7++) {
                i11 = 2;

                for (; i6 < i11; i11 -= 2) {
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
