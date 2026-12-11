package repro;

// the control of SecondTopLevelClass: the helper a nested class of the file's one top-level class
public class SecondTopLevelClassControl {
    static class Helper {
        int twice(int x) {
            return 2 * x;
        }
    }

    public static void main(String[] args) {
        System.out.println(new Helper().twice(21));
    }
}
