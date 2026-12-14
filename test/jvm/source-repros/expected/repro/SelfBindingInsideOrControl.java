package repro;

public class SelfBindingInsideOrControl {
    static boolean dupStoreTarget(SelfBindingInsideOrControl.E left) {
        return left instanceof SelfBindingInsideOrControl.F field && (field.getInstance() == null || field.getInstance() instanceof SelfBindingInsideOrControl.V);
    }

    static class E {
    }

    static class F extends SelfBindingInsideOrControl.E {
        SelfBindingInsideOrControl.E inst;

        SelfBindingInsideOrControl.E getInstance() {
            return this.inst;
        }
    }

    static class V extends SelfBindingInsideOrControl.E {
        boolean stack;

        boolean isStack() {
            return this.stack;
        }
    }
}
