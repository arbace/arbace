package repro;

// the decompiler route's t05876, t05977, t06261, t06274 (patch 0041): a second top-level class of a source file written into a
// file of its own name, recompiled with SourceFile "SecondHelper.java" where the original's is "SecondTopLevelClass.java"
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
