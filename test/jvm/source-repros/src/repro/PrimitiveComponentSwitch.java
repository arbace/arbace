package repro;

// the decompiler route's t03218 (patch 0042): two record patterns over one record whose first component is primitive, javac's
// typeSwitch over that component (its labels ConstantBootstraps.primitiveClass), each of its cases the rest of one pattern:
// left as SwitchBootstraps.typeSwitch, which javac refuses
public class PrimitiveComponentSwitch {
    sealed interface Shape permits Square, Rect {}
    record Square(int side) implements Shape {}
    record Rect(int w, int h) implements Shape {}

    static int area(Shape s) {
        return switch (s) {
            case Square sq -> sq.side() * sq.side();
            case Rect(int w, int h) when w == h -> -1;
            case Rect(var w, var h) -> w * h;
        };
    }

    public static void main(String[] args) {
        System.out.println(area(new Rect(2, 3)) + " " + area(new Rect(2, 2)) + " " + area(new Square(3)));
    }
}
