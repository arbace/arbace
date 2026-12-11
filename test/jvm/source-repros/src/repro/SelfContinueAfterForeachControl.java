package repro;

import java.util.List;

// the control of SelfContinueAfterForeach: no continue after the loop, no binding in the else-if
public class SelfContinueAfterForeachControl {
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
                }

                out.add("rest");
            } else if (item instanceof String) {
                out.add((String)item);
            } else {
                return false;
            }
        }

        return true;
    }
}
