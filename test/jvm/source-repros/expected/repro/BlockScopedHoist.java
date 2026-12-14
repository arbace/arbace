package repro;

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
            StringBuilder invokerx = new StringBuilder("u");
            Object[] unboxArgs = new Object[]{names[2], invokerx};
            names[3] = unboxArgs;
        }

        String prev = names[3] == null ? null : new StringBuilder().append("x").append(base).toString();
        return prev != null ? prev : "y";
    }

    public static void main(String[] args) {
        System.out.println(make(new Object[4], 3));
    }
}
