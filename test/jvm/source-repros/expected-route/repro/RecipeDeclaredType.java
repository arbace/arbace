package repro;

public class RecipeDeclaredType {
    static String widened(int n, long l, float f) {
        return "w" + (double)n + (float)l + (double)f + (long)n;
    }

    static String constants(boolean t) {
        return "c" + (t ? 'a' : 'b') + (t ? 1 : 2);
    }

    static String arm(boolean t, char c) {
        return "n" + (int)(t ? c : '\u0001') + (t ? c : 'z');
    }

    static String appended(String s, boolean t, int n) {
        s = s + (t ? 'a' : 'b');
        s = s + (double)n;
        return s;
    }
}
