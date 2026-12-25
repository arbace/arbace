package repro;

// the control of AssertDeclaredMessage: a message of the constructor's own type, and none
public class AssertDeclaredMessageControl {
    static void number(boolean t, int n) {
        assert t : n;
    }

    static void none(boolean t) {
        assert t;
    }

    public static void main(String[] args) {
        number(true, 3);
        none(true);
    }
}
