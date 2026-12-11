package repro;

import java.util.Collection;
import java.util.List;
import java.util.Objects;
import java.util.function.Supplier;

public class MethodReferenceDesugaredControl {
    static Object arrayClone(int[] a) {
        Supplier<Object> s = () -> a.clone();
        return s.get();
    }

    static Object inMethod() {
        return new MethodReferenceDesugaredControl.Super() {
            Runnable r() {
                return () -> super.plain();
            }
        };
    }

    static boolean removeAll(Collection<?> c, List<Object> l) {
        Objects.requireNonNull(c);
        return l.removeIf(e -> c.contains(e));
    }

    interface Pair {
        void m(Integer var1, Integer var2);
    }

    static class Super {
        void m(Object... vi) {
        }

        void plain() {
        }
    }

    static class Sub extends MethodReferenceDesugaredControl.Super {
        @Override
        void m(Object... vi) {
        }

        MethodReferenceDesugaredControl.Pair varargsSuper() {
            return (a, b) -> super.m(a, b);
        }

        Runnable direct() {
            return this::plain;
        }
    }
}
