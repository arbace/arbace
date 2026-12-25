package repro;

public class HiddenFieldControl {
    static class Top {
        String n = "top";
    }

    static class Middle extends Top {
        String m = "middle";
    }

    static class Low extends Middle {
        String own() {
            return this.n + this.m;
        }
    }
}
