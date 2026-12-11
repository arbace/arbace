package repro;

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

        String prev = names[2] == null ? null : new StringBuilder().append("x").append(base).toString();
        return prev != null ? prev : "y";
    }

    public static void main(String[] args) {
        System.out.println(make(new Object[4], 3));
    }
}
