package repro;

public class EnumSiblingFieldControl {
    static final int ONE = Integer.parseInt("1");
    static final int TWO = ONE + 1;

    int size() {
        return 1;
    }

    static class Sub extends EnumSiblingFieldControl {
        @Override
        int size() {
            return 2;
        }
    }
}
