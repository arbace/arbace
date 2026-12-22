/*
 * Arbace (overlay/jdk/javac, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN3", JFS5 (b)):
 * the file manager of javac on Arbace. javac's own JavacFileManager reads through java.nio.file's
 * file systems, jrt:/ and zip, which the Go build does not have; this one serves javac's
 * locations from directories through java.io.File: the source path, the class path, the class
 * output (-d), the platform's system modules (exploded module directories, as the JDK build's
 * jdk/modules holds them), --patch-module's patches and --module-source-path's modules (with the
 * class output's per module: the JDK build's multi-module compilations), module-oriented as
 * javac's Modules, ModuleFinder and ClassWriter ask. It decides only where files come from and go to, not what javac makes of
 * them. Since JFS52 (b) StandardFileManager extends it, the standard file manager of javac's
 * JavaCompiler on Arbace (SystemCompiler). Since F6 (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built:
 * F6") a class file without -d goes where javac's own file manager puts it. Since JCS50 (b) its platforms
 * are --release's too (ReleasePlatforms, CtSymFileManager). Since queue 549 (JCS53 (a), the file manager's part) it is a
 * BaseFileManager, trusted by javac (ClientCodeWrapper.Trusted: not wrapped, so javac sees it and its file objects as
 * its own): Arguments' warnings of a default platform (source.no.system.modules.path, source.no.bootclasspath), -encoding
 * by BaseFileManager's decoding, its file objects PathFileObjects (ArbaceFileObject: raw diagnostics' short names, one
 * object a file), and -source 8's platform class path the system modules' classes. Since JCS51 a location's class loader
 * defines its class files from their bytes (DirLoader: annotation processors). Written for javac's documented javax.tools
 * API (https://github.com/openjdk/jdk26u at baf63fb): Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt.javac;

import com.sun.tools.javac.api.ClientCodeWrapper;
import com.sun.tools.javac.file.ArbaceFileObject;
import com.sun.tools.javac.file.BaseFileManager;
import com.sun.tools.javac.main.Option;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.OutputStreamWriter;
import java.io.Writer;
import java.net.URI;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Iterator;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import javax.tools.FileObject;
import javax.tools.JavaFileManager;
import javax.tools.JavaFileObject;
import javax.tools.StandardLocation;

/** javac's locations as directories (JFS5 (b)): no jrt:/, no zip; files through java.io.File. */
@ClientCodeWrapper.Trusted
public class FileManager extends BaseFileManager {

    /**
     * A file of a directory, with the binary name it was found under (null for output and resources):
     * a PathFileObject (queue 549) of the file's absolute, normalized path, read and written through
     * java.io.File as before.
     */
    @ClientCodeWrapper.Trusted
    public static final class Obj extends ArbaceFileObject {
        final File file;
        final String path;
        final String binaryName;
        final Kind kind;

        Obj(BaseFileManager fm, File file, Kind kind, String binaryName) {
            super(fm, file.getAbsoluteFile().toPath().normalize());
            this.file = file;
            this.path = file.getAbsolutePath();
            this.binaryName = binaryName;
            this.kind = kind;
        }

        @Override
        protected String binaryName() {
            return binaryName;
        }

        @Override
        protected byte[] content() throws IOException {
            return bytes(file);
        }

        /** A source's characters: javac's compilation began reading (FileManager.sourceRead). */
        @Override
        public CharSequence getCharContent(boolean ignoreEncodingErrors) throws IOException {
            if (kind == Kind.SOURCE && fileManager instanceof FileManager fm) {
                fm.sourceRead = true;
            }
            return super.getCharContent(ignoreEncodingErrors);
        }

        @Override
        public String getName() {
            return file.getPath();
        }

        @Override
        public Kind getKind() {
            return kind;
        }

        @Override
        public URI toUri() {
            return file.getAbsoluteFile().toURI();
        }

        @Override
        public InputStream openInputStream() throws IOException {
            return new FileInputStream(file);
        }

