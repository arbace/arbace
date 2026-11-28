// test/j2g/unit.ae's fixture (java-small-1128): an abstract inner member class's constructor, its outer instance first in
// reflection's descriptor (TypeAnnotationReflection's Outer2.TestClassException2, t04723), and a static one's control
package ai;

public class Outer2 {
    public abstract class Abs {
        public Abs() { }
    }

    public static abstract class SAbs {
        public SAbs(int s) { }
    }
}
