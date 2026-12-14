package repro;

// the decompiler route's t03209, t03687 (patch 0014): an assignment inside the operand of a compound assignment, javac's dup
// of the stored value read by the operation: a static field's (field += (field = 10) * 2), printed through a temporary of the
// field's old value, and an int element's divided by a long local's assignment (arr[1] /= l1 = 1), a temporary of the element
public class StoreInOperand {
    static int field = 1;
    static int[] arr = new int[4];

    static void staticField() {
        field += (field = 10) * 2;
    }

    static void widened() {
        long l1;
        arr[1] /= l1 = 1;
        arr[2] = (int)l1;
    }
}
