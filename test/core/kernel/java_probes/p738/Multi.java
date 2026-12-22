package p738;

// Two enclosing instances captured by a class made in a constructor's prologue (JEP 482): an anonymous class in
// Inner's this(...) call (Inner a member of an anonymous class in Mid's this(...) call) reads both the outer Job's and Multi's instance, each a capture javac names val$this$0, two fields
// of one name that only their indices tell apart.
public class Multi {
    interface Job { void run(); }

    String name = "outer";

    class Mid {
        Mid() {
            this(new Job() {
                class Inner {
                    Inner() {
                        this(new Job() {
                            public void run() { System.out.println(tag() + " " + name); }
                        });
                    }
                    Inner(Job j) { j.run(); }
                }
                public void run() { new Inner(); }
                String tag() { return "anon"; }
            });
        }

        Mid(Job j) { j.run(); }
    }

    public static void main(String[] args) {
        new Multi().new Mid();
    }
}
