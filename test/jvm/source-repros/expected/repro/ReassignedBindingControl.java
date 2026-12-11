package repro;

public class ReassignedBindingControl {
    static void read(Object o) {
        if (o instanceof String s) {
            String t = new StringBuilder().append(s).append("!").toString();
            System.out.println(t);
        }
    }

    static void elseBranch(Object o) {
        if (o instanceof String s) {
            System.out.println(s);
        } else {
            String u = "none";
            System.out.println(u);
        }
    }
}
