package repro;

// patch 0054: a static field reached through an instance whose class declares its own of that name
public class HiddenStaticField {
    static class Top {
        static int s = 33;
    }

    static class Low extends Top {
        static int s = 43;

        int own() {
            return ((HiddenStaticField.Top)this).s;
        }
    }

    static int of(HiddenStaticField.Low low) {
        return ((HiddenStaticField.Top)low).s;
    }
}
