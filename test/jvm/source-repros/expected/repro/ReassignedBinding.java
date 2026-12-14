package repro;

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
