package repro;

public class RecordPatternPrimitives {
    static double area(RecordPatternPrimitives.Shape s) {
        while (true) {
            return switch (s) {
                case RecordPatternPrimitives.Circle(double r) -> r;
                case RecordPatternPrimitives.Box(double w, double h) when w == h -> w * w;
                case RecordPatternPrimitives.Box(double w, double h) -> w * h;
            };
        }
    }

    sealed interface Shape permits RecordPatternPrimitives.Circle, RecordPatternPrimitives.Box {
    }

    record Circle(double r) implements RecordPatternPrimitives.Shape {
    }

    record Box(double w, double h) implements RecordPatternPrimitives.Shape {
    }
}
