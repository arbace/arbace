package repro;

public class QualifiedSuperCallControl {
    public static void main(String[] args) {
        System.out.println(new QualifiedSuperCallControl().new Sub() != null);
    }

    class Inner {
    }

    class Sub extends QualifiedSuperCallControl.Inner {
    }
}
