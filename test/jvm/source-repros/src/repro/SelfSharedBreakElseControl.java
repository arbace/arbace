package repro;

import java.util.Iterator;
import java.util.List;

// the control of SelfSharedBreakElse: no if/else at the end
public class SelfSharedBreakElseControl {
    static void each(int[] ops, List<Object> l, List<Object> pending) {
        for (int i = 0; i < ops.length; i++) {
            switch (ops[i]) {
                case 186:
                    if (i != 186 || l.isEmpty()) {
                        Object last = l.get(i);
                        Object other = null;
                        if (i == 3 && pending != null) {
                            other = pending.get(i);
                        }

                        String s = "" + last + other;
                        l.add(s);
                    }
                    break;
                case 187:
                    l.add(ops);
            }

            if (!pending.isEmpty()) {
                for (Iterator<Object> it = pending.iterator(); it.hasNext();) {
                }
            }
        }
    }
}
