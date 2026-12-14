package repro;

// the control of CaseStoreStatement: switch expressions, the store after the switch
public class CaseStoreStatementControl {
    static String one(int x) throws Exception {
        String s = switch (x) {
            case 0 -> "a";
            case 1 -> "b";
            default -> throw new Exception("Unknown ");
        };
        return s;
    }

    static String two(int x) {
        String s = switch (x) {
            case 0 -> "a";
            case 1 -> "b";
            default -> "c";
        };
        return s;
    }
}
