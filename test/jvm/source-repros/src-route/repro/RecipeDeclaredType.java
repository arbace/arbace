package repro;

// patch 0048: an operand of a string concatenation whose type only the descriptor of makeConcatWithConstants holds: a widening
// cast (lost), a char conditional of constants (printed as numbers), an int conditional with a char arm (printed as a char),
// and the same after a string's +=
public class RecipeDeclaredType {
    static String widened(int n, long l, float f) {
        return "w" + (double)n + (float)l + (double)f + (long)n;
    }

    static String constants(boolean t) {
        return "c" + (t ? 'a' : 'b') + (t ? 1 : 2);
    }

    static String arm(boolean t, char c) {
        return "n" + (t ? (int)c : 1) + (t ? c : 'z');
    }

    static String appended(String s, boolean t, int n) {
        s += t ? 'a' : 'b';
        s += (double)n;
        return s;
    }
}
