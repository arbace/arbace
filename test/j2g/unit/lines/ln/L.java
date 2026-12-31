// test/j2g/unit.ae's fixture (java-tail-1129, test-java-lines): Java lines in a class read with them (repr/java read
// --line-numbers); its forms (L.ae) put the member a() below the Java line of its throw, as ChainedExceptions' forms do;
// Q (no field) and F (an int field): the padding of a fieldless class's struct (t04816)
package ln;

public class L {
    static void a() throws X {
        try {
            b();
        } catch (Throwable e) {
            throw new X(e);
        }
    }

    static void b() { }

    public L() {
        Q q = null;
        new S(q::eq)
            .run();
    }
}
class X extends Throwable { X(Throwable t) { } }
interface P { boolean t(int s); }
class Q { boolean eq(int s) { return true; } }
class F { int n; }
class S { S(P p) { } void run() { } }
class M extends X {
    M(Throwable a) {
        super(
            a);
    }
    M() {
        this(null);
    }
    static P f() {
        P p =
            i ->
                i > 1;
        return p;
    }
}
