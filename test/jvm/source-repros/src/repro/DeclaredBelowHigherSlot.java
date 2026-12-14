package repro;

// the decompiler route's t03698, t03673, t03426, t03299, t03795 (patch 0012): locals declared ahead of their first
// assignment, their slots below those of locals declared later: before a loop whose init takes the next slot (the method's
// scope began at slot 0, not past the parameters, so no gap was seen), before a local of the loop's body (for (int k = j; ...)
// under int j), before a for loop's init deep in the body, unused locals ahead of a synchronized statement's lock, and a for
// loop's local declared outside the enclosing loop (its exit jump straight to that loop's head: no scope of it closed at the
// for loop's end)
public class DeclaredBelowHigherSlot {
    static int[] arr = new int[10];
    static int x, y;

    static void beforeLoop(int a) {
        int i;
        for (int j = 6; j < 129; ++j) {
            a += 1001;
        }
        for (i = 0; i < 8; ++i) {
            arr[i] = i;
        }
        x = i + a;
    }

    static void beforeLocal() {
        for (int i = 0; i < 10; i += 2) {
            int k;
            int j;
            for (j = 1; (j += 3) < 5; ) {
                arr[0] = 0;
                for (k = j; k < 5; k++) {
                    y++;
                }
            }
            y = j;
        }
    }

    void deep(int[] a) {
        int i18, i20 = -14, i21, b[] = new int[4];
        boolean b2 = true;
        for (i18 = 13; i18 < 30; ++i18) {
            if (b2) continue;
            for (i21 = 4; i21 < 8; i21++) {
                i20 += a[i21];
            }
        }
        x = i20 + b.length;
    }

    static void unused() {
        long l1, l2, l3;
        synchronized (DeclaredBelowHigherSlot.class) {
            for (int i = 0; i < 10; i++) {
                y++;
            }
        }
    }

    static void outsideLoop() {
        int i0 = 1, i2;
        while (++i0 < 339) {
            if ((i0 % 2) == 0) {
                for (i2 = 2; i2 > i0; i2 -= 3) {
                    arr[i2 - 1] &= x;
                }
            }
        }
    }
}
