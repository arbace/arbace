package repro;

import java.util.function.Supplier;

public class LambdaClassTypeVariable {
    static <T> Supplier<Supplier<Object>> wrap(T t) {
        return () -> new Supplier<Object>() {
            T held = t;

            @Override
            public Object get() {
                return this.held;
            }
        };
    }
}
