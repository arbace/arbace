package p738;

import java.util.function.Supplier;

// A lambda reading a pattern binding of the method it is made in (an instanceof's, a switch's case, a static
// initializer's): the binding is effectively final, captured as any local.
public class PatLambda {
    static Object one = 1;
    static Number fromInit = (one instanceof Integer i) ? ((Supplier<Integer>) () -> i + 100).get() : null;

    static String ofInstanceof(Object x) {
        if (x instanceof String s) {
            Supplier<String> f = () -> "string " + s.length();
            return f.get();
        }
        return "other";
    }

    static int ofSwitch(Object x) {
        switch (x) {
            case Number n: {
                Supplier<Integer> f = () -> (n instanceof Integer k) ? k * 2 : -1;
                return f.get();
            }
            default:
                return 0;
        }
    }

    public static void main(String[] args) {
        System.out.println(ofInstanceof("abc") + ", " + ofInstanceof(4));
        System.out.println(ofSwitch(21) + " " + ofSwitch(2.5) + " " + ofSwitch("x"));
        System.out.println("init " + fromInit);
    }
}
