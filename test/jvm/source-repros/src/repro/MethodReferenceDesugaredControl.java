package repro;

import java.util.function.Supplier;

// the control of MethodReferenceDesugared: the same calls written as lambdas (their methods' parameters the instantiated ones,
// no null check, named after the method), and references javac keeps as direct handles
public class MethodReferenceDesugaredControl {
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
            return (a, b) -> super.m(a, b);
        }

        Runnable direct() {
            return this::plain;
        }
    }

    static Object arrayClone(int[] a) {
        Supplier<Object> s = () -> a.clone();
        return s.get();
    }

    static Object inMethod() {
        return new Super() {
            Runnable r() {
                return () -> super.plain();
            }
        };
    }
}
