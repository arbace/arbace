package repro;

import java.util.List;

// the control of SelfChainedBindings: one binding a guard
public class SelfChainedBindingsControl {
    static class Node { Object first() { return null; } boolean phantom() { return false; } }
    static class Loop extends Node { int type() { return 0; } }
    static class Sw extends Node { Object head() { return null; } }

    static String plan(Object stat) {
        if (!(stat instanceof List<?> seq) || seq.size() != 4) {
            return null;
        }

        if (!(seq.get(3) instanceof Loop loop) || loop.type() != 1) {
            return null;
        }

        return "" + loop + seq;
    }
}
