package repro;

import java.util.HashMap;
import java.util.Map;

// the control of SelfWrittenContinue: no local in the then
public class SelfWrittenContinueControl {
    static int[] spill(Object[] before, int s) {
        return before[s] == null ? null : new int[]{s};
    }

    static Map<Integer, int[]> ends(Object[] seq, Object[] before) {
        Map<Integer, int[]> spills = new HashMap<>();
        for (int s = 0; s < seq.length; s++) {
            if (seq[s] instanceof String spilled && before[s] != null && spilled.length() == 1) {
                spills.put(Integer.valueOf(s), spill(before, s));
                continue;
            }

            if (!(seq[s] instanceof String branch) || before[s] == null) {
                continue;
            }

            spills.put(Integer.valueOf(branch.length()), null);
        }

        return spills;
    }
}
