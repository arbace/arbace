package repro;

// the control of LocalSuperclassOrder: two local classes, the subclass's superclass used by a statement first
public class LocalSuperclassOrderControl {
    public static void main(String[] args) {
        class A {
        }
        System.out.println(new A());
        class B extends A {
        }
        System.out.println(B.class.getSuperclass().getSimpleName());
    }
}
