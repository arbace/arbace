package repro;

// patch 0053: a static field set from another constant's field, a lambda that reads the field it sets, a private method that a
// subclass's method of the same name does not override
public class EnumSiblingField {
    enum Level {
        LOW(1),
        HIGH(9);

        static final int SUM = LOW.w + HIGH.w;
        final int w;

        Level(int w) {
            this.w = w;
        }
    }

    static java.util.function.IntUnaryOperator fact = n -> n < 2 ? 1 : n * EnumSiblingField.fact.applyAsInt(n - 1);

    private int size() {
        return 1;
    }

    static class Sub extends EnumSiblingField {
        int size() {
            return 2;
        }
    }
}
