package repro;

// the control of ConstantLocalNotFinal: an unread constant variable (final, no store without -g) and a constant local that is read
public class ConstantLocalNotFinalControl {
    static long f(int a) {
        int[] i = new int[a];
        final double j = 2.74886;
        long[] k = new long[a];
        long l = k.length + i.length;
        return l;
    }

    static int g(int a) {
        int read = 5;
        return a * read;
    }
}
