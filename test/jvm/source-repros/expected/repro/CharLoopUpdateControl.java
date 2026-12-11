package repro;

public class CharLoopUpdateControl {
    int length;
    String[] items;

    int index(String uri, String name) {
        int len = this.length;
        if (uri != null) {
            for (int idx = 0; idx < len; idx++) {
                if (this.items[idx << 1].equals(uri) && this.items[(idx << 1) + 1].equals(name)) {
                    return idx;
                }
            }
        } else {
            for (int idx = 0; idx < len; idx++) {
                if (this.items[(idx << 1) + 1].equals(name)) {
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
        System.out.println(new StringBuilder().append(c.index("v", "b")).append(" ").append(c.index(null, "a")).toString());
    }
}
