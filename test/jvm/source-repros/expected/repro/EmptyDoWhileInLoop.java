package repro;

public class EmptyDoWhileInLoop {
    static int n;

    static void spin() {
        int i9;
        int i11 = -4;
        i9 = 7;

        for (; i9 < 256; i9++) {
            i11 = 1;

            do {
            } while (++i11 < 101);
        }

        n = i9 + i11;
    }

    static void body(int[] a) {
        for (int i = 0; i < a.length; i++) {
            int j = 0;

            do {
                a[i] += j;
            } while (++j < 3);
        }
    }
}
