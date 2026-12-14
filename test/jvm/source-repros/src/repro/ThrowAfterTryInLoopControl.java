package repro;

// the control of ThrowAfterTryInLoop: the throw in the same block as the call before it, no try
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
                throw new RuntimeException("accepted " + p);
            }
        }
    }

    public static void main(String[] args) {
        run(new String[0], true);
        System.out.println("ok");
    }
}
