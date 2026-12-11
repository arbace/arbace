package repro;

// the control of BlockScopedHoist: the second block's local takes no slot below the first's
public class BlockScopedHoistControl {
    static String make(Object[] names, int base) {
        {
            String type = String.valueOf(base);
            names[1] = new Object[type.length() + 1];
        }

        {
            Object[] tfArgs = new Object[]{names[0], names[1]};
            names[2] = tfArgs;
        }

        String prev = names[2] == null ? null : "x" + base;
        return prev != null ? prev : "y";
    }

    public static void main(String[] args) {
        System.out.println(make(new Object[4], 3));
    }
}
