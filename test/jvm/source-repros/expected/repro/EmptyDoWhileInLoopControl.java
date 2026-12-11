package repro;

public class EmptyDoWhileInLoopControl {
    static int n;

    static void after() {
        for (int i = 0; i < 4; i++) {
            int j = 1;

            do {
            } while (++j < 10);

            n += j;
        }
    }

    static int alone(int i) {
        do {
        } while (++i < 10);

        return i;
    }

    static void labelled(int[] a) {
        for (int i = 0; i < a.length; i++) {
            for (int j = 0; j < i; j++) {
                if (a[j] > 3) {
                    break;
                }

                n++;
            }
        }
    }
}
