package repro;

import java.util.List;

public class SelfChainedBindings {
    static String plan(Object stat) {
        if (!(stat instanceof List<?> seq && seq.size() == 4)) {
            return null;
        } else {
            if (!(seq.get(3) instanceof SelfChainedBindings.Loop loop && loop.type() == 1 && loop.first() instanceof SelfChainedBindings.Sw inner && !inner.phantom())) {
                return null;
            }

            if (!(inner.head() instanceof String head) || head.isEmpty()) {
                return null;
            } else {
                return new StringBuilder().append(head).append(loop).append(inner).append(seq).toString();
            }
        }
    }

    static class Node {
        Object first() {
            return null;
        }

        boolean phantom() {
            return false;
        }
    }

    static class Loop extends SelfChainedBindings.Node {
        int type() {
            return 0;
        }
    }

    static class Sw extends SelfChainedBindings.Node {
        Object head() {
            return null;
        }
    }
}
