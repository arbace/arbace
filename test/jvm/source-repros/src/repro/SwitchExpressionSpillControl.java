package repro;

// the control of SwitchExpressionSpill: a switch with a synchronized case and no operand below the selector, so no spill
public class SwitchExpressionSpillControl {
    static int plain(String[] args) {
        int i = switch (args.length) {
            case 0 -> 5;
            default -> {
                synchronized (args) {
                    yield 1;
                }
            }
        };
        return i + 2;
    }

    public static void main(String[] args) {
        System.out.println(plain(args));
    }
}
