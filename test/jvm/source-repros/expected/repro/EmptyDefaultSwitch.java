package repro;

public class EmptyDefaultSwitch {
    EmptyDefaultSwitch(EmptyDefaultSwitch.Kind k) {
        switch (k) {
            default:
        }
    }

    static void ints(int i) {
        switch (i) {
            default:
        }
    }

    static void loop(EmptyDefaultSwitch.Kind k) {
        for (int j = 0; j < 2; j++) {
            switch (k) {
                default:
            }
        }
    }

    enum Kind {
        A,
        B;
    }
}
