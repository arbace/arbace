package repro;

public class ConstantLocalNotFinal {
    static long f(int a) {
        int[] i = new int[a];
        double j = 2.74886;
        long[] k = new long[a];
        long l = k.length + i.length;
        return l;
    }
}
