package repro;

import java.util.function.IntSupplier;

// the control of StaticBlockLambdas: a static block of several lambdas written last, after the methods that hold lambdas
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
