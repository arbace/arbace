package repro;

import java.util.List;

// check self (patch 0045): guards whose bindings javac hoisted above the condition's temps: each kept a
// guard that exits, not an else-if chain
public class SelfChainedBindings {
    static class Node { Object first() { return null; } boolean phantom() { return false; } }
    static class Loop extends Node { int type() { return 0; } }
    static class Sw extends Node { Object head() { return null; } }

    static String plan(Object stat) {
        if (!(stat instanceof List<?> seq) || seq.size() != 4) {
            return null;
        }

        if (!(seq.get(3) instanceof Loop loop) || loop.type() != 1 || !(loop.first() instanceof Sw inner) || inner.phantom()) {
            return null;
        }

        if (!(inner.head() instanceof String head) || head.isEmpty()) {
            return null;
        }

        return head + loop + inner + seq;
    }
}