        @Override
        public OutputStream openOutputStream() throws IOException {
            fileManager.flushCache(this);
            File dir = file.getParentFile();
            if (dir != null && !dir.isDirectory() && !dir.mkdirs() && !dir.isDirectory()) {
                throw new IOException("cannot create the directory " + dir);
            }
            return new FileOutputStream(file);
        }

        @Override
        public Writer openWriter() throws IOException {
            return new OutputStreamWriter(openOutputStream());
        }

        @Override
        public long getLastModified() {
            return file.lastModified();
        }

        @Override
        public boolean delete() {
            return file.delete();
        }

        @Override
        public String toString() {
            return file.getPath();
        }
    }

    /**
     * java-small-1128 (T4241573, t05847): an entry of a jar or zip file on the source or class path, as javac's own
     * file manager reads one through its zip file system (here java.util.zip.ZipFile, the world's since JC6b): its
     * name and URI javac's ZipFileObject's (JAR(ENTRY), jar:file:JAR!/ENTRY), its path the jar's path and the entry below
     * it (for its file name: isNameCompatible). Read only.
     */
    @ClientCodeWrapper.Trusted
    public static final class JarObj extends ArbaceFileObject {
        final File jar;
        final String entry;
        final String binaryName;
        final Kind kind;

        JarObj(BaseFileManager fm, File jar, String entry, Kind kind, String binaryName) {
            super(fm, new File(jar.getAbsoluteFile(), entry).toPath().normalize());
            this.jar = jar;
            this.entry = entry;
            this.binaryName = binaryName;
            this.kind = kind;
        }

        @Override
        protected String binaryName() {
            return binaryName;
        }

        @Override
        protected byte[] content() throws IOException {
            try (java.util.zip.ZipFile z = new java.util.zip.ZipFile(jar)) {
                java.util.zip.ZipEntry e = z.getEntry(entry);
                if (e == null) {
                    throw new java.io.FileNotFoundException(jar + "(" + entry + ")");
                }
                try (InputStream in = z.getInputStream(e)) {
                    return in.readAllBytes();
                }
            }
        }

        @Override
        public String getName() {
            return jar.getPath() + "(" + entry + ")";
        }

        @Override
        public Kind getKind() {
            return kind;
        }

        @Override
        public URI toUri() {
            return URI.create("jar:" + jar.getAbsoluteFile().toURI() + "!/" + entry);
        }

        @Override
        public InputStream openInputStream() throws IOException {
            return new java.io.ByteArrayInputStream(content());
        }

        @Override
        public OutputStream openOutputStream() throws IOException {
            throw new UnsupportedOperationException("a jar's entry is read only: " + this);
        }

        @Override
        public Writer openWriter() throws IOException {
            throw new UnsupportedOperationException("a jar's entry is read only: " + this);
        }

        @Override
        public long getLastModified() {
            try (java.util.zip.ZipFile z = new java.util.zip.ZipFile(jar)) {
                java.util.zip.ZipEntry e = z.getEntry(entry);
                return e == null ? 0L : e.getTime();
            } catch (IOException x) {
                return 0L;
            }
        }

        @Override
        public boolean delete() {
            return false;
        }

        @Override
        public String toString() {
            return getName();
        }
    }

    /** Whether a path entry is a jar or zip file (javac's Locations: an archive by its file's being a regular file). */
    static boolean isArchive(File r) {
        String n = r.getName().toLowerCase(java.util.Locale.ROOT);
        return r.isFile() && (n.endsWith(".jar") || n.endsWith(".zip"));
    }

    /** listDir for a jar's or zip's entries (java-small-1128), in the entries' name order. */
    void listJar(File jar, String pkg, Set<JavaFileObject.Kind> kinds, boolean recurse, List<JavaFileObject> out) {
        String dir = pkg.isEmpty() ? "" : pkg.replace('.', '/') + "/";
        List<String> names = new ArrayList<>();
        try (java.util.zip.ZipFile z = new java.util.zip.ZipFile(jar)) {
            java.util.Enumeration<? extends java.util.zip.ZipEntry> es = z.entries();
            while (es.hasMoreElements()) {
                java.util.zip.ZipEntry e = es.nextElement();
                String n = e.getName();
                if (e.isDirectory() || !n.startsWith(dir)) {
                    continue;
                }
                String rest = n.substring(dir.length());
                if (!recurse && rest.indexOf('/') >= 0) {
                    continue;
                }
                names.add(n);
            }
        } catch (IOException x) {
            return;
        }
        Collections.sort(names);
        for (String n : names) {
            for (JavaFileObject.Kind k : kinds) {
                if (k != JavaFileObject.Kind.OTHER && n.endsWith(k.extension)) {
                    String bn = n.substring(0, n.length() - k.extension.length()).replace('/', '.');
                    out.add(new JarObj(this, jar, n, k, bn));
                    break;
                }
            }
        }
    }

