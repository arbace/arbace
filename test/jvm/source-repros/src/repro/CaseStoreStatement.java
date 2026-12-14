package repro;

// the decompiler route's t06396 (patch 0026): a switch statement whose one value case stores a local and whose default
// throws, printed as a switch expression assigned to the local (String b = switch (x) { ... }), its store moved after the
// switch
public class CaseStoreStatement {
    static void run(int x) throws Exception {
        switch (x) {
        case 0:
            String a = "";
            break;
        default:
            throw new Exception("Unknown ");
        }

        switch (x) {
        case 0:
            String b = "";
            break;
        default:
            throw new Exception("Unknown ");
        }
    }
}
