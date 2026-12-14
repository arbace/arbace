package repro;

public class UnboxedForeach {
    static <E extends Integer> void run(E[] a) {
        for (int i : a) {
            System.out.println(i / Integer.BYTES);
        }

        for (E e : a) {
            System.out.println(e);
        }
    }
}
