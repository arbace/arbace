package repro;

public class SharedRecordRestart {
    static int area(SharedRecordRestart.Shape s) {
        return switch (s) {
            case SharedRecordRestart.Square sq -> sq.side() * sq.side();
            case SharedRecordRestart.Rect(int w, int h) -> w * h;
        };
    }

    static int guarded(SharedRecordRestart.Shape s) {
        return switch (s) {
            case SharedRecordRestart.Square(int side) when side > 2 -> side;
            case SharedRecordRestart.Square sq -> 1;
            case SharedRecordRestart.Rect r -> 0;
        };
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(area(new SharedRecordRestart.Rect(2, 3))).append(" ").append(guarded(new SharedRecordRestart.Square(3))).append(" ").append(guarded(new SharedRecordRestart.Square(1))).toString());
    }

    sealed interface Shape permits SharedRecordRestart.Square, SharedRecordRestart.Rect {
    }

    record Square(int side) implements SharedRecordRestart.Shape {
    }

    record Rect(int w, int h) implements SharedRecordRestart.Shape {
    }
}
