package repro;

import java.util.function.Supplier;

public class InitializerLambdaLocalControl {
    static int direct() {
        String s0 = "hello";

        class Local {
            int i = s0.length();
        }

        return (new Local()).i;
    }

    static int throughLambda() {
        String s0 = "hello";

        class Local {
            int i = s0.length();
        }

        return ((Supplier<Integer>)(() -> Integer.valueOf((new Local()).i))).get();
    }
}
