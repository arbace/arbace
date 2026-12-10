package repro;

import java.util.function.Supplier;

public class InitializerLambdaLocal {
    static Supplier<Integer> statics = () -> {
        String s0 = "hello";

        class Local {
            int i = s0.length();
        }

        return Integer.valueOf((new Local()).i);
    };
    int base = 3;
    Supplier<Integer> instance = () -> {
        int i0 = 6;

        class Local {
            int i = InitializerLambdaLocal.this.base + i0;
        }

        return Integer.valueOf((new Local()).i);
    };
}
