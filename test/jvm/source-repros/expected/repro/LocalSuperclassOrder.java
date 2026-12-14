package repro;

public class LocalSuperclassOrder {
    public static void main(String[] args) {
        class A {
        }


        class B extends A {
        }

        System.out.println(B.class.getSuperclass().getSimpleName());
    }
}
