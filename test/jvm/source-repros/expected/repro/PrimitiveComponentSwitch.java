package repro;

public class PrimitiveComponentSwitch {
    static int area(PrimitiveComponentSwitch.Shape s) {
        while (true) {
            return switch (s) {
                case PrimitiveComponentSwitch.Square sq -> sq.side() * sq.side();
                case PrimitiveComponentSwitch.Rect(int w, int h) when w == h -> -1;
                case PrimitiveComponentSwitch.Rect(int w, int h) -> w * h;
            };
        }
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(area(new PrimitiveComponentSwitch.Rect(2, 3))).append(" ").append(area(new PrimitiveComponentSwitch.Rect(2, 2))).append(" ").append(area(new PrimitiveComponentSwitch.Square(3))).toString());
    }

    sealed interface Shape permits PrimitiveComponentSwitch.Square, PrimitiveComponentSwitch.Rect {
    }

    record Square(int side) implements PrimitiveComponentSwitch.Shape {
    }

    record Rect(int w, int h) implements PrimitiveComponentSwitch.Shape {
    }
}
