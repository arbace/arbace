package repro;

public class UnboxedForeachControl {
    static <E extends Integer> void run(E[] a) {
        for (Integer i : a) {
            System.out.println(i);
        }

        for (int k = 0; k < a.length; k++) {
            int i = a[k];
            System.out.println(i / Integer.BYTES);
        }
    }
}
