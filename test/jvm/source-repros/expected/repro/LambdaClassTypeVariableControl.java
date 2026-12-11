package repro;

import java.util.function.Supplier;

public class LambdaClassTypeVariableControl {
    static <T> Supplier<Object> wrap(final T t) {
        return new Supplier<Object>() {
            T held = t;

            @Override
            public Object get() {
                return this.held;
            }
        };
    }
}
