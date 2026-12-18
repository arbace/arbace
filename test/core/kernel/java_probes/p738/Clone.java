package p738;

public class Clone {
    static class A implements Cloneable {
        int x = 1;
        public Object clone() throws CloneNotSupportedException { return super.clone(); }
    }
    static class B extends A { int y = 2; }
    public static void main(String[] args) throws Exception {
        B b = new B();
        A c = (A) b.clone();
        System.out.println("clone: " + (c != b) + " " + c.getClass().getSimpleName() + " " + c.x + " " + ((B) c).y);
    }
}
