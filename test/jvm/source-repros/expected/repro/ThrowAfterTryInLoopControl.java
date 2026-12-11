package repro;

public class ThrowAfterTryInLoopControl {
    static void check(String s) {
        if (s.isEmpty()) {
            throw new IllegalArgumentException();
        }
    }

    static void run(String[] xs, boolean c) {
        for (String p : xs) {
            if (c) {
                check(p);
                throw new RuntimeException(new StringBuilder().append("accepted ").append(p).toString());
            }
        }
    }

    public static void main(String[] args) {
        run(new String[0], true);
        System.out.println("ok");
    }
}
