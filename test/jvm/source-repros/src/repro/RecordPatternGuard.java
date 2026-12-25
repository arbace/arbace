package repro;

// patch 0051: a record pattern's guard in a switch, whose restart was left in the case's body as a store: the guard was lost
public class RecordPatternGuard {
    record Pair(String a, String b) {
    }

    static String longer(Object o) {
        return switch (o) {
            case Pair(String a, String b) when a.length() > b.length() -> "a" + a;
            case Pair p -> "p" + p;
            default -> "?";
        };
    }
}
