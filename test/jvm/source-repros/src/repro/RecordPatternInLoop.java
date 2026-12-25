package repro;

// patch 0051: a record pattern in a loop's condition was not found again, and its component's read was printed as a cast of the
// component to the record
public class RecordPatternInLoop {
    record Cell(Object head, Object tail) {
    }

    static int length(Object o) {
        int n = 0;

        while (o instanceof Cell(Object head, Object tail)) {
            n++;
            o = tail;
        }

        return n;
    }
}
