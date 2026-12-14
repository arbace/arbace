package repro;

import java.util.function.Supplier;

public class MethodReferenceDesugared {
    static Object arrayClone(int[] a) {
        Supplier<Object> s = a::clone;
        return s.get();
    }

    static Object fieldInitialiser() {
        return new MethodReferenceDesugared.Super() {
            Runnable r = super::plain;
        };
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

    static class Sub extends MethodReferenceDesugared.Super {
        @Override
        void m(Object... vi) {
        }

        MethodReferenceDesugared.Pair varargsSuper() {
            return super::m;
        }
    }
}
