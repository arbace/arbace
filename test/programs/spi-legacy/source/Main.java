package legacy;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.URL;
import java.util.Enumeration;

/**
 * A library that reads its service files by hand, as relaxngDatatype's DatatypeLibraryLoader and isorelax's
 * VerifierFactoryLoader do (A23 of the Ghidra demo's G3 plan): ClassLoader.getResources of
 * META-INF/services/NAME over every jar of the class path, each line a class name (# a comment), the class
 * loaded by Class.forName and instantiated by Class.newInstance.
 */
public class Main {
    static void instantiate(ClassLoader cl, String name) throws Exception {
        try {
            Greeter g = (Greeter) Class.forName(name).newInstance();
            System.out.println("  " + name + ": " + g.greet());
        } catch (ClassNotFoundException e) {
            System.out.println("  " + name + ": ClassNotFoundException");
        }
    }

    static void providers(ClassLoader cl, String service) throws Exception {
        Enumeration<URL> urls = cl.getResources("META-INF/services/" + service);
        int n = 0;
        while (urls.hasMoreElements()) {
            URL u = urls.nextElement();
            n++;
            System.out.println(service + " file " + n + ": " + u.getProtocol());
            BufferedReader r = new BufferedReader(new InputStreamReader(u.openStream(), "UTF-8"));
            String line = r.readLine();
            while (line != null) {
                int hash = line.indexOf('#');
                String name = (hash >= 0 ? line.substring(0, hash) : line).trim();
                if (!name.isEmpty())
                    instantiate(cl, name);
                line = r.readLine();
            }
            r.close();
        }
        System.out.println(service + ": " + n + " files");
    }

    public static void main(String[] args) throws Exception {
        ClassLoader cl = Main.class.getClassLoader();
        providers(cl, "legacy.Greeter");
        // an entry no jar has finds nothing
        providers(cl, "legacy.Nothing");
        // the stream of the first file, by the loader's and the system's
        BufferedReader r = new BufferedReader(new InputStreamReader(
            ClassLoader.getSystemResourceAsStream("META-INF/services/legacy.Greeter"), "UTF-8"));
        System.out.println("first line: " + r.readLine());
        // a class no services file names is not in the program
        try {
            Class.forName("legacy." + new StringBuilder("Unlisted"));
            System.out.println("unlisted present");
        } catch (ClassNotFoundException e) {
            System.out.println("unlisted absent");
        }
    }
}
