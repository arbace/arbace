package repro;

public class PrimitiveComponentSwitchControl {
    static int area(PrimitiveComponentSwitchControl.Shape s) {
        return switch (s) {
            case PrimitiveComponentSwitchControl.Square sq -> sq.side() * sq.side();
            case PrimitiveComponentSwitchControl.Rect r -> r.w() * r.h();
        };
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(area(new PrimitiveComponentSwitchControl.Rect(2, 3))).append(" ").append(area(new PrimitiveComponentSwitchControl.Square(3))).toString());
    }

    sealed interface Shape permits PrimitiveComponentSwitchControl.Square, PrimitiveComponentSwitchControl.Rect {
    }

    record Square(int side) implements PrimitiveComponentSwitchControl.Shape {
    }

    record Rect(int w, int h) implements PrimitiveComponentSwitchControl.Shape {
    }
}
