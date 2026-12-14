package repro;

public class ThrowAfterTryInLoop {
    static void check(String s) {
        if (s.isEmpty()) {
            throw new IllegalArgumentException();
        }
    }

    static void run(String[] xs, boolean c) {
        for (String p : xs) {
            if (c) {
                try {
                    check(p);
                } catch (IllegalArgumentException ex) {
                    continue;
                }

                throw new RuntimeException(new StringBuilder().append("accepted ").append(p).toString());
            }
        }
    }

    public static void main(String[] args) {
        run(new String[]{"", ""}, true);
        System.out.println("ok");
    }
}
