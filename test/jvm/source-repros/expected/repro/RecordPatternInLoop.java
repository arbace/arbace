package repro;

public class RecordPatternInLoop {
    static int length(Object o) {
        int n = 0;

        while (o instanceof RecordPatternInLoop.Cell(Object head, Object tail)) {
            n++;
            o = tail;
        }

        return n;
    }

    record Cell(Object head, Object tail) {
    }
}
