package repro;

public class HiddenField {
    static String of(HiddenField.Low low) {
        return new StringBuilder().append(((HiddenField.Top)low).n).append(low.n).toString();
    }

    static class Top {
        String n = "top";
    }

    static class Middle extends HiddenField.Top {
        String n = "middle";
    }

    static class Low extends HiddenField.Middle {
        String own() {
            return new StringBuilder().append(((HiddenField.Top)this).n).append(super.n).toString();
        }
    }
}
