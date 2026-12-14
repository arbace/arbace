package repro;

// the control of EmptyDefaultSwitch: a default arm with a statement, an empty default followed by code, and an enum switch
// with no arm at all (javac's pop of the ordinal)
public class EmptyDefaultSwitchControl {
    enum Kind { A, B }

    static int n;

    static void counted(Kind k) {
        switch (k) {
        default:
            n++;
        }
    }

    static void after(int i) {
        switch (i) {
        default:
        }
        n++;
    }

    static void none(Kind k) {
        switch (k) {}
        n++;
    }
}
