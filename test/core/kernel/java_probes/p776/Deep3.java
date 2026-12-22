package p776;

public class Deep3 {
    static int max = 0;
    static int rec(int d) { max = d; return d < 0 ? 0 : 1 + rec(d + 1); }
    static int rec3(int d) { max = d; int a = d * 2; int b = a + 1; return b > 0 ? (1 + rec3(d + 1)) * 1 : 0; }
    public static void main(String[] args) {
        try { rec(0); } catch (StackOverflowError e) { System.out.println("expr max " + max); }
        try { rec3(0); } catch (StackOverflowError e) { System.out.println("locals max " + max); }
    }
}
