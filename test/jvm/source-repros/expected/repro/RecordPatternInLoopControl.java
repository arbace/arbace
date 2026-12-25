package repro;

public class RecordPatternInLoopControl {
    static int length(Object o) {
        int n = 0;

        RecordPatternInLoopControl.Cell c;
        while (o instanceof RecordPatternInLoopControl.Cell) {
            c = (RecordPatternInLoopControl.Cell)o;
            n++;
            o = c.tail();
        }

        return n;
    }

    record Cell(Object head, Object tail) {
    }
}
