/*
 * Arbace (overlay/jdk, doc/go/JRT-NOTES.md "Resources by URL"): the Go build's class path as
 * the class loaders' getResource and getResources see it: the resources embedded in the
 * executable (the jar of the JVM build), then the directories of ARBACE_PATH, in RT.load's
 * order (jrt's ResourceOrPath). An embedded resource's URL is a jar: URL naming the executable,
 * "jar:file:/path/to/arbace!/arbace/core.ae", as the JVM's for a resource of arbace.jar,
 * opened by this class's handler (the jar: connection of the JDK is outside the world); a
 * file of ARBACE_PATH has its file: URL, as the JVM's class path directories give it. The
 * natives are jrt's Go (go/arbace/jrt/resources.ae).
 * Since A5 of the Ghidra case study's G1 plan (doc/go/J2G-SPEC.md §10.3, "Resources by URL"): a resource
 * that several of a program's resource directories hold (the jars of its class path) is embedded once
 * a directory, the first at its path, directory K's at META-INF/arbace/roots/K/PATH, listed in the index
 * META-INF/arbace/roots-index (j2g, arbace.j2g.meta), so that getResources enumerates one URL a directory, in
 * the class path's order; and a translated class's class file has a URL, "jar:...!/p/C.class", as the
 * JDK's class path gives one, though no bytes (the Go build has no class files: opening it fails, so
 * getResourceAsStream answers null, as the JDK's does for a URL it cannot open). ClassLoader's resource
 * methods in translated code call the statics below (j2g's support functions, arbace.j2g.model's
 * class-loader-resource-helpers); since java-bytecode-1122 resources(String) too.
 * Since GH4 (iii) of that plan: the class path's entries by name. j2g embeds META-INF/arbace/classpath
 * (K NAME a line, one a resource directory in the class path's order: java.class.path is these names,
 * joined by the path separator) and META-INF/arbace/owners (K PATH a line: the entry that has a plain path
 * first, which tells an entry's resources from the JDK's and another entry's). classPath() lists the
 * names, findIn(entry, name) resolves a resource of one entry to its URL, and inDirectory answers for a
 * directory that is an entry's name as the file: URL of a directory would (a URLClassLoader over
 * new File(entry).toURI().toURL() finds the entry's embedded resources). The names are names only: no
 * file of the host's file system has them (java.io.File does not see the embedded resources).
 * Since A17 of the Ghidra case study's G2 plan (GH15 (a); doc/go/J2G-SPEC.md §10.3, "Package listings"): each
 * entry's listing. j2g embeds META-INF/arbace/entries (K NAME a line: entry K's resources, the class files of
 * its translated classes, p/C.class, and the directories above them, p/), so that getResources("p") of a
 * package answers one URL an entry that holds p's classes or resources, in the class path's order (the first
 * entry's at the plain path, entry K's at META-INF/arbace/roots/K/p, as A5's copies), and the URL's connection
 * is a JarURLConnection whose JarFile lists the entry's names: a resource with its bytes, a directory, and a
 * translated class as a names-only entry whose bytes are refused (FileNotFoundException, as A5's connection
 * refuses a class file's). The JarFile is a stored zip of the entry written once to java.io.tmpdir and
 * deleted as it is opened (ZipFile.OPEN_DELETE); getName() is the entry's name.
 * Since the Ghidra demo's job 4, round 5 (doc/go/J2G-SPEC.md §10.3, "Class files by entry location"): an entry's location.
 * j2g embeds META-INF/arbace/locations (K PATH a line, j2g's --entry-location: the path the JDK's class path would name for
 * entry K), and a translated class's class file whose entry (the first whose listing names p/C.class) has one answers
 * getResource under it, as the JDK's class path does: "jar:file:/PATH!/p/C.class" when PATH ends with .jar, else
 * "file:/PATH/p/C.class" (PATH made absolute and canonical, as the JDK's class path makes its entries), so that code
 * finding a class's jar or class directory by its class file's URL (Ghidra's SystemUtilities.getSourceLocationForClass,
 * then Application's module of a class) finds that place. Still no class bytes: opening such a URL (made here) fails
 * with FileNotFoundException at connect, so getResourceAsStream answers null as for A5's URL; only the URL's text read back
 * into a new URL opens what the host's file there holds, as the JDK would. A class whose entry has no location (or no
 * entry: no --entry-classes) keeps A5's URL.
 * Since java-ffm-1127 URL's default jar: handler is this class's (jarHandler): a jar: URL naming the executable opens its
 * embedded resource whatever made it (a URL's string read back, a relative spec resolved against one), another jar file's
 * as the JDK's handler opens it.
 * Since the application class loader's class path (doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: the application
 * loader's class path"; the user's ruling of 2026-12-11): the system loader's resources are also those of the application
 * class loader's class path (jrt's, go/arbace/jrt/classpath.ae; the class-file crop's runner's -cp), after the embedded
 * ones and before ARBACE_PATH's, as URLClassPath finds them: a directory's file: URL, a jar's jar: URL.
 * Since jvm-resources-1224 every way to a resource is this lookup: Class's and ClassLoader's getResource,
 * getResources, resources and getResourceAsStream, translated or called by reflection (j2g's J2g_ClassLoader functions,
 * a loader's own overrides first), and Module's of an unnamed module. A loader that is none of the built-in ones asks
 * its parent, then its findResource or findResources (ClassLoader's protocol: the statics here answer the parent's part,
 * j2g's J2g_ClassLoaderGetResourceSuper and the rest ask the protected methods, which this package may not call).
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

import java.io.ByteArrayInputStream;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.io.UncheckedIOException;
import java.net.MalformedURLException;
import java.net.URL;
import java.net.URLConnection;
import java.net.URLStreamHandler;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Enumeration;
import java.util.List;
import java.util.Objects;
import java.util.Spliterator;
import java.util.Spliterators;
import java.util.jar.JarEntry;
import java.util.jar.JarFile;
import java.util.zip.CRC32;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;
import java.util.zip.ZipOutputStream;
import java.util.stream.Stream;
import java.util.stream.StreamSupport;
import sun.net.www.ParseUtil;

/** The resources of the Go build's class path, by URL. */
public final class ClassPathResources {

