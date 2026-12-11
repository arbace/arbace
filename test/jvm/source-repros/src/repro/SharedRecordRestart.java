package repro;

// the decompiler route's t03218 (patch 0040): a record pattern of two primitive components, javac 26's exact checks of
// each component breaking out to one restart block after the switch, and a guarded record pattern of one component
// sharing its restart with the guard: left as SwitchBootstraps.typeSwitch, which javac refuses
public class SharedRecordRestart {
    sealed interface Shape permits Square, Rect {}
    record Square(int side) implements Shape {}
    record Rect(int w, int h) implements Shape {}

    static int area(Shape s) {
        return switch (s) {
            case Square sq -> sq.side() * sq.side();
            case Rect(int w, int h) -> w * h;
        };
    }

    static int guarded(Shape s) {
        return switch (s) {
            case Square(int side) when side > 2 -> side;
            case Square sq -> 1;
            case Rect r -> 0;
        };
    }

    public static void main(String[] args) {
        System.out.println(area(new Rect(2, 3)) + " " + guarded(new Square(3)) + " " + guarded(new Square(1)));
    }
}
