package repro;

import java.util.Properties;
import java.util.concurrent.CompletableFuture;

public class ConcatObjectOperand {
    static String withDefault(Properties p) {
        return "v: " + CompletableFuture.supplyAsync(() -> p.getOrDefault("a", "b")).join();
    }

    static String plain(Properties p) {
        return "v: " + CompletableFuture.supplyAsync(() -> p.get("a")).join();
    }
}
