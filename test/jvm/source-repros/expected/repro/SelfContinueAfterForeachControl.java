package repro;

import java.util.List;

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
            } else {
                if (item instanceof String) {
                    out.add((String)item);
                    continue;
                }

                return false;
            }
        }

        return true;
    }
}
