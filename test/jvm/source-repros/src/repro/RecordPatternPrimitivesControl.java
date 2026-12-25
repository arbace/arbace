package repro;

public class RecordPatternPrimitivesControl {
    record Circle(double r) {
    }

    static double radius(Object o) {
        return switch (o) {
            case Circle c -> c.r();
            default -> 0.0;
        };
    }
}
