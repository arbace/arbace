package repro;

public class CompoundConcatArrayControl {
    private static String shared = "";
    private String field = "";

    void plain(String[] a, int i, String s) {
        a[i] = new StringBuilder().append(a[i]).append(s).toString();
    }

    void plainField(String s) {
        this.field = new StringBuilder().append(this.field).append(s).toString();
    }

    void staticField(String s, int n) {
        shared = new StringBuilder().append(shared).append(s).append(n).toString();
    }

    String local(String s, int n) {
        s = new StringBuilder().append(s).append(n).toString();
        return s;
    }

    void ints(int[] a, int i, int n) {
        a[i] += n;
    }
}
