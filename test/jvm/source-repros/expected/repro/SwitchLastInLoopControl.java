package repro;

public class SwitchLastInLoopControl {
    static long count;

    static void statementAfter(int a, int b) {
        for (int i = 0; 2 > i; i++) {
            switch (a) {
                case 66:
                    count -= b;
                default:
                    count++;
            }
        }
    }

    static void lastContinues(int a, int b) {
        for (int i = 0; i < b; i++) {
            switch (a) {
                case 1:
                    count++;
                    break;
                case 2:
                    count--;
                    continue;
                default:
            }

            count += 2L;
        }
    }

    static void exitAfterLoop(int[] xs) {
        for (int i = 0; i < 3; i++) {
            if (xs[i] == 0) {
                return;
            }
        }

        throw new Error();
    }

    static int escapes(char[] chars) {
        int from = 0;
        int to = 0;

        while (from < chars.length) {
            char ch = chars[from++];
            if (ch == '\\') {
                ch = from < chars.length ? chars[from++] : '\u0000';
                switch (ch) {
                    case 'n':
                        ch = '\n';
                        break;
                    case '\\':
                        break;
                    case '\r':
                        continue;
                    default:
                        throw new IllegalArgumentException(new StringBuilder().append("bad ").append(ch).toString());
                }
            }

            chars[to++] = ch;
        }

        return to;
    }
}
