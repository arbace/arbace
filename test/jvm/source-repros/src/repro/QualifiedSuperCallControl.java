package repro;

// the control of QualifiedSuperCall: an inner class extending a sibling inner class, its superclass constructor call
// qualified by its own outer instance (hidden)
public class QualifiedSuperCallControl {
    class Inner {
    }

    class Sub extends Inner {
        Sub() {
        }
    }

    public static void main(String[] args) {
        System.out.println(new QualifiedSuperCallControl().new Sub() != null);
    }
}
