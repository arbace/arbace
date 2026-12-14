package repro;

public class SwitchExpressionSpill {
    static int plain(String[] args) {
        int i;

        i = 2 + switch (args.length) {
            default -> {
                synchronized (args) {
                    yield 1;
                }
            }
        };
        return i;
    }

    static int pattern(String[] args) {
        int i;

        i = 2 + switch (args) {
            case String[] a -> {
                synchronized (args) {
                    yield a.length + 1;
                }
            }
        };
        return i;
    }

    public static void main(String[] args) {
        System.out.println(new StringBuilder().append(plain(args)).append(" ").append(pattern(args)).toString());
    }
}
