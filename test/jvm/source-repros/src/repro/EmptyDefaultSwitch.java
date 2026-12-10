package repro;

// the decompiler route's t06065 (patch 0004): a switch whose only arm is an empty default compiles to a lookupswitch with no
// case; printed as switch (x) { } it compiles to the selector's pop
public class EmptyDefaultSwitch {
    enum Kind { A, B }

    EmptyDefaultSwitch(Kind k) {
        switch (k) {
        default:
            break;
        }
    }

    static void ints(int i) {
        switch (i) {
        default:
            break;
        }
    }

    static void loop(Kind k) {
        for (int j = 0; j < 2; j++) {
            switch (k) {
            default:
            }
        }
    }
}