    private ClassPathResources() {
    }

    /** The executable's path (the jar: URLs' file), found once. */
    private static String executable;

    /** The handler of the embedded resources' URLs. */
    private static final EmbeddedHandler handler = new EmbeddedHandler();

    /** Is name an embedded resource? */
    private static native boolean embedded0(String name);

    /** The embedded resource's bytes, or null. */
    private static native byte[] bytes0(String name);

    /** The executable's absolute path ("" when the host cannot tell). */
    private static native String executable0();

    /** Is loader the application class loader? */
    private static native boolean isApp0(ClassLoader loader);

    /** The bytes of resource name in a store entry of ARBACE_PATH, which has no URL, or null. */
    private static native byte[] storeBytes0(String name);

    /**
     * The application class loader's class path: the canonical paths its appendToClassPathForInstrumentation
     * appended, in order (jrt's).
     */
    private static native String[] appClassPath0();

    /**
     * The URLs of resource name on the application class loader's class path, in its order, as URLClassPath
     * finds them: a directory's file: URL (inDirectory), a jar's jar: URL when it has the entry; the first
     * alone unless all.
     */
    private static List<URL> onClassPath(String name, boolean all) {
        List<URL> urls = new ArrayList<>();
        for (String e : appClassPath0()) {
            File f = new File(e);
            URL u = null;
            if (f.isDirectory()) {
                URL b = directoryURL(e);
                u = b == null ? null : inDirectory(b, name);
            } else if (f.isFile()) {
                u = inJar(f, name);
            }
            if (u != null) {
                urls.add(u);
                if (!all)
                    break;
            }
        }
        return urls;
    }

    /** The jar: URL of entry name of jar file f, as URLClassPath's JarLoader makes it; null when it has none. */
    private static URL inJar(File f, String name) {
        if (name.startsWith("/"))
            return null;
        ZipFile z = null;
        try {
            z = new ZipFile(f);
            if (z.getEntry(name) == null)
                return null;
            return new URL(null, "jar:" + ParseUtil.fileToEncodedURL(f) + "!/" + ParseUtil.encodePath(name, false), handler);
        } catch (IOException e) {
            return null;
        } finally {
            if (z != null) {
                try {
                    z.close();
                } catch (IOException e) {
                }
            }
        }
    }

    private static String executable() {
        synchronized (ClassPathResources.class) {
            if (executable == null) {
                String p = executable0();
                executable = p.isEmpty() ? "/arbace" : p;
            }
            return executable;
        }
    }

