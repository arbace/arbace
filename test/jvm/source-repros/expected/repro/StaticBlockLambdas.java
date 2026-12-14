package repro;

import java.util.function.IntSupplier;

public class StaticBlockLambdas {
    static int total;

    static {
        IntSupplier one = () -> 1;
        IntSupplier two = () -> 2;
        total = one.getAsInt() + two.getAsInt();
    }

    public StaticBlockLambdas() {
        IntSupplier three = () -> 3;
        total = total + three.getAsInt();
    }

    static int run() {
        IntSupplier four = () -> 4;
        return four.getAsInt() + total;
    }
}
