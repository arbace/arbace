package repro;

// the decompiler route's t05937 (patch 0036): an anonymous class created in a lambda in a this(...) call reads the outer
// instance, AnonymousInPrologueLambda.this: printed this$0.hashCode(), which javac refuses
public class AnonymousInPrologueLambda {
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

    public static void main(String[] args) {
        new AnonymousInPrologueLambda().new Inner();
    }
}
