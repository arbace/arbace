package repro;

// the decompiler route's t05404 (patch 0038): a catch that continues the loop, the try followed by a throw: the update
// javac's continue jumps to taken from the catch, its continue dropped (catch (E e) { }, the throw then run), and an array
// foreach left an indexed loop whose temporaries take slots before a later local's
public class ContinueFromCatch {
    static void check(String s) {
        if (s.isEmpty()) {
            throw new IllegalArgumentException();
        }
    }

    static void indexed(String[] xs) {
        for (int i = 0; i < xs.length; i++) {
            try {
                check(xs[i]);
            } catch (IllegalArgumentException ex) {
                continue;
            }
            throw new RuntimeException("accepted " + i);
        }
    }

    static void each(String[] xs) {
        for (String p : xs) {
            try {
                check(p);
            } catch (IllegalArgumentException ex) {
                continue;
            }
            throw new RuntimeException("accepted " + p);
        }
        String[] later = {"x"};
        System.out.println(later.length);
    }

    public static void main(String[] args) {
        indexed(new String[]{""});
        each(new String[]{""});
    }
}
