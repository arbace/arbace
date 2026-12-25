package repro;

public class AssertDeclaredMessage {
    static void constant(boolean t) {
        assert t : 'c';
    }

    static void widened(boolean t, int n) {
        assert t : (double)n;
    }

    public static void main(String[] args) {
        ClassLoader.getSystemClassLoader().setClassAssertionStatus("repro.AssertDeclaredMessage", true);
        constant(true);
        widened(true, 3);
    }
}
