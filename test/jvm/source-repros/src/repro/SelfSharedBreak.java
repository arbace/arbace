package repro;

import java.util.Iterator;
import java.util.List;

// check self (patch 0045): a switch arm's guard whose break javac chained into the arm's written break, the
// nested ifs' jumps landing on it: one if, then the break, not an if/else of breaks
public class SelfSharedBreak {
    static void each(int[] ops, List<Object> l, List<Object> pending) {
        for (int i = 0; i < ops.length; i++) {
            switch (ops[i]) {
                case 87:
                    if (!l.isEmpty()) {
                        Object last = l.get(l.size() - 1);
                        if (last instanceof String && ((String)last).length() > 1) {
                            String s = (String)last;
                            if (i + 1 < ops.length && (!s.isEmpty() && s.startsWith("a") || s.isEmpty() && s.endsWith("b")) && i >= 2) {
                                l.clear();
                            }
                        }
                    }
                    break;
                case 199:
                    l.add(ops);
            }

            if (!pending.isEmpty()) {
                for (Iterator<Object> it = pending.iterator(); it.hasNext();) {
                }
            }
        }
    }
}
