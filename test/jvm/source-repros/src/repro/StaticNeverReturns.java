package repro;

// the decompiler route's t05876 (patch 0030): a static initializer that cannot complete normally, if (true) throw ..., which
// javac folds: printed static { throw new Error(); }, which javac refuses
public class StaticNeverReturns {
    static {
        if (true) throw new Error();
    }
}
