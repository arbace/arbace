package repro;

// the control of NarrowElementStep: the same steps of an int array's element, and a store of the narrowed sum that is no step
public class NarrowElementStepControl {
    static int ints(int[] a, int i) {
        return a[i]++ * 10 + a[i];
    }

    static int stored(byte[] b, int i) {
        b[i] = (byte)(b[i] + 2);
        return b[i];
    }

    public static void main(String[] args) {
        System.out.println(ints(new int[]{127}, 0) + " " + stored(new byte[]{127}, 0));
    }
}
