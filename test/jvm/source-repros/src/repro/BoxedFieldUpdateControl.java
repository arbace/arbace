package repro;

// the control of BoxedFieldUpdate: a primitive field's and a local's updates, and a boxed field stored through a local the
// source names
public class BoxedFieldUpdateControl {
    int count;
    Integer boxed;

    static void run(BoxedFieldUpdateControl c, int k) {
        c.count++;
        ++c.count;
        k++;
        BoxedFieldUpdateControl t = c;
        t.boxed = Integer.valueOf(t.boxed + 1);
        System.out.println(k);
    }
}