    /**
     * The directories of ARBACE_PATH, in order; not its store entries (HostStore.pathEntries),
     * whose resources have no URL.
     */
    private static List<String> path() {
        List<String> dirs = new ArrayList<>();
        String p = System.getenv("ARBACE_PATH");
        if (p != null) {
            for (String d : HostStore.pathEntries(p)) {
                if (!d.startsWith("store:"))
                    dirs.add(d);
            }
        }
        return dirs;
    }

    /** The embedded resource's bytes, or null (ServiceLoader's registry, META-INF/arbace/services). */
    public static byte[] embeddedBytes(String name) {
        return bytes0(name);
    }

    /** The resource roots' index (META-INF/arbace/roots-index: "K NAME" a line; not META-INF/arbace/roots, the copies' directory), read once: the K's in order. */
    private static List<String> roots;

    private static List<String> roots() {
        synchronized (ClassPathResources.class) {
            if (roots == null) {
                List<String> ks = new ArrayList<>();
                byte[] b = bytes0("META-INF/arbace/roots-index");
                if (b != null) {
                    for (String line : new String(b, java.nio.charset.StandardCharsets.UTF_8).split("\n")) {
                        int i = line.indexOf(' ');
                        if (i > 0)
                            ks.add(line.substring(0, i));
                    }
                }
                roots = ks;
            }
            return roots;
        }
    }

    /** The entries' names (META-INF/arbace/classpath), by index K; empty when the program has no resource directory. */
    private static List<String> entries;

    private static synchronized List<String> entries() {
        if (entries == null) {
            List<String> names = new ArrayList<>();
            byte[] b = bytes0("META-INF/arbace/classpath");
            if (b != null) {
                for (String line : new String(b, java.nio.charset.StandardCharsets.UTF_8).split("\n")) {
                    int i = line.indexOf(' ');
                    if (i > 0)
                        names.add(line.substring(i + 1));
                }
            }
            entries = names;
        }
        return entries;
    }

    /** The first entry (index) of each plain path of the resource directories (META-INF/arbace/owners), read once. */
    private static java.util.Map<String, Integer> owners;

    private static synchronized java.util.Map<String, Integer> owners() {
        if (owners == null) {
            java.util.Map<String, Integer> m = new java.util.HashMap<>();
            byte[] b = bytes0("META-INF/arbace/owners");
            if (b != null) {
                for (String line : new String(b, java.nio.charset.StandardCharsets.UTF_8).split("\n")) {
                    int i = line.indexOf(' ');
                    if (i > 0)
                        m.put(line.substring(i + 1), Integer.parseInt(line.substring(0, i)));
                }
            }
            owners = m;
        }
        return owners;
    }

    /** The entries' listings (META-INF/arbace/entries: K NAME a line), entry K's names sorted, read once (A17). */
    private static List<List<String>> listings;

    private static synchronized List<List<String>> listings() {
        if (listings == null) {
            List<List<String>> ls = new ArrayList<>();
            for (int k = 0; k < entries().size(); k++)
                ls.add(new ArrayList<>());
            byte[] b = bytes0("META-INF/arbace/entries");
            if (b != null) {
                for (String line : new String(b, java.nio.charset.StandardCharsets.UTF_8).split("\n")) {
                    int i = line.indexOf(' ');
                    if (i > 0) {
                        int k = Integer.parseInt(line.substring(0, i));
                        if (k >= 0 && k < ls.size())
                            ls.get(k).add(line.substring(i + 1));
                    }
                }
            }
            for (List<String> l : ls)
                Collections.sort(l);
            listings = ls;
        }
        return listings;
    }

    /** The entries' locations (META-INF/arbace/locations: K PATH a line), by index K, read once; empty without one. */
    private static java.util.Map<Integer, String> locations;

    private static synchronized java.util.Map<Integer, String> locations() {
        if (locations == null) {
            java.util.Map<Integer, String> m = new java.util.HashMap<>();
            byte[] b = bytes0("META-INF/arbace/locations");
            if (b != null) {
                for (String line : new String(b, java.nio.charset.StandardCharsets.UTF_8).split("\n")) {
                    int i = line.indexOf(' ');
                    if (i > 0)
                        m.put(Integer.parseInt(line.substring(0, i)), line.substring(i + 1));
                }
            }
            locations = m;
        }
        return locations;
    }

    /** The handlers of the class files' URLs under an entry's location: their connections refuse (no class bytes). */
    private static final URLStreamHandler locatedFileHandler = new LocatedFileHandler();

    private static final URLStreamHandler locatedJarHandler = new LocatedJarHandler();

