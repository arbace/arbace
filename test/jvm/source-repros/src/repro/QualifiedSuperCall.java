package repro;

// the decompiler route's t06130 (patch 0035): a constructor whose superclass constructor call is qualified by a parameter,
// o.super(): printed without it, which javac refuses (no enclosing instance)
public class QualifiedSuperCall {
    static class Outer {
        class Inner {
        }
    }

    static class Plain extends Outer.Inner {
        Plain(Outer o) {
            o.super();
        }
    }

    public static void main(String[] args) {
        System.out.println(new Plain(new Outer()) != null);
    }
}
