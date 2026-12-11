package repro;

public class EmptySwitchSelectorControl {
    static int n;

    static int value(int[] arr) {
        return arr[0];
    }

    static void stored(int[] arr) {
        int unused = arr[1];
        n++;
    }

    static void dropped(int[] arr) {
        value(arr);
        n++;
    }

    static void enums(EmptySwitchSelectorControl.Kind k) {
        k.ordinal();
        n++;
    }

    enum Kind {
        A,
        B;
    }
}
