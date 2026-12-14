package repro;

public class StaticNeverReturnsControl {
    static {
        if (Boolean.getBoolean("repro.fail")) {
            throw new Error();
        }
    }
}
