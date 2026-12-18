package p776;

import java.lang.reflect.Field;
import java.lang.reflect.Method;

// Deep2's and Deep3's shapes exactly, no branch added: each call records the evaluator's depth counter, the recursion ended by
// the array's bound (an ArrayIndexOutOfBoundsException at Java depth 12)
public class DeepShape {
    static Method state; static Field depth;
    static int max; static int[] ds = new int[12];
    static int depth() {
        try { return depth.getInt(state.invoke(null)); } catch (Exception e) { throw new RuntimeException(e); }
    }
    static void probe(int d) { max = d; ds[d] = depth(); probe(d + 1); }
    static int rec(int d) { max = d; ds[d] = depth(); return d < 0 ? 0 : 1 + rec(d + 1); }
    public static void main(String[] args) throws Exception {
        state = Class.forName("arbace.lang.Compiler$Evaluator").getMethod("state");
        depth = Class.forName("arbace.lang.Compiler$EvalState").getField("depth");
        try { probe(0); } catch (ArrayIndexOutOfBoundsException e) { System.out.println("Deep2's shape: " + (ds[11] - ds[10]) + " a Java call, " + ds[0] + " at the first"); }
        try { rec(0); } catch (ArrayIndexOutOfBoundsException e) { System.out.println("Deep3's shape: " + (ds[11] - ds[10]) + " a Java call, " + ds[0] + " at the first"); }
    }
}
