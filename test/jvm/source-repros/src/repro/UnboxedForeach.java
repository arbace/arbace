package repro;

// the decompiler route's t06122 (patch 0027): an array foreach whose element is unboxed into the loop's variable, left an
// indexed loop over javac's temporaries, which a later foreach's temporaries then took other slots from
public class UnboxedForeach {
    static <E extends Integer> void run(E[] a) {
        for (int i : a) {
            System.out.println(i / 4);
        }
        for (E e : a) {
            System.out.println(e);
        }
    }
}
