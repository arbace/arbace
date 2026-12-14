package repro;

// patch 0044 (java.base's jdk.internal.util.xml.impl.Attrs.getIndexNullNS): a for loop over a char in an else arm; its update's
// i2c and store are in no exprent's range, so its code seemed to end before its back edge, its exit to land elsewhere than its
// end, and its local was declared out of the if, a slot up
public class CharLoopUpdate {
    char length;
    String[] items;

    int index(String uri, String name) {
        char len = length;
        if (uri != null) {
            for (char idx = 0; idx < len; idx++) {
                if (items[idx << 1].equals(uri) && items[(idx << 1) + 1].equals(name)) {
                    return idx;
                }
            }
        } else {
            for (char idx = 0; idx < len; idx++) {
                if (items[(idx << 1) + 1].equals(name)) {
                    return idx;
                }
            }
        }
        return -1;
    }

    public static void main(String[] args) {
        CharLoopUpdate c = new CharLoopUpdate();
        c.items = new String[]{"u", "a", "v", "b"};
        c.length = 2;
        System.out.println(c.index("v", "b") + " " + c.index(null, "a"));
    }
}
