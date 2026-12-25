package repro;

public class ElementStepTypeControl {
    static String stepped(char[] c, int[] n) {
        return "s" + c[0]++ + n[0]++;
    }
}
