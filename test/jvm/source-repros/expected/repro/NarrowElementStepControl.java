package repro;

public class NarrowElementStepControl {
    static int ints(int[] a, int i) {
        return a[i]++ * 10 + a[i];
    }

    static int stored(byte[] b, int i) {
        b[i] = (byte)(b[i] + 2);
        return b[i];
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(ints(new int[]{127}, 0)).append(" ").append(stored(new byte[]{127}, 0)).toString());
    }
}
