package p802;

import java.util.List;
import java.util.stream.Collectors;

// Queue 802: the frames a Java program sees at core and at interp: a Throwable's trace, StackWalker's frames (with their
// classes) and the caller class, from a three-deep chain of calls with a lambda and a constructor.
public class Frames {
    int x;
    Frames() {
        x = 1;
        trace("ctor");
    }
    static void trace(String what) {
        StackTraceElement[] es = new Throwable().getStackTrace();
        System.out.println(what + " trace " + es.length);
        for (StackTraceElement e : es) System.out.println("  " + e);
        List<String> ws = StackWalker.getInstance(StackWalker.Option.RETAIN_CLASS_REFERENCE).walk(s -> s.map(f ->
            f.getDeclaringClass().getName() + " " + f.getMethodName() + " " + f.getLineNumber()).collect(Collectors.toList()));
        System.out.println(what + " walk " + ws.size());
        for (String w : ws) System.out.println("  " + w);
        System.out.println(what + " caller " + StackWalker.getInstance(StackWalker.Option.RETAIN_CLASS_REFERENCE).getCallerClass().getName());
    }
    static int b(int n) {
        trace("b");
        return n + 1;
    }
    static int a(int n) {
        Runnable r = () -> trace("lambda");
        r.run();
        return b(n) * 2;
    }
    public static void main(String[] args) {
        System.out.println(a(3));
        new Frames();
    }
}
