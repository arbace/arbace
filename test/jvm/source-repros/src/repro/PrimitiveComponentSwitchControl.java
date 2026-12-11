package repro;

// the control of PrimitiveComponentSwitch: type patterns, no record pattern, so no switch over a component (a record pattern of
// several components needs patch 0040)
public class PrimitiveComponentSwitchControl {
    sealed interface Shape permits Square, Rect {}
    record Square(int side) implements Shape {}
    record Rect(int w, int h) implements Shape {}

    static int area(Shape s) {
        return switch (s) {
            case Square sq -> sq.side() * sq.side();
            case Rect r -> r.w() * r.h();
        };
    }

    public static void main(String[] args) {
        System.out.println(area(new Rect(2, 3)) + " " + area(new Square(3)));
    }
}
