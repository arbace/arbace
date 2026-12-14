package repro;

import java.util.List;
import java.util.concurrent.CompletableFuture;

public class ConcatObjectOperandControl {
    static String supplied() {
        return "v: " + CompletableFuture.<String>supplyAsync(() -> "s").join();
    }

    static String first(List<String> list) {
        return "v: " + list.get(0);
    }
}
