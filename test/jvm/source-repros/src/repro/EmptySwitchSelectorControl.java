package repro;

// the control of EmptySwitchSelector: an int value stored into a local never read, an invocation's value dropped, a long
// array's element read for its exception, and an empty switch on an enum (the ordinal's pop)
public class EmptySwitchSelectorControl {
    enum Kind { A, B }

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

    static void enums(Kind k) {
        switch (k) {}
        n++;
    }
}
