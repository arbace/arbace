package repro;

// :compound-concat-array (test/jvm/divergences-source.edn): a[i] += s + t under -XDstringConcat=inline, javac's dup2_x1 of the
// array and its index under the builder; and the same on an instance field (dup_x1 of its receiver)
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
