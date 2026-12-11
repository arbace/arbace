package repro;

import java.util.Iterator;
import java.util.List;

// the control of SelfBreakPastDeclaration: no local in the guarded if
public class SelfBreakPastDeclarationControl {
    static void each(int[] ops, List<Object> l, List<Object> pending) {
        for (int i = 0; i < ops.length; i++) {
            switch (ops[i]) {
                case 87:
                    Object popped = l.remove(0);
                    if (popped == null) {
                        pending.add(ops);
                    }

                    if (!l.isEmpty() && i >= 2) {
                        l.clear();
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
