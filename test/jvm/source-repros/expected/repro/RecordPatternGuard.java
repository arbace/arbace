package repro;

public class RecordPatternGuard {
    static String longer(Object o) {
        return switch (o) {
            case RecordPatternGuard.Pair(String a, String b) when a.length() > b.length() -> new StringBuilder().append("a").append(a).toString();
            case RecordPatternGuard.Pair p -> new StringBuilder().append("p").append(p).toString();
            default -> "?";
        };
    }

    record Pair(String a, String b) {
    }
}
