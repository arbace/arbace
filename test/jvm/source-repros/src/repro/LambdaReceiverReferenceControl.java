package repro;

import java.util.function.Supplier;

// the control of LambdaReceiverReference: a method reference whose receiver is a local holding a lambda
public class LambdaReceiverReferenceControl {
    public static void main(String[] args) {
        Supplier<String> s = () -> "a";
        Supplier<String> a = s::get;
        System.out.println(a.get());
    }
}
