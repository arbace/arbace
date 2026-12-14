package repro;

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
