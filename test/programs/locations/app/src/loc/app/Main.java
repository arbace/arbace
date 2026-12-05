package loc.app;

import java.io.File;
import java.io.InputStream;
import java.net.URL;
import java.net.URLDecoder;
import loc.lib.Names;
import loc.plain.Plain;

/** Finds each class's class path entry from its class file's URL, as Ghidra's SystemUtilities does. */
public class Main {
    /** Ghidra's SystemUtilities.getSourceLocationForClass: the jar, or the class directory, a class came from. */
    static File sourceLocation(Class<?> c) throws Exception {
        URL url = c.getClassLoader().getResource(c.getName().replace('.', '/') + ".class");
        String f = URLDecoder.decode(url.getFile(), "UTF-8");
        if ("file".equals(url.getProtocol())) {
            File file = new File(f);
            for (int i = 0; i < c.getPackageName().split("\\.").length + 1; i++)
                file = file.getParentFile();
            return file;
        }
        if ("jar".equals(url.getProtocol()) && f.startsWith("file:"))
            return new File(f.substring(5, f.indexOf('!')));
        return null;
    }

    static String opened(URL u) {
        try (InputStream in = u.openStream()) {
            return "opened";
        } catch (Exception e) {
            return e.getClass().getName();
        }
    }

    public static void main(String[] args) throws Exception {
        ClassLoader cl = Main.class.getClassLoader();
        System.out.println("modules " + Names.tag() + " " + Plain.tag());
        URL lib = cl.getResource("loc/lib/Names.class");
        URL app = cl.getResource("loc/app/Main.class");
        System.out.println("lib: " + lib);
        System.out.println("lib's jar: " + sourceLocation(Names.class));
        System.out.println("app: " + app);
        System.out.println("app's directory: " + sourceLocation(Main.class));
        System.out.println("findAll: " + java.util.Collections.list(cl.getResources("loc/app/Main.class")));
        // the controls
        URL plain = cl.getResource("loc/plain/Plain.class");
        File p = sourceLocation(Plain.class);
        System.out.println("plain: " + plain.getProtocol() + ", a .jar: " + p.getName().endsWith(".jar")
                           + ", a location's: " + p.getPath().startsWith("/nonexistent-arbace-sample"));
        System.out.println("lib opened: " + opened(lib) + ", as a stream: " + cl.getResourceAsStream("loc/lib/Names.class"));
        System.out.println("app opened: " + opened(app) + ", as a stream: " + cl.getResourceAsStream("loc/app/Main.class"));
        System.out.println("absent: " + cl.getResource("loc/app/Absent.class"));
        URL r = cl.getResource("loc/app/app.txt");
        System.out.println("resource: " + r.getProtocol() + ", a location's: " + r.toString().contains("nonexistent-arbace-sample"));
    }
}
