package repro;

import java.util.function.Supplier;

// the control of LambdaClassTypeVariable: the anonymous class created in the method itself
public class LambdaClassTypeVariableControl {
    static <T> Supplier<Object> wrap(T t) {
        return new Supplier<Object>() {
            T held = t;

            @Override
            public Object get() {
                return held;
            }
        };
    }
}
