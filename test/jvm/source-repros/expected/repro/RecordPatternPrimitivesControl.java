package repro;

public class RecordPatternPrimitivesControl {
    static double radius(Object o) {
        return switch (o) {
            case RecordPatternPrimitivesControl.Circle c -> c.r();
            default -> 0.0;
        };
    }

    record Circle(double r) {
    }
}
