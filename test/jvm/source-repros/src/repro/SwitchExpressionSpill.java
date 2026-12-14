package repro;

// patch 0043 (the decompiler route's t06413, t06414): a switch expression with an operand below its selector whose one case
// holds a synchronized statement: javac spills the operand into a synthetic local and the result into another, and the case's
// yield flows into the statement after the switch
public class SwitchExpressionSpill {
    static int plain(String[] args) {
        int i = 2 + switch (args.length) {
            default -> {
                synchronized (args) {
                    yield 1;
                }
            }
        };
        return i;
    }

    static int pattern(String[] args) {
        int i = 2 + switch (args) {
            case String[] a -> {
                synchronized (args) {
                    yield a.length + 1;
                }
            }
        };
        return i;
    }

    public static void main(String[] args) {
        System.out.println(plain(args) + " " + pattern(args));
    }
}