    /** The file: URLs' handler of class files under a class directory's location. */
    static final class LocatedFileHandler extends URLStreamHandler {
        @Override
        protected URLConnection openConnection(URL u) {
            return new NoClassFileConnection(u);
        }
    }

    /** The jar: URLs' handler of class files under a jar's location. */
    static final class LocatedJarHandler extends sun.net.www.protocol.jar.Handler {
        @Override
        protected URLConnection openConnection(URL u) {
            return new NoClassFileConnection(u);
        }
    }

    /** The connection of a translated class's class file under its entry's location: connecting fails (no class file). */
    static final class NoClassFileConnection extends URLConnection {
        NoClassFileConnection(URL u) {
            super(u);
        }

        @Override
        public void connect() throws IOException {
            throw new FileNotFoundException(url + " (a translated class has no class file)");
        }

        @Override
        public InputStream getInputStream() throws IOException {
            connect();
            return null;
        }
    }

    /**
     * The URL of class file name (classFile's) under its entry's location (the first entry whose listing names it): the
     * JDK class path's URL of that entry's class (a jar's, PATH ending with .jar, else a class directory's); null when the
     * entry has no location or there is no entry.
     */
    private static URL locatedClassFile(String name) {
        java.util.Map<Integer, String> ls = locations();
        if (ls.isEmpty())
            return null;
        List<Integer> hs = holders(name);
        String loc = hs.isEmpty() ? null : ls.get(hs.get(0));
        if (loc == null)
            return null;
        try {
            File f = new File(loc);
            try {
                f = f.getCanonicalFile();
            } catch (IOException e) {
                f = f.getAbsoluteFile();
            }
            String base = ParseUtil.fileToEncodedURL(f).toString();
            String enc = ParseUtil.encodePath(name, false);
            if (loc.endsWith(".jar"))
                return new URL(null, "jar:" + base + "!/" + enc, locatedJarHandler);
            return new URL(null, (base.endsWith("/") ? base : base + "/") + enc, locatedFileHandler);
        } catch (MalformedURLException e) {
            return null;
        }
    }

    /** The URL of a translated class's class file: under its entry's location, else A5's jar: URL naming the executable. */
    private static URL classFileURL(String name) {
        URL u = locatedClassFile(name);
        return u != null ? u : embeddedURL(name);
    }

    /** Does entry k's listing have name? */
    private static boolean lists(int k, String name) {
        List<List<String>> ls = listings();
        return k >= 0 && k < ls.size() && Collections.binarySearch(ls.get(k), name) >= 0;
    }

    /** The directory a package's resource name names ("p" or "p/": "p/"), or null ("" or "/"). */
    private static String dirName(String name) {
        if (name.isEmpty() || name.startsWith("/"))
            return null;
        return name.endsWith("/") ? name : name + "/";
    }

    /** The entries whose listings have name, in the class path's order. */
    private static List<Integer> holders(String name) {
        List<Integer> ks = new ArrayList<>();
        if (name != null) {
            for (int k = 0; k < listings().size(); k++) {
                if (lists(k, name))
                    ks.add(k);
            }
        }
        return ks;
    }

    /**
     * The URL of directory name (a package, "p" or "p/") in entry k, which lists it: the plain path for the
     * first entry listing it, else entry k's root copy's path (A5's), so that each URL names its entry.
     */
    private static URL directoryIn(int k, String name) {
        List<Integer> hs = holders(dirName(name));
        if (!hs.isEmpty() && hs.get(0).intValue() == k)
            return embeddedURL(name);
        return embeddedURL("META-INF/arbace/roots/" + k + "/" + name);
    }

    /** The package directory name's URLs, one an entry listing it, in order (A17). */
    private static List<URL> directoryURLs(String name) {
        List<URL> urls = new ArrayList<>();
        String d = dirName(name);
        if (d != null) {
            for (int k : holders(d))
                urls.add(directoryIn(k, name));
        }
        return urls;
    }

    /** The class path's entries' names, in order (java.class.path's parts): a copy. */
    public static List<String> classPath() {
        return new ArrayList<>(entries());
    }

    /** The index of the entry named name, or -1. */
    private static int entryIndex(String name) {
        return name == null ? -1 : entries().indexOf(name);
    }

