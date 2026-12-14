package repro;

// the control of LocalAnonymousSuper: a local class created both by itself and through an anonymous class, and an anonymous
// class of a local class that captures nothing
public class LocalAnonymousSuperControl {
    static int both() {
        String s0 = "hello";
        class Local {
            int i = s0.length();
        }
        return new Local().i + new Local() {}.i;
    }

    static int plain() {
        class Local {
            int i = 4;
        }
        return new Local() {}.i;
    }
}
