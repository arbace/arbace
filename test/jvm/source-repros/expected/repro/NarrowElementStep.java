package repro;

public class NarrowElementStep {
    static int bytes(byte[] b, int i) {
        return b[i]++ * 10 + b[i];
    }

    static int shorts(short[] s, int i) {
        return s[i]-- * 10 + s[i];
    }

    static String chars(char[] c, int i) {
        return new StringBuilder().append("<").append((char)(c[i]++)).append(c[i]).append(">").toString();
    }

    static int before(byte[] b, int i) {
        return ++b[i] + --b[i + 1];
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(bytes(new byte[]{127}, 0)).append(" ").append(shorts(new short[]{5}, 0)).append(" ").append(chars(new char[]{'a'}, 0)).append(" ").append(before(new byte[]{1, 7}, 0)).toString());
    }
}