    /**
     * The URL of resource name in the class path's entry (one of classPath()'s names), a jar: URL
     * of the embedded resource, or null: the entry has no such resource, or is no entry.
     */
    public static URL findIn(String entry, String name) {
        if (name == null)
            throw new NullPointerException();
        int k = entryIndex(entry);
        if (k < 0 || name.startsWith("/"))
            return null;
        String copy = "META-INF/arbace/roots/" + k + "/" + name;
        if (embedded0(copy))
            return embeddedURL(copy);
        if (embedded0(name)) {
            Integer o = owners().get(name);
            if (o != null && o.intValue() == k)
                return embeddedURL(name);
        }
        String d = dirName(name);
        if (d != null && lists(k, d))
            return directoryIn(k, name);
        return null;
    }

    /** The entry whose name a directory is (the name, or the file it names as the working directory has it), or null. */
    private static String entryOf(File dir) {
        List<String> es = entries();
        if (es.isEmpty())
            return null;
        try {
            File d = dir.getCanonicalFile();
            for (String e : es) {
                if (e.equals(dir.getPath()) || new File(e).getCanonicalFile().equals(d))
                    return e;
            }
        } catch (IOException x) {
        }
        return null;
    }

    /** Is name the class file of a class of the program ("p/C.class", p.C in jrt's registry)? */
    private static boolean classFile(String name) {
        if (!name.endsWith(".class") || name.startsWith("/") || name.indexOf("..") >= 0)
            return false;
        String bn = name.substring(0, name.length() - ".class".length()).replace('/', '.');
        if (bn.isEmpty() || bn.endsWith("module-info") || bn.endsWith("package-info"))
            return false;
        try {
            Class.forName(bn, false, null);
            return true;
        } catch (ClassNotFoundException | LinkageError | IllegalArgumentException e) {
            return false;
        }
    }

    /** The URL of an embedded resource. */
    private static URL embeddedURL(String name) {
        try {
            return new URL(null, "jar:" + ParseUtil.fileToEncodedURL(new File(executable())) + "!/" + name, handler);
        } catch (MalformedURLException e) {
            return null;
        }
    }

    /**
     * The URL of resource name under base, a file: URL of a directory (ending with /), if that
     * file exists, as the JDK's URLClassPath.FileLoader finds it: base resolving the encoded
     * name, a name with ".." only within the directory; null otherwise.
     */
    public static URL inDirectory(URL base, String name) {
        try {
            File dir = new File(ParseUtil.decode(base.getFile().replace('/', File.separatorChar))).getCanonicalFile();
            URL normalizedBase = new URL(base, ".");
            URL url = new URL(base, ParseUtil.encodePath(name, false));
            if (!url.getFile().startsWith(normalizedBase.getFile()))
                return null;
            File file;
            if (name.indexOf("..") != -1) {
                file = new File(dir, name.replace('/', File.separatorChar)).getCanonicalFile();
                if (!file.getPath().startsWith(dir.getPath()))
                    return null;
            } else {
                file = new File(dir, name.replace('/', File.separatorChar));
            }
            if (!file.exists() && !dir.exists()) {
                String e = entryOf(dir);
                return e == null ? null : findIn(e, name);
            }
            return file.exists() ? url : null;
        } catch (IOException | IllegalArgumentException e) {
            return null;
        }
    }

    /** The file: URL of a directory of ARBACE_PATH, as the JVM's class path makes it, or null. */
    private static URL directoryURL(String d) {
        try {
            File f = new File(d).getAbsoluteFile();
            return f.isDirectory() ? ParseUtil.fileToEncodedURL(f) : null;
        } catch (MalformedURLException e) {
            return null;
        }
    }

    /** The first URL of resource name on the class path, or null. */
    public static URL find(String name) {
        return find(name, true);
    }

    /**
     * The URL Class.getResource gives of a class of the bootstrap loader (the JDK's classes): an embedded resource
     * or one of ARBACE_PATH's, the runtime's own, not one of the application loader's class path; else null.
     */
    public static URL bootResource(String name) {
        return find(name, false);
    }

    private static URL find(String name, boolean app) {
        if (name == null)
            throw new NullPointerException();
        if (embedded0(name))
            return embeddedURL(name);
        List<URL> cp = app ? onClassPath(name, false) : List.of();
        if (!cp.isEmpty())
            return cp.get(0);
        for (String d : path()) {
            URL b = directoryURL(d);
            URL u = b == null ? null : inDirectory(b, name);
            if (u != null)
                return u;
        }
        if (classFile(name))
            return classFileURL(name);
        List<URL> ds = directoryURLs(name);
        return ds.isEmpty() ? null : ds.get(0);
    }

