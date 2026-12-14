package repro;

public class AnonymousInPrologueLambdaControl {
    public static void main(String[] args) {
        new AnonymousInPrologueLambdaControl().new Inner();
    }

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
}
