package p776;

// CR9b-44 (b), doc/core/SPEC.md §24.20: a Java call's depth given back on every exit, a throw's included. The recursion ends
// in a StackOverflowError three times on one thread, each caught one call below main: the same depth each time when every
// call that threw gave its depth back. max is reset before each probe, so a call that throws before probe's first frame
// (the depth not given back) prints -1, not the depth the last probe left.
public class DeepAgain {
    static int max = 0;
    static void probe(int d) { max = d; probe(d + 1); }
    static int depthOf() { max = -1; try { probe(0); } catch (StackOverflowError e) { return max; } return -1; }
    public static void main(String[] args) {
        int a = depthOf(); int b = depthOf(); int c = depthOf();
        System.out.println("first " + a + " second " + b + " third " + c);
    }
}
