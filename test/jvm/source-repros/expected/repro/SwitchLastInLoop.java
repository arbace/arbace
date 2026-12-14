package repro;

public class SwitchLastInLoop {
    static long count;

    static void lastCase(int a, int b) {
        for (int i = 0; 2 > i; i++) {
            switch ((a >>> 1) % 1 + 66) {
                case 66:
                    count -= b;
            }
        }
    }

    static void exitAfter(int[] xs) {
        for (int i = 0; i < 3; i++) {
            switch (xs[i]) {
                case 0:
                    if (i == 0) {
                        continue;
                    }
                    break;
                case 1:
                    if (i == 1) {
                        continue;
                    }
                    break;
                default:
            }

            throw new Error();
        }
    }
}
