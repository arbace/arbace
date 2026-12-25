package repro;

public class RecordPatternInLoopControl {
    record Cell(Object head, Object tail) {
    }

    static int length(Object o) {
        int n = 0;

        while (o instanceof Cell c) {
            n++;
            o = c.tail();
        }

        return n;
    }
}
