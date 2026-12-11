package repro;

// the decompiler route's t03845 (patch 0039): an inner loop's break onto the outer for's update (a continue of that for),
// the outer for's variable declared before the loops (its init put before the for): printed continue label40 to a block,
// which javac refuses
public class ContinueAfterInitSplit {
    static boolean stop;
    static int[] cells = new int[20];

    static long run() {
        int i6 = 1, i7, i11;
        do {
            for (i7 = 1; i7 < 9; ++i7) {
                for (i11 = 2; i6 < i11; i11 -= 2) {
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