    /** Every URL of resource name on the class path, in order. */
    public static List<URL> findAll(String name) {
        if (name == null)
            throw new NullPointerException();
        List<URL> urls = new ArrayList<>();
        if (embedded0(name))
            urls.add(embeddedURL(name));
        for (String k : roots()) {
            String copy = "META-INF/arbace/roots/" + k + "/" + name;
            if (embedded0(copy))
                urls.add(embeddedURL(copy));
        }
        urls.addAll(onClassPath(name, true));
        if (urls.isEmpty() && classFile(name))
            urls.add(classFileURL(name));
        if (urls.isEmpty())
            urls.addAll(directoryURLs(name));
        for (String d : path()) {
            URL b = directoryURL(d);
            URL u = b == null ? null : inDirectory(b, name);
            if (u != null)
                urls.add(u);
        }
        return urls;
    }

    /**
     * ClassLoader.getResource of a loader but its own findResource (j2g asks it when this is null): the application
     * loader's the class path's; another's its parent's; the platform loader and the bootstrap loader (null) find none
     * (the JDK's own resources are the embedded ones, found through the application loader).
     */
    public static URL getResource(ClassLoader loader, String name) {
        if (name == null)
            throw new NullPointerException();
        if (isApp0(loader))
            return find(name);
        ClassLoader parent = loader == null || loader == ClassLoader.getPlatformClassLoader() ? null : loader.getParent();
        return parent == null ? null : parent.getResource(name);
    }

    /** ClassLoader.getResources of a loader but its own findResources, as getResource finds them. */
    public static Enumeration<URL> getResources(ClassLoader loader, String name) throws IOException {
        if (name == null)
            throw new NullPointerException();
        if (isApp0(loader))
            return Collections.enumeration(findAll(name));
        ClassLoader parent = loader == null || loader == ClassLoader.getPlatformClassLoader() ? null : loader.getParent();
        return parent == null ? Collections.emptyEnumeration() : parent.getResources(name);
    }

    /** The URLs of first, then those of second (a null one has none), asked as the caller asks: ClassLoader's CompoundEnumeration. */
    public static Enumeration<URL> both(Enumeration<URL> first, Enumeration<URL> second) {
        return new Enumeration<URL>() {
            @Override
            public boolean hasMoreElements() {
                return first != null && first.hasMoreElements() || second != null && second.hasMoreElements();
            }

            @Override
            public URL nextElement() {
                if (first != null && first.hasMoreElements())
                    return first.nextElement();
                if (second != null && second.hasMoreElements())
                    return second.nextElement();
                throw new java.util.NoSuchElementException();
            }
        };
    }

    /**
     * ClassLoader.resources of a loader (java-bytecode-1122, the user's decision (a) of 2026-11-23): a lazy stream of
     * the loader's getResources (its own override first, as translated code calls it), getResources called when the
     * stream is consumed, its IOException an UncheckedIOException then, as jdk26u's ClassLoader.resources; the name
     * checked first (NullPointerException).
     */
    public static Stream<URL> resources(ClassLoader loader, String name) {
        Objects.requireNonNull(name);
        int characteristics = Spliterator.NONNULL | Spliterator.IMMUTABLE;
        return StreamSupport.stream(() -> {
            try {
                return Spliterators.spliteratorUnknownSize(loader.getResources(name).asIterator(), characteristics);
            } catch (IOException e) {
                throw new UncheckedIOException(e);
            }
        }, characteristics, false);
    }

    /**
     * ClassLoader.getResourceAsStream of a loader, as the JDK's: getResource's URL opened, null when
     * there is none or it cannot be opened (a translated class's file). The application loader's embedded resources
     * are read without a URL, and those of ARBACE_PATH's store entries, which have none, last.
     */
    public static InputStream getResourceAsStream(ClassLoader loader, String name) {
        if (name == null)
            throw new NullPointerException();
        boolean app = isApp0(loader);
        byte[] b = app ? bytes0(name) : null;
        if (b != null)
            return new ByteArrayInputStream(b);
        URL u = loader == null ? find(name) : loader.getResource(name);
        if (u != null) {
            try {
                return u.openStream();
            } catch (IOException e) {
                return null;
            }
        }
        b = app ? storeBytes0(name) : null;
        return b == null ? null : new ByteArrayInputStream(b);
    }

    /** ClassLoader.getSystemResource: the system loader's. */
    public static URL systemResource(String name) {
        return ClassLoader.getSystemClassLoader().getResource(name);
    }

