package repro;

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

            throw new RuntimeException(new StringBuilder().append("accepted ").append(i).toString());
        }
    }

    static void each(String[] xs) {
        for (String p : xs) {
            try {
                check(p);
            } catch (IllegalArgumentException ex) {
                continue;
            }

            throw new RuntimeException(new StringBuilder().append("accepted ").append(p).toString());
        }

        String[] later = new String[]{"x"};
        System.out.println(later.length);
    }

    public static void main(String[] args) {
        indexed(new String[]{""});
        each(new String[]{""});
    }
}
