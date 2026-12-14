/*
 * The oracle tier's side of repr/jvm's format checks (doc/jvm/SPEC.md §8; bin/repr-jvm checks-oracle, by hand, never a check):
 * each class file under MUTANTS (CLASS/BASE.class, written by test/jvm/checks.ae --write) defined by a loader of its own as
 * the class its base names (NAMES: BASE<tab>internal name), the other classes from DEPS, then initialized (-Xverify:all):
 * a line each, PATH<tab>ok, or the Throwable's simple name and message (link ... when linking threw).
 *   java -Xverify:all HotSpotFormat MUTANTS DEPS NAMES
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
import java.io.File;
import java.net.URL;
import java.net.URLClassLoader;
import java.nio.file.*;
import java.util.*;

public class HotSpotFormat {
    public static void main(String[] a) throws Exception {
        URL[] cp = { new File(a[1]).toURI().toURL() };
        Map<String, String> names = new HashMap<>();
        for (String l : Files.readAllLines(Paths.get(a[2]))) { String[] kv = l.split("\t"); names.put(kv[0], kv[1]); }
        List<Path> fs = new ArrayList<>();
        try (var s = Files.walk(Paths.get(a[0]))) { s.filter(p -> p.toString().endsWith(".class")).forEach(fs::add); }
        Collections.sort(fs);
        for (Path f : fs) {
            byte[] b = Files.readAllBytes(f);
            String nm = names.get(f.getFileName().toString().replace(".class", "")).replace('/', '.');
            class L extends ClassLoader {
                L() { super(new URLClassLoader(cp, null)); }
                Class<?> def() { return defineClass(nm, b, 0, b.length); }
            }
            L l = new L();
            String v;
            try {
                Class<?> c = l.def();
                try { Class.forName(c.getName(), true, l); v = "ok"; }
                catch (ExceptionInInitializerError e) { v = "ok"; }
                catch (Throwable e) { v = "link " + e.getClass().getSimpleName() + ": " + e.getMessage(); }
            } catch (Throwable t) {
                v = t.getClass().getSimpleName() + ": " + t.getMessage();
            }
            System.out.println(Paths.get(a[0]).relativize(f) + "\t" + v.replace('\n', ' ').replace('\t', ' '));
        }
    }
}
