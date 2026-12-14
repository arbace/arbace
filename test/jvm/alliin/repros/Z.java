import java.util.ArrayDeque;
public class Z {
    sealed interface D permits A, B {}
    record A(int x) implements D {}
    record B(int y) implements D {}
    static boolean closed;
    static void g(Object o) {}
    static void noReturn(ArrayDeque<D> q) {
        try {
            while (!q.isEmpty()) {
                D d = q.poll();
                try {
                    switch (d) {
                        case A(var x) -> g(x);
                        case B(var y) -> g(y);
                    }
                } catch (Throwable t) { g(t); }
            }
        } catch (Throwable t) { g(t); }
    }
    static void intSwitch(ArrayDeque<Integer> q) {
        try {
            while (!q.isEmpty()) {
                int d = q.poll();
                try {
                    if (closed) return;
                    switch (d) {
                        case 0 -> g(1);
                        case 1 -> g(2);
                        default -> g(3);
                    }
                } catch (Throwable t) { g(t); }
            }
        } catch (Throwable t) { g(t); }
    }
}
