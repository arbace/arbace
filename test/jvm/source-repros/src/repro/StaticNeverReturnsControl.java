package repro;

// the control of StaticNeverReturns: a static initializer that throws on a condition
public class StaticNeverReturnsControl {
    static {
        if (Boolean.getBoolean("repro.fail")) {
            throw new Error();
        }
    }
}
