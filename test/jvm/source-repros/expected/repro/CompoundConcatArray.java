package repro;

public class CompoundConcatArray {
    private String field = "";

    void element(String[] a, int i, String s, Object t) {
        a[i] += s + t;
    }

    void single(String[] a, int i, char c) {
        a[i] += c;
    }

    void sum(String[] a, int i, int x, int y) {
        a[i] += x + y;
    }

    void field(String s, int n) {
        this.field += s + n;
    }
}
