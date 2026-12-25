package repro;

// patch 0051: primitive components of a record pattern in a switch, whose test javac writes as a constant
public class RecordPatternPrimitives {
    sealed interface Shape permits Circle, Box {
    }

    record Circle(double r) implements Shape {
    }

    record Box(double w, double h) implements Shape {
    }

    static double area(Shape s) {
        return switch (s) {
            case Circle(double r) -> r;
            case Box(double w, double h) when w == h -> w * w;
            case Box(double w, double h) -> w * h;
        };
    }
}
