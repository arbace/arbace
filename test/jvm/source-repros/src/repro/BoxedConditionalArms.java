package repro;

// patch 0050: a conditional whose arms are boxes of two types and no number: without the casts of its arms both are unboxed, and
// the Integer is printed as a Double
public class BoxedConditionalArms {
    static Object chosen(boolean t, Integer i, Double d) {
        return t ? (Number)i : (Number)d;
    }

    static void passed(boolean t, Long l, Byte b) {
        System.out.println(t ? (Number)l : (Number)b);
    }
}
