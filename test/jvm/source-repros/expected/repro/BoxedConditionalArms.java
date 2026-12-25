package repro;

public class BoxedConditionalArms {
    static Object chosen(boolean t, Integer i, Double d) {
        return t ? (Number)i : (Number)d;
    }

    static void passed(boolean t, Long l, Byte b) {
        System.out.println(t ? (Number)l : (Number)b);
    }
}
