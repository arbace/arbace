package repro;

import java.util.Properties;
import java.util.concurrent.CompletableFuture;

// the decompiler route's t05585 (patch 0024): a generic call concatenated whose type argument is Object, which javac passes
// through String.valueOf(Object): its type argument was inferred from the concatenation's String
// (CompletableFuture.<String>supplyAsync(() -> (String)p.getOrDefault("a", "b")))
public class ConcatObjectOperand {
    static String withDefault(Properties p) {
        return "v: " + CompletableFuture.supplyAsync(() -> p.getOrDefault("a", "b")).join();
    }

    static String plain(Properties p) {
        return "v: " + CompletableFuture.supplyAsync(() -> p.get("a")).join();
    }
}
