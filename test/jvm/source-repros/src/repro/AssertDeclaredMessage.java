package repro;

// patch 0048: an assertion's message whose type only AssertionError's constructor holds: a char constant (printed as a number)
// and a widening cast (lost)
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
