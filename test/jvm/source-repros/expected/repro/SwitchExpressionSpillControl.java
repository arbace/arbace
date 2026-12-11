package repro;

public class SwitchExpressionSpillControl {
    static int plain(String[] args) {
        int i;

        i = switch (args.length) {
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
