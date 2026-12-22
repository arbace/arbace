package p738;

import java.io.*;
import java.util.function.*;

// Serializable lambdas and method references written and read back: their captured values (a local, the receiver, a
// bound method reference's receiver) travel in the SerializedLambda, and the copy read back runs as the original.
public class Serial implements Serializable {
    int base = 40;

    interface SFn extends Function<Integer, Integer>, Serializable {}
    interface SSup extends Supplier<String>, Serializable {}

    SFn adder(int k) { return x -> x + k + base; }

    @SuppressWarnings("unchecked")
    static <T> T roundTrip(T o) throws Exception {
        ByteArrayOutputStream b = new ByteArrayOutputStream();
        try (ObjectOutputStream out = new ObjectOutputStream(b)) { out.writeObject(o); }
        try (ObjectInputStream in = new ObjectInputStream(new ByteArrayInputStream(b.toByteArray()))) {
            return (T) in.readObject();
        }
    }

    public static void main(String[] args) throws Exception {
        String who = "lambda";
        SSup s = () -> "hello " + who;
        SFn f = new Serial().adder(2);
        SSup r = "bound"::toUpperCase;
        Runnable q = (Runnable & Serializable) () -> System.out.println("intersection runs");
        System.out.println(s.get() + " " + f.apply(1) + " " + r.get());
        SSup s2 = roundTrip(s);
        SFn f2 = roundTrip(f);
        SSup r2 = roundTrip(r);
        Runnable q2 = roundTrip(q);
        System.out.println(s2.get() + " " + f2.apply(1) + " " + r2.get() + " " + (s2 != s));
        q2.run();
    }
}
