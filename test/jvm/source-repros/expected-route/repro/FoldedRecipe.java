package repro;

public class FoldedRecipe {
    static String run(int x) {
        return "value is 9.0" + (true ? "" : null);
    }
}
