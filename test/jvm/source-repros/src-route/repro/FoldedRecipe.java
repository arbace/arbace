package repro;

// the decompiler route's t05897 (patch 0028): a concatenation that is no constant expression but whose operands javac's
// Lower folded into the invokedynamic's recipe, printed "value is 9.0" + "", a constant compiled to an ldc
public class FoldedRecipe {
    static String run(int x) {
        return "value is " + (true ? 9 : 9.9 + x);
    }
}
