package repro;

public class BoxedConditionalArmsControl {
    static Object same(boolean t, Integer i, Integer j) {
        return t ? i : j;
    }

    static double number(boolean t, Integer i, Double d) {
        return t ? i.intValue() : d;
    }
}
