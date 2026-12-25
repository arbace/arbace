package repro;

// patch 0050: a step or an assignment of a parameter's array element, whose cast to int says that a number is wanted: "" + (int)c[0]++
// printed the char
public class ElementStepType {
    static String stepped(char[] c) {
        return "s" + (int)c[0]++;
    }

    static String assigned(char[] c) {
        return "a" + (int)(c[0] = 'q');
    }

    static int read(char[] q) {
        int r = q[0]++;
        return r;
    }
}
