package repro;

// patch 0047: a step of a byte, short or char array's element read as a value: the narrowing cast between the sum and the
// store hid the step, so the value was read again after it (int v = b[i]++ printed as b[i]++; int v = b[i]: one more)
public class NarrowElementStep {
    static int bytes(byte[] b, int i) {
        return b[i]++ * 10 + b[i];
    }

    static int shorts(short[] s, int i) {
        return s[i]-- * 10 + s[i];
    }

    static String chars(char[] c, int i) {
        return "<" + c[i]++ + c[i] + ">";
    }

    static int before(byte[] b, int i) {
        return ++b[i] + --b[i + 1];
    }

    public static void main(String[] args) {
        System.out.println(bytes(new byte[]{127}, 0) + " " + shorts(new short[]{5}, 0) + " " + chars(new char[]{'a'}, 0) + " " + before(new byte[]{1, 7}, 0));
    }
}
