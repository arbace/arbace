package repro;

// the control of SelfBindingInsideOr: no inner binding
public class SelfBindingInsideOrControl {
    static class E { }
    static class F extends E { E inst; E getInstance() { return inst; } }
    static class V extends E { boolean stack; boolean isStack() { return stack; } }

    static boolean dupStoreTarget(E left) {
        return left instanceof F field && (field.getInstance() == null || field.getInstance() instanceof V);
    }
}
