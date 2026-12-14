package repro;

// the control of AnonymousInPrologueLambda: the anonymous class created in a lambda after the constructor's prologue
public class AnonymousInPrologueLambdaControl {
    class Inner {
        Inner() {
            Runnable r = () -> new Object() {
                {
                    AnonymousInPrologueLambdaControl.this.hashCode();
                }
            };
            r.run();
        }
    }

    public static void main(String[] args) {
        new AnonymousInPrologueLambdaControl().new Inner();
    }
}
