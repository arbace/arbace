package repro;

public class HiddenStaticField {
    static int of(HiddenStaticField.Low low) {
        return ((HiddenStaticField.Top)low).s;
    }

    static class Top {
        static int s = 33;
    }

    static class Low extends HiddenStaticField.Top {
        static int s = 43;

        int own() {
            return ((HiddenStaticField.Top)this).s;
        }
    }
}
