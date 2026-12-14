package repro;

import java.util.BitSet;
import java.util.List;

// the control of SelfElseAfterBinding: the instanceof's operand a parameter, no temp below the binding
public class SelfElseAfterBindingControl {
    static boolean pins(Object a, List<Object> l, int own) {
        int index = l.size();
        if (own >= 0 && index == 0 && a instanceof String outer && (outer.isEmpty() || outer.length() == 2) && outer.length() > own) {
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
