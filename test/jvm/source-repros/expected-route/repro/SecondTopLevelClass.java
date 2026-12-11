package repro;

public class SecondTopLevelClass {
    public static void main(String[] args) {
        System.out.println(new SecondHelper().twice(21));
    }
}

class SecondHelper {
    int twice(int x) {
        return 2 * x;
    }
}
