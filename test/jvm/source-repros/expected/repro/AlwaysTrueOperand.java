package repro;

public class AlwaysTrueOperand {
    static int pick(String s, boolean c) {
        return s.indexOf((c ? true : true) ? 97 : 97);
    }

    static int pick2(String s, int x, int y) {
        return s.indexOf((x > y | x < 0 ? true : true) ? x : x);
    }
}
