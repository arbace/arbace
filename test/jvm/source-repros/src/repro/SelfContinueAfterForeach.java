package repro;

import java.util.List;

// check self (patch 0045): a then whose loop ends in a written continue past the else-if chain of
// its pattern: the continue kept, the chain not reordered, the binding below the outer one pinning the chain
public class SelfContinueAfterForeach {
    static boolean scan(List<Object> items, List<String> out) {
        for (int x = 0; x < items.size(); x++) {
            Object item = items.get(x);
            if (item instanceof List<?> list) {
                int k = 0;
                while (k < list.size() && list.get(k) == null) {
                    k++;
                }

                if (k == list.size()) {
                    for (Object o : list) {
                        out.add(String.valueOf(o));
                    }

                    continue;
                }

                out.add("rest");
            } else if (item instanceof String s) {
                out.add(s);
            } else {
                return false;
            }
        }

        return true;
    }
}
