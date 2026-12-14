package repro;

public class AnonymousInPrologueLambda {
    public static void main(String[] args) {
        new AnonymousInPrologueLambda().new Inner();
    }

    class Inner {
        Inner() {
            this(() -> new Object() {
                {
                    AnonymousInPrologueLambda.this.hashCode();
                }
            });
        }

        Inner(Runnable r) {
            r.run();
        }
    }
}
