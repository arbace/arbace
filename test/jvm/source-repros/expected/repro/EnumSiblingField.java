package repro;

import java.util.function.IntUnaryOperator;

public class EnumSiblingField {
    static IntUnaryOperator fact = n -> n < 2 ? 1 : n * EnumSiblingField.fact.applyAsInt(n - 1);

    private int size() {
        return 1;
    }

    enum Level {
        LOW(1),
        HIGH(9);

        static final int SUM = LOW.w + HIGH.w;
        final int w;

        Level(int w) {
            this.w = w;
        }
    }

    static class Sub extends EnumSiblingField {
        int size() {
            return 2;
        }
    }
}
