package repro;

import java.util.Iterator;
import java.util.List;

// check self (patch 0045): SelfSharedBreak's arm after a declaration whose scope runs past the break: no
// braces pinned around the arm
public class SelfBreakPastDeclaration {
    static void each(int[] ops, List<Object> l, List<Object> pending) {
        for (int i = 0; i < ops.length; i++) {
            switch (ops[i]) {
                case 87:
                    Object popped = l.remove(0);
                    if (popped == null) {
                        pending.add(ops);
                    }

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
