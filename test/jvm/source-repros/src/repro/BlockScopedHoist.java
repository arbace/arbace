package repro;

// patch 0044 (java.base's MethodHandleImpl.makeTableSwitchForm): locals of three blocks reuse one another's slots; a local of
// the second block, its slot below one of the first's, was hoisted into the first block, out of its uses' scope
public class BlockScopedHoist {
    static String make(Object[] names, int base) {
        {
            String type = String.valueOf(base);
            StringBuilder invoker = new StringBuilder(type);
            Object[] args = new Object[invoker.length() + 1];
            args[0] = names[0];
            names[1] = args;
        }

        {
            Object[] tfArgs = new Object[]{names[0], names[1]};
            names[2] = tfArgs;
        }

        {
            StringBuilder invoker = new StringBuilder("u");
            Object[] unboxArgs = new Object[]{names[2], invoker};
            names[3] = unboxArgs;
        }

        String prev = names[3] == null ? null : "x" + base;
        return prev != null ? prev : "y";
    }

    public static void main(String[] args) {
        System.out.println(make(new Object[4], 3));
    }
}
