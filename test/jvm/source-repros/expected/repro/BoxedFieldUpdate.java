package repro;

public class BoxedFieldUpdate<T> {
    T value;
    Byte small;

    static void run(BoxedFieldUpdate<Integer> i, BoxedFieldUpdate<Byte> b) {
        i.value++;
        --i.value;
        i.value += 2;
        b.small++;
        ++b.small;
    }
}
