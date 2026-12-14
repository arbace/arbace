package repro;

public class QualifiedAnonymousInnerControl<U> {
    static <U> Object make(QualifiedAnonymousInnerControl<U> o) {
        QualifiedAnonymousInnerControl<U>.Box<Integer> b = o.new Box<>(Integer.valueOf(1));
        return b.t;
    }

    class Box<T> {
        T t;

        Box(T t) {
            this.t = t;
        }
    }
}
