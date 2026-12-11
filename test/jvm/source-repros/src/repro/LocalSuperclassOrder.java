package repro;

// the decompiler route's t05853 (patch 0033): a local class used only as another local class's superclass, printed after
// the subclass, which javac refuses
public class LocalSuperclassOrder {
    public static void main(String[] args) {
        class A {
        }
        class B extends A {
        }
        System.out.println(B.class.getSuperclass().getSimpleName());
    }
}
