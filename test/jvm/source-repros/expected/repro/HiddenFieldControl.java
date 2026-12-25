package repro;

public class HiddenFieldControl {
    static class Top {
        String n = "top";
    }

    static class Middle extends HiddenFieldControl.Top {
        String m = "middle";
    }

    static class Low extends HiddenFieldControl.Middle {
        String own() {
            return new StringBuilder().append(this.n).append(this.m).toString();
        }
    }
}
