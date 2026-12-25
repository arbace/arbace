package repro;

// the control of RecipeDeclaredType: operands whose own type is the recipe's
public class RecipeDeclaredTypeControl {
    static String plain(int n, double d, char c, boolean b) {
        return "p" + n + d + c + b;
    }

    static String arms(boolean t, char c, int n) {
        return "a" + (t ? c : 'z') + (t ? n : 1);
    }
}
