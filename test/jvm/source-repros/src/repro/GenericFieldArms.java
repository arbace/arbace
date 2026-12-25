package repro;

// patch 0054: a conditional's arm that is a field of a generic class: the class file's field is an Object, its value's box a number
public class GenericFieldArms {
    static class Cell<T> {
        T v;
    }

    static Object chosen(boolean t, GenericFieldArms.Cell<Integer> i, Double d) {
        return t ? (Number)i.v : (Number)d;
    }
}
