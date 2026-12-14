package repro;

// the decompiler route's t03283 (patch 0023): an argument whose conditional's condition is always true, (c ? true : true),
// evaluated after the receiver is on the stack: javac leaves an empty jump onto the next instruction, which the decompiler
// printed as an empty if before the call, the receiver moved after the condition
public class AlwaysTrueOperand {
    static int pick(String s, boolean c) {
        return s.indexOf((c ? true : true) ? 'a' : 'b');
    }

    static int pick2(String s, int x, int y) {
        return s.indexOf((x > y | x < 0 ? true : true) ? x : y);
    }
}
