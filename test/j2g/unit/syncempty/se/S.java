// test/j2g/unit.ae's fixture (java-small-1128): empty synchronized methods keep their monitor (TestSynchronization, t04668)
package se;

public class S {
    public synchronized void m() { }
    public static synchronized void s() { }
    public void n() { }
}
