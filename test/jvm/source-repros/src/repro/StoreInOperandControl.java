package repro;

// the control of StoreInOperand: a local's assignment inside its own compound assignment, an int element's compound assignment
// of an int, and a static field assigned outside the operation
public class StoreInOperandControl {
    static int field = 1;
    static int[] arr = new int[4];

    static int local() {
        int x = 1;
        x += (x = 10) * 2;
        return x;
    }

    static void element(int d) {
        arr[1] /= d;
    }

    static void separate() {
        field = 10;
        field += 20;
    }
}
