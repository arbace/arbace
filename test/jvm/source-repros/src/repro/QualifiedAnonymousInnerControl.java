package repro;

// the control of QualifiedAnonymousInner: the same qualified creation of the inner class, not anonymous
public class QualifiedAnonymousInnerControl<U> {
    class Box<T> {
        T t;

        Box(T t) {
            this.t = t;
        }
    }

    static <U> Object make(QualifiedAnonymousInnerControl<U> o) {
        QualifiedAnonymousInnerControl<U>.Box<Integer> b = o.new Box<Integer>(1);
        return b.t;
    }
}
