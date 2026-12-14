package repro;

// the control of FoldedRecipe: a constant concatenation (an ldc) and one with an operand left to the call
public class FoldedRecipeControl {
    static String constant() {
        return "value is " + 9.0;
    }

    static String operand(int x) {
        return "value is " + x;
    }
}
