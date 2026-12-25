package repro;

public class GenericFieldArms {
    static Object chosen(boolean t, GenericFieldArms.Cell<Integer> i, Double d) {
        return t ? (Number)i.v : (Number)d;
    }

    static class Cell<T> {
        T v;
    }
}
