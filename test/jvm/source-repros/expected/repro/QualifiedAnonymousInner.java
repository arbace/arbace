package repro;

public class QualifiedAnonymousInner<U> {
    static <U> Object make(final QualifiedAnonymousInner<U> o) {
        QualifiedAnonymousInner<U>.Box<Integer> b = o.new Box<Integer>(Integer.valueOf(1)) {};
        return b.t;
    }

    class Box<T> {
        T t;

        Box(T t) {
            this.t = t;
        }
    }
}
