package repro;

// the decompiler route's t05404 (patch 0037): a throw javac wrote inside a loop, after a try whose catch continues: left
// after the loop, the loop's variable declared outside it (for (p : xs)), which javac refuses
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
                throw new RuntimeException("accepted " + p);
            }
        }
    }

    public static void main(String[] args) {
        run(new String[]{"", ""}, true);
        System.out.println("ok");
    }
}
