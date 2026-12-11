package repro;

public class SwitchLastInLoopControl {
    static long count;

    static void statementAfter(int a, int b) {
        for (int i = 0; 2 > i; i++) {
            switch (a) {
                case 66:
                    count -= b;
                default:
                    count++;
            }
        }
    }

    static void lastContinues(int a, int b) {
        for (int i = 0; i < b; i++) {
            switch (a) {
                case 1:
                    count++;
                    break;
                case 2:
                    count--;
                    continue;
                default:
            }

            count += 2L;
        }
    }

    static void exitAfterLoop(int[] xs) {
        for (int i = 0; i < 3; i++) {
            if (xs[i] == 0) {
                return;
            }
        }

        throw new Error();
    }
}
