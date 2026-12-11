package repro;

public class CaseStoreStatement {
    static void run(int x) throws Exception {
        switch (x) {
            case 0:
                final String a = "";
                break;
            default:
                throw new Exception("Unknown ");
        }

        switch (x) {
            case 0:
                final String b = "";
                break;
            default:
                throw new Exception("Unknown ");
        }
    }
}
