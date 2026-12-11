package repro;

public class SecondTopLevelClassControl {
    public static void main(String[] args) {
        System.out.println(new SecondTopLevelClassControl.Helper().twice(21));
    }

    static class Helper {
        int twice(int x) {
            return 2 * x;
        }
    }
}
