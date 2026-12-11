package repro;

public class StoreInOperand {
    static int field = 1;
    static int[] arr = new int[4];

    static void staticField() {
        field = field + (field = 10) * 2;
    }

    static void widened() {
        long l1;
        arr[1] /= l1 = 1L;
        arr[2] = (int)l1;
    }
}
