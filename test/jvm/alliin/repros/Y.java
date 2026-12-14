import java.util.ArrayDeque;
public class Y {
    sealed interface D permits A, B {}
    record A(int x) implements D {}
    record B(int y) implements D {}
    static boolean closed;
    static void g(Object o) {}
    static void loop(ArrayDeque<D> q) {
        try {
            while (!q.isEmpty()) {
                D d = q.poll();
                try {
                    if (closed) return;
                    switch (d) {
                        case A(var x) -> g(x);
                        case B(var y) -> g(y);
                    }
                } catch (Throwable t) { g(t); }
            }
        } catch (Throwable t) { g(t); }
    }
}
