package repro;

// the decompiler route's t03478, t03676, t03826 (patch 0020, the user's ruling J (a)): an unread local initialised by a constant
// that is not final; under -g javac stores it either way, without -g only when it is not a constant variable: the eval's
// class file, compiled without -g, the decompiler's second input
public class ConstantLocalNotFinal {
    static long f(int a) {
        int[] i = new int[a];
        double j = 2.74886;
        long[] k = new long[a];
        long l = k.length + i.length;
        return l;
    }
}
