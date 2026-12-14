package repro;

public class EmptyDefaultSwitchControl {
    static int n;

    static void counted(EmptyDefaultSwitchControl.Kind k) {
        switch (k) {
            default:
                n++;
        }
    }

    static void after(int i) {
        switch (i) {
            default:
                n++;
        }
    }

    static void none(EmptyDefaultSwitchControl.Kind k) {
        k.ordinal();
        n++;
    }

    enum Kind {
        A,
        B;
    }
}
