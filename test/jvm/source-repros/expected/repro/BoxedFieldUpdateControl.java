package repro;

public class BoxedFieldUpdateControl {
    int count;
    Integer boxed;

    static void run(BoxedFieldUpdateControl c, int k) {
        c.count++;
        c.count++;
        k++;
        BoxedFieldUpdateControl t = c;
        t.boxed = Integer.valueOf(t.boxed + 1);
        System.out.println(k);
    }
}