    /** ClassLoader.getSystemResources: the system loader's. */
    public static Enumeration<URL> systemResources(String name) throws IOException {
        return ClassLoader.getSystemClassLoader().getResources(name);
    }

    /** ClassLoader.getSystemResourceAsStream: the system loader's. */
    public static InputStream systemResourceAsStream(String name) {
        return getResourceAsStream(ClassLoader.getSystemClassLoader(), name);
    }

    /**
     * The jar: handler of java.net.URL's default factory (overlay/jdk/variants/URL.ae; java-ffm-1127): a jar: URL naming
     * the executable, however it was made (new URL(spec), URI.toURL: an embedded resource's URL read back from its
     * string, or resolved against one, as java.xml's catalog resolves its entries against the JDK catalog's URL), is
     * opened as the embedded resource it names, as the JVM opens a URL of a jar on its class path; any other jar: URL
     * the JDK's way (sun.net.www.protocol.jar.Handler's connection to the jar file).
     */
    public static URLStreamHandler jarHandler() {
        return handler;
    }

    /** Does the jar: URL's file part (before "!/") name the executable? */
    private static boolean namesExecutable(String jarFile) {
        File exe = new File(executable());
        try {
            if (jarFile.equals(ParseUtil.fileToEncodedURL(exe).toString()))
                return true;
        } catch (MalformedURLException e) {
            // no URL of the executable's path: the file: comparison below decides
        }
        if (!jarFile.startsWith("file:"))
            return false;
        return new File(ParseUtil.decode(jarFile.substring("file:".length()))).getAbsolutePath()
                .equals(exe.getAbsolutePath());
    }

    /**
     * The handler of the embedded resources' jar: URLs: their connection reads the resource; since java-ffm-1127 also
     * URL's default jar: handler (jarHandler), a URL of another jar file opened as the JDK's handler opens it.
     */
    static final class EmbeddedHandler extends sun.net.www.protocol.jar.Handler {
        @Override
        protected URLConnection openConnection(URL u) throws IOException {
            String s = u.getFile();
            int i = s.indexOf("!/");
            if (i < 0)
                throw new MalformedURLException("no !/ in spec");
            if (!namesExecutable(s.substring(0, i)))
                return super.openConnection(u);
            return new EmbeddedConnection(u, ParseUtil.decode(s.substring(i + 2)));
        }
    }

    /**
     * An embedded name's entry and plain path: a root copy's (META-INF/arbace/roots/K/PATH) its K and PATH,
     * else the plain path's owner (META-INF/arbace/owners), else the first entry listing it (a class file, a
     * directory), else -1 (the JDK's resources, Arbace's own: no entry's).
     */
    private static Object[] entryAndPath(String name) {
        if (name.startsWith("META-INF/arbace/roots/")) {
            String rest = name.substring("META-INF/arbace/roots/".length());
            int i = rest.indexOf('/');
            if (i > 0) {
                try {
                    return new Object[] {Integer.parseInt(rest.substring(0, i)), rest.substring(i + 1)};
                } catch (NumberFormatException e) {
                }
            }
        }
        Integer o = owners().get(name);
        if (o != null)
            return new Object[] {o, name};
        List<Integer> hs = holders(name);
        if (hs.isEmpty() && dirName(name) != null)
            hs = holders(dirName(name));
        return new Object[] {hs.isEmpty() ? Integer.valueOf(-1) : hs.get(0), name};
    }

    /** Entry k's bytes of plain path name: its root copy's, else the plain path's when k owns it; else null. */
    private static byte[] bytesIn(int k, String name) {
        byte[] b = bytes0("META-INF/arbace/roots/" + k + "/" + name);
        if (b != null)
            return b;
        Integer o = owners().get(name);
        return o != null && o.intValue() == k ? bytes0(name) : null;
    }

    /**
     * The bytes of embedded name: its own, else its entry's resource (a root copy's path of a resource its
     * entry owns at the plain path), else empty for a directory its entry lists; null when none (a class file).
     */
    private static byte[] entryBytes(String name) {
        byte[] b = bytes0(name);
        if (b != null)
            return b;
        Object[] e = entryAndPath(name);
        int k = (Integer) e[0];
        String plain = (String) e[1];
        if (k < 0)
            return null;
        b = bytesIn(k, plain);
        if (b != null)
            return b;
        String d = dirName(plain);
        if (d != null && lists(k, d))
            return new byte[0];
        return null;
    }

