package repro;

// the control of CharLoopUpdate: the same loops over an int, whose update is one exprent's
public class CharLoopUpdateControl {
    int length;
    String[] items;

    int index(String uri, String name) {
        int len = length;
        if (uri != null) {
            for (int idx = 0; idx < len; idx++) {
                if (items[idx << 1].equals(uri) && items[(idx << 1) + 1].equals(name)) {
                    return idx;
                }
            }
        } else {
            for (int idx = 0; idx < len; idx++) {
                if (items[(idx << 1) + 1].equals(name)) {
                    return idx;
                }
            }
        }
        return -1;
    }

    public static void main(String[] args) {
        CharLoopUpdateControl c = new CharLoopUpdateControl();
        c.items = new String[]{"u", "a", "v", "b"};
        c.length = 2;
        System.out.println(c.index("v", "b") + " " + c.index(null, "a"));
    }
}
