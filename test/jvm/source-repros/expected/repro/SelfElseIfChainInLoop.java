package repro;

import java.util.List;

public class SelfElseIfChainInLoop {
    private int pos;
    private int mode;
    private final List<String> tokens;
    private List<String> pushed;
    private boolean pushBack;

    SelfElseIfChainInLoop(List<String> tokens) {
        this.tokens = tokens;
    }

    private String token() {
        return this.pos < this.tokens.size() ? this.tokens.get(this.pos) : "";
    }

    private void next() {
        this.pos++;
    }

    private boolean is(int m) {
        return (this.mode & m) != 0;
    }

    private List<String> marks() {
        return this.token().equals("@") ? List.of("@") : List.of();
    }

    private String fail(int at) {
        return new StringBuilder().append("fail").append(at).toString();
    }

    String chain(String t, String args) {
        if (args != null) {
            this.fail(0);
        }

        while (true) {
            int start = this.pos;
            List<String> marks = this.marks();
            if (this.token().equals("[")) {
                this.next();
                if (this.is(2)) {
                    int prev = this.mode;
                    this.mode = 2;
                    if (this.token().equals("]")) {
                        this.next();
                        t = new StringBuilder().append(t).append("[]").toString();
                        if (this.token().equals("::")) {
                            this.mode = 1;
                            continue;
                        } else {
                            if (!marks.isEmpty()) {
                                t = new StringBuilder().append(marks).append(t).toString();
                            }

                            return t;
                        }
                    }

                    this.mode = prev;
                }

                if (this.is(1)) {
                    this.mode = 1;
                    String index = this.token();
                    t = new StringBuilder().append(t).append("[").append(index).append(start).append("]").toString();
                }

                this.next();
            } else if (this.token().equals(".")) {
                this.next();
                args = this.token().equals("<") ? "<>" : null;
                if (this.token().equals("super") && this.is(1)) {
                    this.mode = 1;
                    t = new StringBuilder().append(t).append(".super").toString();
                    this.next();
                    t = new StringBuilder().append(t).append(args).toString();
                    args = null;
                } else if (this.token().equals("new") && this.is(1)) {
                    if (args != null) {
                        return this.fail(this.pos);
                    }

                    this.mode = 1;
                    int at = this.pos;
                    this.next();
                    if (this.token().equals("<")) {
                        args = new StringBuilder().append("<").append(at).toString();
                    }

                    t = new StringBuilder().append(t).append(".new").append(args).toString();
                    args = null;
                } else {
                    List<String> notes = null;
                    if (this.is(2) && this.token().equals("@")) {
                        notes = this.marks();
                    }

                    t = new StringBuilder().append(t).append(".").append(this.token()).toString();
                    if (this.pos <= this.tokens.size() / 2 && this.token().equals("@")) {
                        break;
                    }

                    if (notes != null && !notes.isEmpty()) {
                        t = new StringBuilder().append(notes).append(t).toString();
                    }

                    t = new StringBuilder().append(t).append(args).toString();
                    args = null;
                }
            } else if (this.is(1) && this.token().equals("::")) {
                this.mode = 1;
                if (args != null) {
                    return this.fail(this.pos);
                }

                this.next();
                t = new StringBuilder().append(t).append("::").append(start).toString();
            } else {
                if (!marks.isEmpty()) {
                    if (this.pushBack) {
                        this.pushed = marks;
                    } else {
                        return this.fail(start);
                    }
                }
                break;
            }
        }

        while (this.token().equals("++") && this.is(1)) {
            this.mode = 1;
            t = new StringBuilder().append(t).append("++").toString();
            this.next();
        }

        return t;
    }
}
