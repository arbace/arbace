package repro;

public class EmptyCaseBreaksControl {
    static int shared(int i) {
        int r = 0;
        switch (i) {
            case 1:
            case 3:
            case 7:
                break;
            default:
                r = 2;
        }

        return r;
    }

    static int bodyThenDefault(int i) {
        int r = 0;
        switch (i) {
            case 1:
                r = 1;
                break;
            default:
        }

        return r;
    }

    static int noDefault(int i) {
        int r = 0;
        switch (i) {
            case 1:
                r = 1;
                break;
            case 2:
                r = 2;
        }

        return r;
    }
}
