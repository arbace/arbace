package repro;

// the decompiler route's t06367 (patch 0021): a pattern binding assigned again in its if's then branch, once the binding's only
// value is the assignment's (the binding left unread: printed o instanceof s, javac refuses it) and once after another binding
// of the same name and slot
public class ReassignedBinding {
    static void only(Object o) {
        if (o instanceof String s) {
            s = "hello again";
            System.out.println(s);
        }
    }

    static void again(Object o) {
        if (o instanceof String s) {
            System.out.println(s);
        }
        if (o instanceof String s) {
            s = "hello again";
            System.out.println(s);
        }
    }
}
