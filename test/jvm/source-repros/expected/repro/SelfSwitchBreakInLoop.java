package repro;

public class SelfSwitchBreakInLoop {
    private final StringBuilder in;
    private int at;
    private final int limit;

    SelfSwitchBreakInLoop(String s, int limit) {
        this.in = new StringBuilder(s);
        this.limit = limit;
    }

    private int peek() {
        return this.at < this.in.length() ? this.in.charAt(this.at) : -1;
    }

    private void read() {
        this.at++;
    }

    int number(int n) {
        boolean done = false;

        while (!done) {
            int ch = this.peek();
            switch (ch) {
                case 48:
                case 49:
                case 50:
                case 51:
                case 52:
                case 53:
                case 54:
                case 55:
                case 56:
                case 57: {
                    int next = n * 10 + (ch - 48);
                    if (next > this.limit) {
                        done = true;
                    } else {
                        n = next;
                        this.read();
                    }
                    break;
                }
                default:
                    done = true;
            }
        }

        return n;
    }
}
