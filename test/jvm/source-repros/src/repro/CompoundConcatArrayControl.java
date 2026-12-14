package repro;

// the control of CompoundConcatArray: an element and a field assigned their own concatenation without a compound assignment
// (no dup2_x1 or dup_x1), a static field's and a local's compound concatenation (nothing duplicated) and an int element's
// compound addition, each decompiled as before
public class CompoundConcatArrayControl {
    private static String shared = "";
    private String field = "";

    void plain(String[] a, int i, String s) {
        a[i] = a[i] + s;
    }

    void plainField(String s) {
        this.field = this.field + s;
    }

    void staticField(String s, int n) {
        shared += s + n;
    }

    String local(String s, int n) {
        s += n;
        return s;
    }

    void ints(int[] a, int i, int n) {
        a[i] += n;
    }
}