    /** A jar's entry relative, or null (java-small-1128). */
    JarObj findJar(File jar, String relative, JavaFileObject.Kind kind, String binaryName) {
        try (java.util.zip.ZipFile z = new java.util.zip.ZipFile(jar)) {
            java.util.zip.ZipEntry e = z.getEntry(relative);
            return e == null || e.isDirectory() ? null : new JarObj(this, jar, relative, kind, binaryName);
        } catch (IOException x) {
            return null;
        }
    }

    /**
     * A module's location: a system module, a module's patch, a module of the module source path
     * or a module's class output, one or more directories.
     */
    static final class ModuleLoc implements Location {
        final Location outer;
        final String module;
        final List<File> dirs;

        ModuleLoc(Location outer, String module, List<File> dirs) {
            this.outer = outer;
            this.module = module;
            this.dirs = dirs;
        }

        @Override
        public String getName() {
            return outer.getName() + "[" + module + "]";
        }

        @Override
        public boolean isOutputLocation() {
            return outer.isOutputLocation();
        }

        @Override
        public boolean isModuleOrientedLocation() {
            return false;
        }

        @Override
        public String toString() {
            return getName();
        }
    }

    static byte[] bytes(File f) throws IOException {
        try (InputStream in = new FileInputStream(f)) {
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] buf = new byte[65536];
            int n;
            while ((n = in.read(buf)) > 0) {
                out.write(buf, 0, n);
            }
            return out.toByteArray();
        }
    }

    /** Set by the constructor, or by StandardFileManager's setLocation. */
    List<File> sourcePath;
    List<File> classPath;
    File classOutput;
    /**
     * -s and -h (java-javac-1220's second round: javac's file manager's SOURCE_OUTPUT and NATIVE_HEADER_OUTPUT, one
     * directory each, not per module), or null: a generated source then goes where CLASS_OUTPUT's does (sourceOutput),
     * and no header is written (javac's JavaCompiler asks hasLocation).
     */
    File sourceOutputDir;
    File headerOutputDir;
    final Map<String, ModuleLoc> system = new LinkedHashMap<>();
    final Map<String, ModuleLoc> patches = new LinkedHashMap<>();
    final Map<String, ModuleLoc> sourceModules = new LinkedHashMap<>();
    final Map<String, ModuleLoc> outputModules = new LinkedHashMap<>();
    boolean multiModule;
    /**
     * Whether a source file's characters were read (queue 549): javac's JavaCompiler.compile parsed,
     * which javac's API task skips when its preparation already reported an error (Main uses it).
     */
    volatile boolean sourceRead;

    /**
     * sourcePath: the source roots, null when javac is given none (it then looks for sources on
     * the class path, as with javac's own file manager); classPath: the class roots;
     * classOutput: -d, or null.
     */
    public FileManager(List<File> sourcePath, List<File> classPath, File classOutput) {
        super(null);
        this.sourcePath = sourcePath;
        this.classPath = classPath;
        this.classOutput = classOutput;
    }

    /**
     * Every directory of platform holding a module-info.class, a system module, in name order; the
     * platform registered for --release (ReleasePlatforms: its ct.sym, else its own release).
     */
    public void addPlatform(File platform) throws IOException {
        File[] fs = platform.listFiles();
        if (fs == null) {
            throw new IOException("no platform directory " + platform);
        }
        ReleasePlatforms.platform(platform);
        Arrays.sort(fs);
        for (File d : fs) {
            if (new File(d, "module-info.class").isFile() && !system.containsKey(d.getName())) {
                system.put(d.getName(), new ModuleLoc(StandardLocation.SYSTEM_MODULES, d.getName(), List.of(d)));
            }
        }
    }

    /** --patch-module MODULE=DIR[:DIR...] */
    public void addPatch(String module, List<File> dirs) {
        patches.put(module, new ModuleLoc(StandardLocation.PATCH_MODULE_PATH, module, dirs));
    }

    /**
     * --module-source-path, javac's module-pattern form: entries separated by the path
     * separator, each a directory with * standing for a module's name (P/* or P/* /S: each
     * directory M of P is module M, its sources in P/M/S when that is a directory), the modules'
     * directories in the order of the entries.
     */
    public void setModuleSourcePath(String path) throws IOException {
        multiModule = true;
        for (String e : path.split(File.pathSeparator)) {
            int star = e.indexOf('*');
            if (star < 0 || e.indexOf('*', star + 1) >= 0 || (star > 0 && e.charAt(star - 1) != File.separatorChar)
                    || (star + 1 < e.length() && e.charAt(star + 1) != File.separatorChar)) {
                throw new IOException("unsupported --module-source-path entry " + e);
            }
            File parent = new File(star == 0 ? "." : e.substring(0, star));
            String suffix = star + 1 < e.length() ? e.substring(star + 2) : "";
            File[] ms = parent.listFiles();
            if (ms == null) {
                continue;
            }
            Arrays.sort(ms);
            for (File m : ms) {
                File d = suffix.isEmpty() ? m : new File(m, suffix);
                if (d.isDirectory()) {
                    ModuleLoc l = sourceModules.get(m.getName());
                    if (l == null) {
                        l = new ModuleLoc(StandardLocation.MODULE_SOURCE_PATH, m.getName(), new ArrayList<>());
                        sourceModules.put(m.getName(), l);
                    }
                    l.dirs.add(d);
                }
            }
        }
    }

    ModuleLoc outputModule(String module) {
        ModuleLoc l = outputModules.get(module);
        if (l == null && classOutput != null) {
            l = new ModuleLoc(StandardLocation.CLASS_OUTPUT, module, List.of(new File(classOutput, module)));
            outputModules.put(module, l);
        }
        return l;
    }

    /** -s: SOURCE_OUTPUT's directory, or null. */
    public void setSourceOutput(File dir) {
        sourceOutputDir = dir;
    }

    /** -h: NATIVE_HEADER_OUTPUT's directory, or null. */
    public void setHeaderOutput(File dir) {
        headerOutputDir = dir;
    }

    /** The output directory of a location: -d, -s or -h, or a module's directory below -d. */
    File outputDir(Location location) {
        if (location == StandardLocation.CLASS_OUTPUT && classOutput != null && !multiModule) {
            return classOutput;
        }
        if (location == StandardLocation.SOURCE_OUTPUT && sourceOutputDir != null && !multiModule) {
            return sourceOutputDir;
        }
        if (location == StandardLocation.NATIVE_HEADER_OUTPUT && headerOutputDir != null && !multiModule) {
            return headerOutputDir;
        }
        if (location instanceof ModuleLoc m && m.outer == StandardLocation.CLASS_OUTPUT) {
            return m.dirs.get(0);
        }
        return null;
    }

    public Obj source(File f) {
        return new Obj(this, f, JavaFileObject.Kind.SOURCE, null);
    }

    List<File> dirs(Location location) {
        if (location instanceof ModuleLoc m) {
            return m.dirs;
        }
        if (location == StandardLocation.SOURCE_PATH) {
            return sourcePath == null ? List.of() : sourcePath;
        }
        if (location == StandardLocation.CLASS_PATH) {
            return classPath;
        }
        if (location == StandardLocation.CLASS_OUTPUT) {
            return classOutput == null || multiModule ? List.of() : List.of(classOutput);
        }
        if (location == StandardLocation.SOURCE_OUTPUT) {
            return sourceOutputDir == null || multiModule ? List.of() : List.of(sourceOutputDir);
        }
        if (location == StandardLocation.NATIVE_HEADER_OUTPUT) {
            return headerOutputDir == null || multiModule ? List.of() : List.of(headerOutputDir);
        }
        if (location == StandardLocation.PLATFORM_CLASS_PATH) {
            // queue 549: the platform's classes, as javac's default boot class path of a modular
            // image (Locations.BootClassPathLocationHandler: every system module's), which javac
            // reads below -source 9 (java.lang for -source 8)
            List<File> ds = new ArrayList<>();
            for (ModuleLoc m : system.values()) {
                ds.addAll(m.dirs);
            }
            return ds;
        }
        return List.of();
    }

    void listDir(File root, String pkg, Set<JavaFileObject.Kind> kinds, boolean recurse, List<JavaFileObject> out) {
        File dir = pkg.isEmpty() ? root : new File(root, pkg.replace('.', '/'));
        File[] fs = dir.listFiles();
        if (fs == null) {
            return;
        }
        Arrays.sort(fs);
        for (File f : fs) {
            String n = f.getName();
            if (f.isDirectory()) {
                if (recurse) {
                    listDir(root, pkg.isEmpty() ? n : pkg + "." + n, kinds, true, out);
                }
                continue;
            }
            for (JavaFileObject.Kind k : kinds) {
                if (k != JavaFileObject.Kind.OTHER && n.endsWith(k.extension)) {
                    String simple = n.substring(0, n.length() - k.extension.length());
                    out.add(new Obj(this, f, k, pkg.isEmpty() ? simple : pkg + "." + simple));
                    break;
                }
            }
        }
    }

    /**
     * The class loader of a location's directories (JCS51, the user's decision of 2026-11-23): a class's file found
     * below a directory of the location by its binary name, defined from its bytes by ClassLoader.defineClass (the
     * class-file loader, interpreter and verifier of arbace.lang.Bytecode, doc/classes/BYTECODE-SURVEY.md), as javac's
     * own file manager's URLClassLoader defines it: the annotation processors javac's -processor names.
     */
    static final class DirLoader extends ClassLoader {
        private final List<File> roots;

        DirLoader(List<File> roots, ClassLoader parent) {
            super(parent);
            this.roots = roots;
        }

        @Override
        protected Class<?> findClass(String name) throws ClassNotFoundException {
            String rel = name.replace('.', '/') + ".class";
            for (File r : roots) {
                File f = new File(r, rel);
                if (f.isFile()) {
                    byte[] b;
                    try {
                        b = bytes(f);
                    } catch (IOException e) {
                        throw new ClassNotFoundException(name, e);
                    }
                    return defineClass(name, b, 0, b.length);
                }
            }
            throw new ClassNotFoundException(name);
        }
    }

    @Override
    public ClassLoader getClassLoader(Location location) {
        return new DirLoader(dirs(location), ClassLoader.getSystemClassLoader());
    }

    /**
     * java-small-1128 (FileManagerGetServiceLoaderTest, t06334): jdk26u's JavacFileManager.getServiceLoader for a location
     * that is not module-oriented, the service loaded through the location's class loader (the tool world's ServiceLoader
     * finds its providers in the closed world's registry); a module-oriented location's needs a module layer, which the Go
     * build has not (JavaFileManager's default, UnsupportedOperationException). javac's Module.addUses is left out: nothing
     * is encapsulated in the closed world.
     */
    @Override
    public <S> java.util.ServiceLoader<S> getServiceLoader(Location location, Class<S> service) throws IOException {
        java.util.Objects.requireNonNull(location);
        java.util.Objects.requireNonNull(service);
        if (location.isModuleOrientedLocation()) {
            throw new UnsupportedOperationException("a module-oriented location's service loader (no module layers)");
        }
        return java.util.ServiceLoader.load(service, getClassLoader(location));
    }

    @Override
    public Iterable<JavaFileObject> list(Location location, String packageName, Set<JavaFileObject.Kind> kinds, boolean recurse) {
        List<JavaFileObject> out = new ArrayList<>();
        for (File r : dirs(location)) {
            if (isArchive(r)) {
                listJar(r, packageName, kinds, recurse, out);
            } else {
                listDir(r, packageName, kinds, recurse, out);
            }
        }
        return out;
    }

    @Override
    public String inferBinaryName(Location location, JavaFileObject file) {
        return file instanceof Obj o ? o.binaryName : file instanceof JarObj j ? j.binaryName : null;
    }

    @Override
    public boolean isSameFile(FileObject a, FileObject b) {
        if (a instanceof Obj x && b instanceof Obj y) {
            return x.path.equals(y.path);
        }
        if (a instanceof JarObj x && b instanceof JarObj y) {
            return x.jar.getAbsolutePath().equals(y.jar.getAbsolutePath()) && x.entry.equals(y.entry);
        }
        return a == b;
    }

    /**
     * -encoding (queue 549): BaseFileManager's, its charset the decoding of every file object (javac's
     * API hands it to the file manager); the file manager's other options are javac on Arbace's
     * command line's (Main) and the standard file manager's.
     */
    @Override
    public boolean handleOption(String current, Iterator<String> remaining) {
        if (!current.equals("-encoding")) {
            return false;
        }
        if (!remaining.hasNext()) {
            throw new IllegalArgumentException("error: " + current + " requires an argument");
        }
        return handleOption(Option.ENCODING, remaining.next());
    }

    @Override
    public boolean hasLocation(Location location) {
        if (location instanceof ModuleLoc) {
            return true;
        }
        if (location == StandardLocation.SOURCE_PATH) {
            return sourcePath != null;
        }
        if (location == StandardLocation.CLASS_PATH) {
            return true;
        }
        if (location == StandardLocation.CLASS_OUTPUT) {
            return classOutput != null;
        }
        if (location == StandardLocation.SOURCE_OUTPUT) {
            return sourceOutputDir != null;
        }
        if (location == StandardLocation.NATIVE_HEADER_OUTPUT) {
            return headerOutputDir != null;
        }
        if (location == StandardLocation.SYSTEM_MODULES) {
            return !system.isEmpty();
        }
        if (location == StandardLocation.PATCH_MODULE_PATH) {
            return !patches.isEmpty();
        }
        if (location == StandardLocation.MODULE_SOURCE_PATH) {
            return multiModule;
        }
        if (location == StandardLocation.PLATFORM_CLASS_PATH) {
            return !system.isEmpty();
        }
        return false;
    }

    File find(Location location, String relative) {
        for (File r : dirs(location)) {
            File f = new File(r, relative);
            if (f.isFile()) {
                return f;
            }
        }
        return null;
    }

    @Override
    public JavaFileObject getJavaFileForInput(Location location, String className, JavaFileObject.Kind kind) {
        String rel = className.replace('.', '/') + kind.extension;
        // java-small-1128: the location's entries in order, a jar's among them
        for (File r : dirs(location)) {
            if (isArchive(r)) {
                JarObj j = findJar(r, rel, kind, className);
                if (j != null) {
                    return j;
                }
            } else {
                File f = new File(r, rel);
                if (f.isFile()) {
                    return new Obj(this, f, kind, className);
                }
            }
        }
        return null;
    }

    /**
     * A class file without -d (F6, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F6"): where
     * javac's JavacFileManager.getFileForOutput puts it, beside its source file (the sibling, a
     * file of this file manager), else in the current directory, by its simple name.
     */
    static File besideSibling(String className, JavaFileObject.Kind kind, FileObject sibling) {
        String base = className.substring(className.lastIndexOf('.') + 1) + kind.extension;
        if (sibling instanceof Obj o) {
            return new File(o.file.getAbsoluteFile().getParentFile(), base);
        }
        return new File(base);
    }

    @Override
    public JavaFileObject getJavaFileForOutput(Location location, String className, JavaFileObject.Kind kind, FileObject sibling) throws IOException {
        File dir = outputDir(sourceOutput(location));
        if (dir == null && location == StandardLocation.SOURCE_OUTPUT && !multiModule) {
            dir = new File(".");
        }
        if (dir == null && location == StandardLocation.CLASS_OUTPUT && !multiModule) {
            return new Obj(this, besideSibling(className, kind, sibling), kind, null);
        }
        if (dir == null) {
            throw new IOException("no output location " + location + " for " + className);
        }
        return new Obj(this, new File(dir, className.replace('.', '/') + kind.extension), kind, null);
    }

    /**
     * The location whose directory an output goes to: SOURCE_OUTPUT's without -s is CLASS_OUTPUT's, else the
     * current directory, as javac's own JavacFileManager.getFileForOutput puts a generated source (an annotation
     * processor's Filer: JCS51); with -s its own directory.
     */
    Location sourceOutput(Location location) {
        return location == StandardLocation.SOURCE_OUTPUT && sourceOutputDir == null ? StandardLocation.CLASS_OUTPUT : location;
    }

    static String relative(String packageName, String relativeName) {
        return packageName.isEmpty() ? relativeName : packageName.replace('.', '/') + "/" + relativeName;
    }

    @Override
    public FileObject getFileForInput(Location location, String packageName, String relativeName) {
        File f = find(location, relative(packageName, relativeName));
        return f == null ? null : new Obj(this, f, JavaFileObject.Kind.OTHER, null);
    }

    @Override
    public FileObject getFileForOutput(Location location, String packageName, String relativeName, FileObject sibling) throws IOException {
        File dir = outputDir(sourceOutput(location));
        if (dir == null && (location == StandardLocation.CLASS_OUTPUT || location == StandardLocation.SOURCE_OUTPUT) && !multiModule) {
            // F6: without -d, javac's JavacFileManager resolves it against the current directory
            dir = new File(".");
        }
        if (dir == null) {
            throw new IOException("no output location " + location + " for " + relativeName);
        }
        return new Obj(this, new File(dir, relative(packageName, relativeName)), JavaFileObject.Kind.OTHER, null);
    }

    @Override
    public void flush() {
    }

    @Override
    public void close() {
    }

    @Override
    public int isSupportedOption(String option) {
        return option.equals("-encoding") ? 1 : -1;
    }

    @Override
    public Location getLocationForModule(Location location, String moduleName) {
        if (location == StandardLocation.SYSTEM_MODULES) {
            return system.get(moduleName);
        }
        if (location == StandardLocation.PATCH_MODULE_PATH) {
            return patches.get(moduleName);
        }
        if (location == StandardLocation.MODULE_SOURCE_PATH) {
            return sourceModules.get(moduleName);
        }
        if (location == StandardLocation.CLASS_OUTPUT && multiModule) {
            return outputModule(moduleName);
        }
        return null;
    }

    @Override
    public Location getLocationForModule(Location location, JavaFileObject fo) {
        Map<String, ModuleLoc> ms = location == StandardLocation.PATCH_MODULE_PATH ? patches
                : location == StandardLocation.MODULE_SOURCE_PATH ? sourceModules
                : location == StandardLocation.CLASS_OUTPUT && multiModule ? outputModules : null;
        if (ms != null) {
            for (ModuleLoc m : ms.values()) {
                if (contains(m, fo)) {
                    return m;
                }
            }
        }
        return null;
    }

    @Override
    public String inferModuleName(Location location) {
        return location instanceof ModuleLoc m ? m.module : null;
    }

    @Override
    public Iterable<Set<Location>> listLocationsForModules(Location location) {
        Map<String, ModuleLoc> ms = location == StandardLocation.SYSTEM_MODULES ? system
                : location == StandardLocation.PATCH_MODULE_PATH ? patches
                : location == StandardLocation.MODULE_SOURCE_PATH ? sourceModules : null;
        if (ms == null || ms.isEmpty()) {
            return Collections.emptyList();
        }
        return Collections.singletonList(new LinkedHashSet<Location>(ms.values()));
    }

    @Override
    public boolean contains(Location location, FileObject fo) {
        if (!(fo instanceof Obj o)) {
            return false;
        }
        for (File r : dirs(location)) {
            String p = r.getAbsolutePath();
            if (o.path.startsWith(p.endsWith(File.separator) ? p : p + File.separator)) {
                return true;
            }
        }
        return false;
    }
}
