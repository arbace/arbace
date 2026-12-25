package repro;

public class LambdaAssertControl {
    static Runnable print(int n) {
        return () -> System.out.println(n);
    }

    public static void main(String[] args) {
        print(1).run();
    }
}
