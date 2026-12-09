/*
 * Arbace (overlay/jdk, J2G-SPEC section 8.5, "As built: JB4"): jrt's java.lang.invoke.SwitchPoint. jdk26u's
 * (https://github.com/openjdk/jdk26u at baf63fb, src/java.base/share/classes/java/lang/invoke/SwitchPoint.java) is a
 * MutableCallSite whose target is a constant true until invalidated (then false), its guards guardWithTest's over the
 * site's dynamic invoker: the same here, over jrt's MutableCallSite and combinators (the members are jdk26u's text:
 * LICENSE.md). Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.invoke;

/** A SwitchPoint is an object which can publish state transitions to other threads. */
public class SwitchPoint {
    private static final MethodHandle K_true = MethodHandles.constant(boolean.class, true);
    private static final MethodHandle K_false = MethodHandles.constant(boolean.class, false);

    private final MutableCallSite mcs;
    private final MethodHandle mcsInvoker;

    /** Creates a new switch point. */
    public SwitchPoint() {
        this.mcs = new MutableCallSite(K_true);
        this.mcsInvoker = mcs.dynamicInvoker();
    }

    /** Determines if this switch point has been invalidated yet. */
    public boolean hasBeenInvalidated() {
        return (mcs.getTarget() != K_true);
    }

    /** Returns a method handle which always delegates either to the target or the fallback. */
    public MethodHandle guardWithTest(MethodHandle target, MethodHandle fallback) {
        if (mcs.getTarget() == K_false) {
            return fallback;  // already invalid
        }
        return MethodHandles.guardWithTest(mcsInvoker, target, fallback);
    }

    /** Sets all of the given switch points into the invalid state. */
    public static void invalidateAll(SwitchPoint[] switchPoints) {
        if (switchPoints.length == 0) {
            return;
        }
        MutableCallSite[] sites = new MutableCallSite[switchPoints.length];
        for (int i = 0; i < switchPoints.length; i++) {
            SwitchPoint spt = switchPoints[i];
            if (spt == null) {
                break;  // MutableCallSite.syncAll will trigger a NullPointerException
            }
            sites[i] = spt.mcs;
            spt.mcs.setTarget(K_false);
        }
        MutableCallSite.syncAll(sites);
    }
}
