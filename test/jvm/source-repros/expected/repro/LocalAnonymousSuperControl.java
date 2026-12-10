package repro;

public class LocalAnonymousSuperControl {
    static int both() {
        String s0 = "hello";

        class Local {
            int i = s0.length();
        }

        return (new Local()).i + (new Local() {}).i;
    }

    static int plain() {
        class Local {
            int i = 4;
        }

        return (new Local() {}).i;
    }
}
