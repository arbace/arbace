package repro;

// check self (patch 0046, narrowed): a then ending in a switch's break inside a loop, the switch's end a goto onto the loop's head:
// javac resolved the break there, not a continue, so the if/else is kept (java.util.regex.Pattern.ref's shape)
public class SelfSwitchBreakInLoop {
    private final StringBuilder in;
    private int at;
    private final int limit;

    SelfSwitchBreakInLoop(String s, int limit) { this.in = new StringBuilder(s); this.limit = limit; }

    private int peek() { return at < in.length() ? in.charAt(at) : -1; }

    private void read() { at++; }

    int number(int n) {
        boolean done = false;
        while (!done) {
            int ch = peek();
            switch (ch) {
                case '0', '1', '2', '3', '4', '5', '6', '7', '8', '9' -> {
                    int next = n * 10 + (ch - '0');
                    if (next > limit) {
                        done = true;
                        break;
                    }
                    n = next;
                    read();
                }
                default -> done = true;
            }
        }
        return n;
    }
}
