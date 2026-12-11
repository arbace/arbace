package repro;

// check self (patch 0045): a pattern binding inside an or, under an enclosing binding of a higher slot: the enclosing
// binding is no slot held above it, so the inner binding stays a pattern
public class SelfBindingInsideOr {
    static class E { }
    static class F extends E { E inst; E getInstance() { return inst; } }
    static class V extends E { boolean stack; boolean isStack() { return stack; } }

    static boolean dupStoreTarget(E left) {
        return left instanceof F field && (field.getInstance() == null || field.getInstance() instanceof V owner && !owner.isStack());
    }
}
