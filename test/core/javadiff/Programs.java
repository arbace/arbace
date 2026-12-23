import java.io.*;

/** Runs programs of gen.py on the JVM, the oracle's side: "== NAME" and what NAME.Main prints, an error it ends with by its class. */
public class Programs {
    public static void main(String[] names) throws Exception {
        PrintStream out = new PrintStream(new FileOutputStream(FileDescriptor.out), false, "UTF-8");
        System.setOut(out);
        for (String n : names) {
            out.println("== " + n);
            try {
                Class.forName(n + ".Main").getMethod("main", String[].class).invoke(null, (Object) null);
            } catch (Throwable t) {
                Throwable c = t instanceof java.lang.reflect.InvocationTargetException ? t.getCause() : t;
                out.println("ended: " + c.getClass().getName());
            }
        }
        out.flush();
    }
}
