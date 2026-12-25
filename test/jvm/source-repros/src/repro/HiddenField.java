package repro;

// patch 0052: a field of a superclass's superclass, hidden by the class between: super.n and c.n read the other field
public class HiddenField {
    static class Top {
        String n = "top";
    }

    static class Middle extends Top {
        String n = "middle";
    }

    static class Low extends Middle {
        String own() {
            return ((HiddenField.Top)this).n + super.n;
        }
    }

    static String of(HiddenField.Low low) {
        return ((HiddenField.Top)low).n + low.n;
    }
}
