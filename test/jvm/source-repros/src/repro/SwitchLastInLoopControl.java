package repro;

// the control of SwitchLastInLoop: a switch followed by a statement in its loop, a last case that continues, and an exit after
// the loop
public class SwitchLastInLoopControl {
    static long count;

    static void statementAfter(int a, int b) {
        for (int i = 0; 2 > i; i++) {
            switch (a) {
                case 66:
                    count -= b;
                    break;
            }
            count++;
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
            }
            count += 2;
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

    // a switch in an if in a loop, its default an exit and its breaks reaching the statement after it (String.translateEscapes'
    // shape): no case's break is the loop's exit
    static int escapes(char[] chars) {
        int from = 0;
        int to = 0;
        while (from < chars.length) {
            char ch = chars[from++];
            if (ch == '\\') {
                ch = from < chars.length ? chars[from++] : '\0';
                switch (ch) {
                    case 'n':
                        ch = '\n';
                        break;
                    case '\\':
                        break;
                    case '\r':
                        continue;
                    default:
                        throw new IllegalArgumentException("bad " + ch);
                }
            }

            chars[to++] = ch;
        }

        return to;
    }
}
