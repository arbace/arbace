package repro;

// the decompiler route's t06116 (patch 0032): a qualified creation of an anonymous subclass of a generic inner class of a
// generic class: printed o.new QualifiedAnonymousInner<U>.Box<Integer>(1) {}, which javac refuses
public class QualifiedAnonymousInner<U> {
    class Box<T> {
        T t;

        Box(T t) {
            this.t = t;
        }
    }

    static <U> Object make(QualifiedAnonymousInner<U> o) {
        QualifiedAnonymousInner<U>.Box<Integer> b = o.new Box<Integer>(1) {};
        return b.t;
    }
}
