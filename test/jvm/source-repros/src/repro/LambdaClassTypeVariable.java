package repro;

import java.util.function.Supplier;

// the decompiler route's t06199 (patch 0025): an anonymous class created in a lambda, with a field of the type variable of
// the method around the lambda (T held), printed Object: the lambda's own node was skipped for its parent
public class LambdaClassTypeVariable {
    static <T> Supplier<Supplier<Object>> wrap(T t) {
        return () -> new Supplier<Object>() {
            T held = t;

            @Override
            public Object get() {
                return held;
            }
        };
    }
}
