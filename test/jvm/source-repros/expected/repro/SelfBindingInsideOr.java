package repro;

public class SelfBindingInsideOr {
    static boolean dupStoreTarget(SelfBindingInsideOr.E left) {
        return left instanceof SelfBindingInsideOr.F field && (field.getInstance() == null || field.getInstance() instanceof SelfBindingInsideOr.V owner && !owner.isStack());
    }

    static class E {
    }

    static class F extends SelfBindingInsideOr.E {
        SelfBindingInsideOr.E inst;

        SelfBindingInsideOr.E getInstance() {
            return this.inst;
        }
    }

    static class V extends SelfBindingInsideOr.E {
        boolean stack;

        boolean isStack() {
            return this.stack;
        }
    }
}
