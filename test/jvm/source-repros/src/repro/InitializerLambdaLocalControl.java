package repro;

import java.util.function.Supplier;

// the control of InitializerLambdaLocal: local classes of a method, created in the method and in a lambda of the method
public class InitializerLambdaLocalControl {
    static int direct() {
        String s0 = "hello";
        class Local {
            int i = s0.length();
        }
        return new Local().i;
    }

    static int throughLambda() {
        String s0 = "hello";
        class Local {
            int i = s0.length();
        }
        return ((Supplier<Integer>) () -> new Local().i).get();
    }
}
