package repro;

public class RecordPatternGuardControl {
    static String either(Object o) {
        return switch (o) {
            case RecordPatternGuardControl.Pair(String a, String b) -> new StringBuilder().append(a).append(b).toString();
            default -> "?";
        };
    }

    record Pair(String a, String b) {
    }
}
