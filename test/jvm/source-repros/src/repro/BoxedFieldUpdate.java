package repro;

// the decompiler route's t06039 (patch 0029): updates of a boxed field, generic and not, which javac's Lower writes with the
// receiver in a temporary (and the old value in another for a postfix one): printed as those temporaries' statements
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
