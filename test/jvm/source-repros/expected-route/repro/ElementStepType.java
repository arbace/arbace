package repro;

public class ElementStepType {
    static String stepped(char[] c) {
        return "s" + (int)(c[0]++);
    }

    static String assigned(char[] c) {
        return "a" + (int)(c[0] = (char)113);
    }

    static int read(char[] q) {
        int r = q[0]++;
        return r;
    }
}
