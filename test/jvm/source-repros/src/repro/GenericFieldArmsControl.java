package repro;

public class GenericFieldArmsControl {
    static class Cell<T> {
        T v;
    }

    static Object same(boolean t, GenericFieldArmsControl.Cell<Integer> i, Integer j) {
        return t ? i.v : j;
    }
}
