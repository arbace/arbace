package repro;

import java.util.List;

// check self (patch 0045, narrowed): an else-if chain ending a loop's body, each then jumping to the goto onto the loop's
// head where javac resolved it at a scope's end, not a written continue: the chain merged, no continue written
// (com.sun.tools.javac.parser.JavacParser.term3Rest's shape)
public class SelfElseIfChainInLoop {
    private int pos;
    private int mode;
    private final List<String> tokens;
    private List<String> pushed;
    private boolean pushBack;

    SelfElseIfChainInLoop(List<String> tokens) { this.tokens = tokens; }

    private String token() { return pos < tokens.size() ? tokens.get(pos) : ""; }

    private void next() { pos++; }

    private boolean is(int m) { return (mode & m) != 0; }

    private List<String> marks() { return token().equals("@") ? List.of("@") : List.of(); }

    private String fail(int at) { return "fail" + at; }

    String chain(String t, String args) {
        if (args != null) fail(0);
        while (true) {
            int start = pos;
            final List<String> marks = marks();
            if (token().equals("[")) {
                next();
                if (is(2)) {
                    int prev = mode;
                    mode = 2;
                    if (token().equals("]")) {
                        next();
                        t = t + "[]";
                        if (token().equals("::")) {
                            mode = 1;
                            continue;
                        }
                        if (!marks.isEmpty()) {
                            t = marks + t;
                        }
                        return t;
                    }
                    mode = prev;
                }
                if (is(1)) {
                    mode = 1;
                    String index = token();
                    t = t + "[" + index + start + "]";
                }
                next();
            } else if (token().equals(".")) {
                next();
                args = token().equals("<") ? "<>" : null;
                if (token().equals("super") && is(1)) {
                    mode = 1;
                    t = t + ".super";
                    next();
                    t = t + args;
                    args = null;
                } else if (token().equals("new") && is(1)) {
                    if (args != null) return fail(pos);
                    mode = 1;
                    int at = pos;
                    next();
                    if (token().equals("<")) args = "<" + at;
                    t = t + ".new" + args;
                    args = null;
                } else {
                    List<String> notes = null;
                    if (is(2) && token().equals("@")) {
                        notes = marks();
                    }
                    t = t + "." + token();
                    if (pos <= tokens.size() / 2 && token().equals("@")) {
                        break;
                    }
                    if (notes != null && !notes.isEmpty()) {
                        t = notes + t;
                    }
                    t = t + args;
                    args = null;
                }
            } else if (is(1) && token().equals("::")) {
                mode = 1;
                if (args != null) return fail(pos);
                next();
                t = t + "::" + start;
            } else {
                if (!marks.isEmpty()) {
                    if (pushBack)
                        pushed = marks;
                    else
                        return fail(start);
                }
                break;
            }
        }
        while (token().equals("++") && is(1)) {
            mode = 1;
            t = t + "++";
            next();
        }
        return t;
    }
}
