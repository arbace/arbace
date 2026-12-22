package p776;

public class Deep2 {
    static int rec(int n) { return n == 0 ? 0 : 1 + rec(n - 1); }
    static int max = 0;
    static void probe(int d) { max = d; probe(d + 1); }
    public static void main(String[] args) throws Exception {
        try { probe(0); } catch (StackOverflowError e) { System.out.println("main max " + max + " " + e.getMessage()); }
        Thread t = new Thread(() -> { try { probe(0); } catch (StackOverflowError e) { System.out.println("thread max " + max); } });
        t.start(); t.join();
    }
}
