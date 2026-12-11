package repro;

import java.util.List;

// the control of SelfContinueAfterForeachControl (patch 0046): an else in place of the continue, kept
public class SelfContinueAfterForeachElse {
    static boolean scan(List<Object> items, List<String> out) {
        for (int x = 0; x < items.size(); x++) {
            Object item = items.get(x);
            if (item instanceof List<?> list) {
                int k = 0;
                while (k < list.size() && list.get(k) == null) {
                    k++;
                }

                if (k == list.size()) {
                    out.add("all");
                } else {
                    out.add("rest");
                }
            } else if (item instanceof String s) {
                out.add(s);
            } else {
                return false;
            }
        }

        return true;
    }
}
