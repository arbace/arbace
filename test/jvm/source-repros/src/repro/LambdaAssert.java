package repro;

// patch 0049: a lambda whose only statement is an assert, which is no expression: its braces were left out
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
