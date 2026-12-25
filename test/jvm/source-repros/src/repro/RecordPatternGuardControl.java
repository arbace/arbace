package repro;

public class RecordPatternGuardControl {
    record Pair(String a, String b) {
    }

    static String either(Object o) {
        return switch (o) {
            case Pair(String a, String b) -> a + b;
            default -> "?";
        };
    }
}