    /** The JarFiles of the entries, made once each (a connection's that uses caches). */
    private static final java.util.Map<Integer, JarFile> jarFiles = new java.util.HashMap<>();

    /** Entry k's JarFile (k -1: an empty one), cached when caches is true. */
    static JarFile jarFile(int k, boolean caches) throws IOException {
        synchronized (jarFiles) {
            JarFile j = caches ? jarFiles.get(k) : null;
            if (j == null) {
                j = EmbeddedJarFile.make(k);
                if (caches)
                    jarFiles.put(k, j);
            }
            return j;
        }
    }

    /**
     * An entry of the class path as a JarFile (A17): its listing as a stored zip in java.io.tmpdir, deleted as
     * it is opened; a resource's entry with its bytes, a directory's, and a translated class's names-only
     * (marked by its comment), whose bytes getInputStream refuses.
     */
    static final class EmbeddedJarFile extends JarFile {
        /** The comment of a translated class's names-only entry. */
        static final String NO_CLASS_FILE = "arbace: a translated class, no class file";

        private final String entryName;

        private EmbeddedJarFile(File zip, String entryName) throws IOException {
            super(zip, false, ZipFile.OPEN_READ | ZipFile.OPEN_DELETE);
            this.entryName = entryName;
        }

        static EmbeddedJarFile make(int k) throws IOException {
            List<String> names = k >= 0 && k < listings().size() ? listings().get(k) : Collections.<String>emptyList();
            File zip = File.createTempFile("arbace-entry-", ".jar");
            try (ZipOutputStream out = new ZipOutputStream(new java.io.FileOutputStream(zip))) {
                for (String n : names) {
                    byte[] b = n.endsWith("/") ? new byte[0] : bytesIn(k, n);
                    ZipEntry e = new ZipEntry(n);
                    e.setMethod(ZipEntry.STORED);
                    e.setTime(315532800000L);
                    if (b == null) {
                        b = new byte[0];
                        e.setComment(NO_CLASS_FILE);
                    }
                    CRC32 crc = new CRC32();
                    crc.update(b, 0, b.length);
                    e.setSize(b.length);
                    e.setCompressedSize(b.length);
                    e.setCrc(crc.getValue());
                    out.putNextEntry(e);
                    out.write(b);
                    out.closeEntry();
                }
            } catch (IOException x) {
                zip.delete();
                throw x;
            }
            List<String> es = ClassPathResources.entries();
            return new EmbeddedJarFile(zip, k >= 0 && k < es.size() ? es.get(k) : executable());
        }

        /** The entry's name, as java.class.path lists it. */
        @Override
        public String getName() {
            return entryName;
        }

        @Override
        public synchronized InputStream getInputStream(ZipEntry ze) throws IOException {
            if (ze != null && NO_CLASS_FILE.equals(ze.getComment()))
                throw new FileNotFoundException("JAR entry " + ze.getName() + " not found in " + entryName
                                                + " (a translated class has no class file)");
            return super.getInputStream(ze);
        }
    }

    /**
     * The connection of an embedded resource's URL: a JarURLConnection whose entry is the URL's entry of the
     * class path (A17) and whose entry name is the plain path.
     */
    static final class EmbeddedConnection extends java.net.JarURLConnection {
        private final String name;
        private final int entry;
        private final String plain;
        private byte[] bytes;

        EmbeddedConnection(URL u, String name) throws MalformedURLException {
            super(u);
            this.name = name;
            Object[] e = entryAndPath(name);
            this.entry = (Integer) e[0];
            this.plain = (String) e[1];
        }

        @Override
        public void connect() throws IOException {
            if (!connected) {
                bytes = entryBytes(name);
                if (bytes == null)
                    throw new FileNotFoundException("JAR entry " + name + " not found in " + executable());
                connected = true;
            }
        }

        @Override
        public String getEntryName() {
            return plain.isEmpty() ? null : plain;
        }

        @Override
        public JarFile getJarFile() throws IOException {
            return jarFile(entry, getUseCaches());
        }

        @Override
        public JarEntry getJarEntry() throws IOException {
            String n = getEntryName();
            return n == null ? null : getJarFile().getJarEntry(n);
        }

        @Override
        public InputStream getInputStream() throws IOException {
            connect();
            return new ByteArrayInputStream(bytes);
        }

        @Override
        public long getContentLengthLong() {
            try {
                connect();
            } catch (IOException e) {
                return -1;
            }
            return bytes.length;
        }
    }
}
