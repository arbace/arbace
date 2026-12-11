package repro;

// the control of ContinueFromCatch: a catch that continues the loop, the try followed by a statement that completes
public class ContinueFromCatchControl {
    static void check(String s) {
        if (s.isEmpty()) {
            throw new IllegalArgumentException();
        }
    }

    static void each(String[] xs) {
        for (String p : xs) {
            try {
                check(p);
            } catch (IllegalArgumentException ex) {
                continue;
            }
            System.out.println(p);
        }
        String[] later = {"x"};
        System.out.println(later.length);
    }

    public static void main(String[] args) {
        each(new String[]{"", "y"});
    }
}
