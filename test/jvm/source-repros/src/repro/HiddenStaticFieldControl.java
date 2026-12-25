package repro;

public class HiddenStaticFieldControl {
    static class Top {
        static int s = 33;
    }

    static class Low extends Top {
        int own() {
            return this.s;
        }
    }
}
