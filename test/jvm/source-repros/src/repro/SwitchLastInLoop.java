package repro;

// the decompiler route's t03755, t06063 (patch 0018): a switch last in a loop's body, its last case falling out of it to the
// loop's update, and a switch whose break leads to an exit written after it inside the loop, its cases continuing the loop
public class SwitchLastInLoop {
    static long count;

    static void lastCase(int a, int b) {
        for (int i = 0; 2 > i; i++) {
            switch ((a >>> 1) % 1 + 66) {
                case 66:
                    count -= b;
                    break;
            }
        }
    }

    static void exitAfter(int[] xs) {
        for (int i = 0; i < 3; i++) {
            switch (xs[i]) {
                case 0:
                    if (i == 0) continue;
                    break;
                case 1:
                    if (i == 1) continue;
                    break;
                default:
                    break;
            }
            throw new Error();
        }
    }
}
