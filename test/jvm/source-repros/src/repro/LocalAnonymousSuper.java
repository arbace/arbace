package repro;

import java.util.function.Supplier;

// the decompiler route's t06155 (patch 0006): a local class created only through an anonymous class extending it receives its
// captured variables through the anonymous class's super call; without a creation of its own they were mapped to the outer
// instance
public class LocalAnonymousSuper {
    static int direct() {
        String s0 = "hello";
        int i0 = 6;
        class Local {
            int i = s0.length() + i0;
        }
        return new Local() {}.i;
    }

    static int throughLambda() {
        String s0 = "hello";
        class Local {
            int i = s0.length();
        }
        return ((Supplier<Integer>) () -> new Local() {}.i).get();
    }
}
