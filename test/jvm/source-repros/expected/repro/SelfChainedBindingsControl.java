package repro;

import java.util.List;

public class SelfChainedBindingsControl {
    static String plan(Object stat) {
        if (!(stat instanceof List<?> seq && seq.size() == 4)) {
            return null;
        } else if (!(seq.get(3) instanceof SelfChainedBindingsControl.Loop loop) || loop.type() != 1) {
            return null;
        } else {
            return new StringBuilder().append("").append(loop).append(seq).toString();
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

    static class Loop extends SelfChainedBindingsControl.Node {
        int type() {
            return 0;
        }
    }

    static class Sw extends SelfChainedBindingsControl.Node {
        Object head() {
            return null;
        }
    }
}
