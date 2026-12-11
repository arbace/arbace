package repro;

import java.util.Iterator;
import java.util.List;

// check self (patch 0045): SelfSharedBreak's shape whose last statement is an if/else, the then's goto and the
// call's pop before the written break
public class SelfSharedBreakElse {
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
                        if (s.isEmpty()) {
                            l.add(s);
                        } else {
                            pending.add(s);
                        }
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
