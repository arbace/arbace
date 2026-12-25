package repro;

public class LambdaAssert {
    static Runnable check(int n) {
        return () -> {
            assert n > 0 : "n";
        };
    }

    public static void main(String[] args) {
        check(1).run();
    }
}
