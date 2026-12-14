package repro;

public class DeclaredBelowHigherSlot {
    static int[] arr = new int[10];
    static int x;
    static int y;

    static void beforeLoop(int a) {
        int i;
        for (int j = 6; j < 129; j++) {
            a += 1001;
        }

        i = 0;

        for (; i < 8; i++) {
            arr[i] = i;
        }

        x = i + a;
    }

    static void beforeLocal() {
        for (int i = 0; i < 10; i += 2) {
            int k;
            int j = 1;

            while (true) {
                j += 3;
                if (j < 5) {
                    arr[0] = 0;

                    for (k = j; k < 5; k++) {
                        y++;
                    }
                } else {
                    break;
                }
            }

            y = j;
        }
    }

    void deep(int[] a) {
        int i18;
        int i20 = -14;
        int i21;
        int[] b = new int[4];
        boolean b2 = true;
        i18 = 13;

        for (; i18 < 30; i18++) {
            if (b2) {
                continue;
            }

            for (i21 = 4; i21 < 8; i21++) {
                i20 += a[i21];
            }
        }

        x = i20 + b.length;
    }

    static void unused() {
        int var0;
        int var1;
        int var2;
        int var3;
        int var4;
        int var5;
        synchronized (DeclaredBelowHigherSlot.class) {
            for (int i = 0; i < 10; i++) {
                y++;
            }
        }
    }

    static void outsideLoop() {
        int i0 = 1;

        int i2;
        while (++i0 < 339) {
            if (i0 % 2 == 0) {
                for (i2 = 2; i2 > i0; i2 -= 3) {
                    arr[i2 - 1] &= x;
                }
            }
        }
    }
}
