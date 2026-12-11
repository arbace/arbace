package repro;

import java.util.function.Supplier;

// the decompiler route's t06177, t06237, t06274 (patch 0016): method references javac turns into lambda methods: super's
// varargs method (the lambda method's parameters the referenced method's, not the instantiated ones), an array's clone on a
// bound receiver (null-checked by Objects.requireNonNull before the capture), and super's method in the field initialiser of an
// anonymous class in a method (the lambda method named after the field)
public class MethodReferenceDesugared {
    interface Pair {
        void m(Integer a, Integer b);
    }

    static class Super {
        void m(Object... vi) {
        }

        void plain() {
        }
    }

    static class Sub extends Super {
        @Override
        void m(Object... vi) {
        }

        Pair varargsSuper() {
            return super::m;
        }
    }

    static Object arrayClone(int[] a) {
        Supplier<Object> s = a::clone;
        return s.get();
    }

    static Object fieldInitialiser() {
        return new Super() {
            Runnable r = super::plain;
        };
    }
}
