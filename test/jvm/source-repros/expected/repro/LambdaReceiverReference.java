package repro;

import java.util.function.Supplier;

public class LambdaReceiverReference {
    static String m() {
        return "m";
    }

    public static void main(String[] args) {
        Supplier<String> a = ((Supplier<String>)() -> "a")::get;
        Supplier<String> b = ((Supplier<String>)LambdaReceiverReference::m)::get;
        System.out.println(new StringBuilder().append(a.get()).append(b.get()).toString());
    }
}
