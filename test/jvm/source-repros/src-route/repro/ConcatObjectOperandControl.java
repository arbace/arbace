package repro;

import java.util.List;
import java.util.concurrent.CompletableFuture;

// the control of ConcatObjectOperand: generic calls concatenated whose type argument is String (no String.valueOf)
public class ConcatObjectOperandControl {
    static String supplied() {
        return "v: " + CompletableFuture.supplyAsync(() -> "s").join();
    }

    static String first(List<String> list) {
        return "v: " + list.get(0);
    }
}
