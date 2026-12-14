package repro;

import java.util.function.IntSupplier;

// the decompiler route's t06181, t06182 (patch 0019): a static block of several lambdas written before an instance initializer
// and a method that hold lambdas too, javac's lambda methods named and ordered by where the block stands
public class StaticBlockLambdas {
    static int total;

    static {
        IntSupplier one = () -> 1;
        IntSupplier two = () -> 2;
        total = one.getAsInt() + two.getAsInt();
    }

    {
        IntSupplier three = () -> 3;
        total += three.getAsInt();
    }

    static int run() {
        IntSupplier four = () -> 4;
        return four.getAsInt() + total;
    }
}
