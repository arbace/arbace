package repro;

import java.util.function.IntSupplier;

public class StaticBlockLambdasControl {
    static int total;

    static int run() {
        IntSupplier four = () -> 4;
        return four.getAsInt() + total;
    }

    static {
        IntSupplier one = () -> 1;
        IntSupplier two = () -> 2;
        total = one.getAsInt() + two.getAsInt();
    }
}
