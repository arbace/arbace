package repro;

import java.util.function.Supplier;

// the decompiler route's t06233 (patch 0031): a method reference whose receiver is a lambda or a method reference, cast to
// its interface: printed () -> ...::get, which javac refuses (a lambda without a target type)
public class LambdaReceiverReference {
    static String m() {
        return "m";
    }

    public static void main(String[] args) {
        Supplier<String> a = ((Supplier<String>)() -> "a")::get;
        Supplier<String> b = ((Supplier<String>)LambdaReceiverReference::m)::get;
        System.out.println(a.get() + b.get());
    }
}
