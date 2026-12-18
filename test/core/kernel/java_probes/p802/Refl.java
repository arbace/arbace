package p802;

import java.lang.reflect.Method;

// Queue 802: StackWalker with SHOW_REFLECT_FRAMES from a method called by Method.invoke (HiddenFrames' walkFromReflection)
public class Refl {
    void walk() {
        StackWalker.getInstance(StackWalker.Option.SHOW_REFLECT_FRAMES).forEach(f ->
            System.out.println("  " + f.getClassName() + " " + f.getMethodName()));
    }
    public static void main(String[] args) throws Exception {
        Method m = Refl.class.getDeclaredMethod("walk");
        m.invoke(new Refl());
    }
}
