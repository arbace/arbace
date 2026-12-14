package repro;

public class QualifiedSuperCall {
    public static void main(String[] args) {
        System.out.println(new QualifiedSuperCall.Plain(new QualifiedSuperCall.Outer()) != null);
    }

    static class Outer {
        class Inner {
        }
    }

    static class Plain extends QualifiedSuperCall.Outer.Inner {
        Plain(QualifiedSuperCall.Outer o) {
            o.super();
        }
    }
}
