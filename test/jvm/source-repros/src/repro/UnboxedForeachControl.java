package repro;

// the control of UnboxedForeach: a foreach over boxed elements kept boxed, and an indexed loop unboxing its element
public class UnboxedForeachControl {
    static <E extends Integer> void run(E[] a) {
        for (Integer i : a) {
            System.out.println(i);
        }
        for (int k = 0; k < a.length; k++) {
            int i = a[k];
            System.out.println(i / 4);
        }
    }
}
