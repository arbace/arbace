package lay;

import java.util.List;

/** A case's guard that tests by a pattern and goes on: its variable is in scope in the guard's rest and in the case's body. */
public class Guard {
    static String second(Object o) {
        return switch (o) { case List<?> l when l.size() > 1 && l.get(1) instanceof Integer i && i > 2 -> "l" + i; default -> "?"; };
    }

    static String first(Object o) {
        return switch (o) { case Object[] a when a.length > 0 && a[0] instanceof String s -> "s" + s; default -> "?"; };
    }
}
