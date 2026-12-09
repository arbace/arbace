/*
 * @test
 * @summary java.base's source annotations Override, SuppressWarnings and java.io.Serial (Java SE API: their
 *          retention and targets, absent at run time), java.util.RandomAccess's implementations, and
 *          java.lang.IO's print and println
 */
import java.io.Serial;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.Target;
import java.util.AbstractList;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.LinkedList;
import java.util.List;
import java.util.RandomAccess;

public class BaseTypes {
    static class Thing implements java.io.Serializable {
        @Serial
        private static final long serialVersionUID = 1L;

        @Override
        @SuppressWarnings("unchecked")
        public String toString() {
            return "thing";
        }
    }

    static final class Indexed extends AbstractList<Integer> implements RandomAccess {
        public Integer get(int i) { return i * i; }
        public int size() { return 5; }
    }

    static void describe(Class<? extends java.lang.annotation.Annotation> a) {
        Retention r = a.getAnnotation(Retention.class);
        Target t = a.getAnnotation(Target.class);
        System.out.println(a.getName() + ": annotation=" + a.isAnnotation() + " retention=" + (r == null ? null : r.value())
                           + " targets=" + (t == null ? null : Arrays.toString(t.value())));
    }

    public static void main(String[] args) throws Exception {
        describe(Override.class);
        describe(SuppressWarnings.class);
        describe(Serial.class);
        System.out.println("SuppressWarnings.value: " + SuppressWarnings.class.getMethod("value").getReturnType().getSimpleName());
        System.out.println("toString annotated at run time: " + Thing.class.getMethod("toString").getAnnotations().length);
        System.out.println("Override present: " + Thing.class.getMethod("toString").isAnnotationPresent(Override.class));
        System.out.println("Serial present: " + Thing.class.getDeclaredField("serialVersionUID").isAnnotationPresent(Serial.class));

        System.out.println("RandomAccess: interface=" + RandomAccess.class.isInterface()
                           + " methods=" + RandomAccess.class.getMethods().length);
        List<?>[] lists = { new ArrayList<>(List.of(1, 2)), new LinkedList<>(List.of(1, 2)), Arrays.asList(1, 2),
                            List.of(1, 2), new Indexed(), Collections.unmodifiableList(new LinkedList<>()) };
        StringBuilder sb = new StringBuilder();
        for (List<?> l : lists) sb.append(l instanceof RandomAccess).append(' ');
        System.out.println("instances: " + sb.toString().trim());
        System.out.println("assignable: " + RandomAccess.class.isAssignableFrom(ArrayList.class) + " "
                           + RandomAccess.class.isAssignableFrom(LinkedList.class));
        Indexed ix = new Indexed();
        System.out.println("binarySearch over RandomAccess: " + Collections.binarySearch(ix, 9));

        IO.println("IO.println");
        IO.print("IO.print ");
        IO.print(42);
        IO.println();
        IO.println(List.of("a", "b"));
        IO.println(null);
    }
}
