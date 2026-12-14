package repro;

import java.util.function.Supplier;

public class LambdaReceiverReferenceControl {
    public static void main(String[] args) {
        Supplier<String> s = () -> "a";
        Supplier<String> a = s::get;
        System.out.println(a.get());
    }
}
