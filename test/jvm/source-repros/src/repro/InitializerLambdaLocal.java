package repro;

import java.util.function.Supplier;

// the decompiler route's t06155 (patch 0005): a local class declared in a lambda of a field initializer has an
// EnclosingMethod attribute without a method; written as a top-level class Outer$1Local, javac refuses its creation or
// compiles other code
public class InitializerLambdaLocal {
    static Supplier<Integer> statics = () -> {
        String s0 = "hello";
        class Local {
            int i = s0.length();
        }
        return new Local().i;
    };

    int base = 3;

    Supplier<Integer> instance = () -> {
        int i0 = 6;
        class Local {
            int i = base + i0;
        }
        return new Local().i;
    };
}
