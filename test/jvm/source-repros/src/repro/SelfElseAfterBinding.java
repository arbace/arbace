package repro;

import java.util.BitSet;
import java.util.List;

// check self (patch 0045): an else after a then-only binding whose slot stays reserved through the else: the
// else kept, not flattened after the exiting then
public class SelfElseAfterBinding {
    static boolean pins(Object a, List<Object> l, int own) {
        int index = l.size();
        if (own >= 0 && index == 0 && l.get(0) instanceof String outer && (outer.isEmpty() || outer.length() == 2) && outer.length() > own) {
            return true;
        } else if (own >= 0) {
            BitSet range = new BitSet();

            for (Object o : l) {
                if (o == null) {
                    return false;
                }

                range.set(o.hashCode());
            }

            return range.isEmpty();
        } else {
            return l.isEmpty();
        }
    }
}
