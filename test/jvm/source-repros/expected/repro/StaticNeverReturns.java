package repro;

public class StaticNeverReturns {
    static {
        if (true) {
            throw new Error();
        }
    }
}
