package repro;

public class SharedRecordRestartControl {
    static int area(SharedRecordRestartControl.Shape s) {
        return switch (s) {
            case SharedRecordRestartControl.Square(int side) -> side * side;
            case SharedRecordRestartControl.Rect r -> r.w() * r.h();
        };
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(area(new SharedRecordRestartControl.Rect(2, 3))).append(" ").append(area(new SharedRecordRestartControl.Square(3))).toString());
    }

    sealed interface Shape permits SharedRecordRestartControl.Square, SharedRecordRestartControl.Rect {
    }

    record Square(int side) implements SharedRecordRestartControl.Shape {
    }

    record Rect(int w, int h) implements SharedRecordRestartControl.Shape {
    }
}
