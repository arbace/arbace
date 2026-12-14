package repro;

public class EmptyCaseBreaks {
    static int inLoop(int n) {
        int r = 0;

        for (int i = 0; i < n; i++) {
            switch (i % 4 * 5 + 91) {
                case 98:
                    break;
                case 110:
                    break;
                case 105:
                    break;
                case 103:
                    break;
                default:
            }
        }

        return r;
    }

    static int afterBody(int i) {
        int r = 0;
        switch (i) {
            case 1:
                r = 1;
                break;
            case 7:
                break;
            case 3:
                break;
            default:
        }

        return r;
    }
}
