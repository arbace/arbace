package repro;

// the decompiler route's t03745 (patch 0009): do { } while (c) the last statement of a for loop's body; left an infinite loop,
// while (true) { if (c) continue; }, whose false edge to the for loop's update was printed implicit: a loop that never ends
public class EmptyDoWhileInLoop {
    static int n;

    static void spin() {
        int i9, i11 = -4;
        for (i9 = 7; i9 < 256; i9++) {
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
