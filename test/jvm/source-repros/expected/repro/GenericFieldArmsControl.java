package repro;

public class GenericFieldArmsControl {
    static Object same(boolean t, GenericFieldArmsControl.Cell<Integer> i, Integer j) {
        return t ? i.v : j;
    }

    static class Cell<T> {
        T v;
    }
}
