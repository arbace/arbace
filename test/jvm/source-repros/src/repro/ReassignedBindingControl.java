package repro;

// the control of ReassignedBinding: a binding read and not assigned with a local of its own in the then branch, and a local
// of the else branch in the binding's slot
public class ReassignedBindingControl {
    static void read(Object o) {
        if (o instanceof String s) {
            String t = s + "!";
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
