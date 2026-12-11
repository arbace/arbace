package repro;

// the control of DeclaredBelowHigherSlot: locals declared at their first assignment in slot order, a for loop's own init, a
// local of a block that ends before the next one reuses its slot, a synchronized statement with no local before it, and a for
// loop's own local in an enclosing loop
public class DeclaredBelowHigherSlotControl {
    static int[] arr = new int[10];
    static int x;

    static void inOrder(int a) {
        for (int j = 6; j < 129; ++j) {
            a += 1001;
        }
        int i = 0;
        for (; i < 8; ++i) {
            arr[i] = i;
        }
        x = i + a;
    }

    static void reused(int a) {
        if (a > 0) {
            int b = a * 2;
            x += b;
        }
        int c = a + 1;
        x += c;
    }

    static void locked() {
        synchronized (DeclaredBelowHigherSlotControl.class) {
            x++;
        }
    }

    static void insideLoop() {
        int i0 = 1;
        while (++i0 < 339) {
            if ((i0 % 2) == 0) {
                for (int i2 = 2; i2 > i0; i2 -= 3) {
                    arr[i2 - 1] &= x;
                }
            }
        }
    }
}
