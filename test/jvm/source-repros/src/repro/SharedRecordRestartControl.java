package repro;

// the control of SharedRecordRestart: a record pattern of one primitive component, its restart its own, no guard
public class SharedRecordRestartControl {
    sealed interface Shape permits Square, Rect {}
    record Square(int side) implements Shape {}
    record Rect(int w, int h) implements Shape {}

    static int area(Shape s) {
        return switch (s) {
            case Square(int side) -> side * side;
            case Rect r -> r.w() * r.h();
        };
    }

    public static void main(String[] args) {
        System.out.println(area(new Rect(2, 3)) + " " + area(new Square(3)));
    }
}
