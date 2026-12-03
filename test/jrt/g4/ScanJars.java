// A29 of the Ghidra case study's G4 plan (doc/go/JRT-NOTES.md, "As built: G4's A29"): a class-path scanner over real jars
// on disk, as Ghidra's ClassSearcher is one (ClassJar.scanJar: new JarFile(file), entries(), each name matched) and as
// log4j's, Reflections' and classgraph's are: the entries of a jar written by the program itself (ZipOutputStream,
// JarOutputStream) and of a real jar made by the JDK's tools (-Djrt.real.jar=PATH, its entry names given by `unzip -Z1`
// as -Djrt.real.names=FILE, every entry read and its CRC-32 checked against the central directory), the manifest, the
// jar: URL's connection, a directory walk and java.class.path's split. Prints "ok" and exits 0 when every check holds.
package jrtg4;

import java.io.*;
import java.net.*;
import java.nio.file.*;
import java.util.*;
import java.util.jar.*;
import java.util.stream.*;
import java.util.zip.*;

public class ScanJars {
    static int fails;

    static void check(boolean ok, String what) {
        if (!ok) {
            fails++;
            System.out.println("FAIL: " + what);
        }
    }

    static byte[] readAll(InputStream in) throws IOException {
        try (in) {
            return in.readAllBytes();
        }
    }

    public static void main(String[] args) throws Exception {
        Path dir = Files.createTempDirectory("scanjars");
        File jar = new File(dir.toFile(), "plugins.jar");
        // a jar as a build tool writes one: manifest first, directories, classes (compressed) and a stored resource
        Manifest mf = new Manifest();
        mf.getMainAttributes().put(Attributes.Name.MANIFEST_VERSION, "1.0");
        mf.getMainAttributes().put(Attributes.Name.MAIN_CLASS, "p.Main");
        mf.getMainAttributes().putValue("Implementation-Title", "scan-fixture");
        byte[] big = new byte[70000];
        for (int i = 0; i < big.length; i++) big[i] = (byte) ((i * 31) ^ (i >> 7));
        try (JarOutputStream out = new JarOutputStream(new FileOutputStream(jar), mf)) {
            out.putNextEntry(new JarEntry("p/"));
            out.closeEntry();
            out.putNextEntry(new JarEntry("p/FooPlugin.class"));
            out.write(new byte[] {(byte) 0xCA, (byte) 0xFE, (byte) 0xBA, (byte) 0xBE, 0, 0, 0, 69});
            out.closeEntry();
            out.putNextEntry(new JarEntry("p/sub/BarAnalyzer.class"));
            out.write(big);
            out.closeEntry();
            out.putNextEntry(new JarEntry("p/sub/Inner$1.class"));
            out.write(new byte[] {1, 2, 3});
            out.closeEntry();
            ZipEntry stored = new ZipEntry("META-INF/data/ExtensionPoint.manifest");
            byte[] text = "# extension points\nPlugin\nAnalyzer\n".getBytes("UTF-8");
            stored.setMethod(ZipEntry.STORED);
            stored.setSize(text.length);
            stored.setCompressedSize(text.length);
            CRC32 c = new CRC32();
            c.update(text);
            stored.setCrc(c.getValue());
            out.putNextEntry(stored);
            out.write(text);
            out.closeEntry();
        }

        // ClassJar.scanJar: JarFile(File), getName, entries()
        List<String> classes = new ArrayList<>();
        List<String> all = new ArrayList<>();
        try (JarFile jf = new JarFile(jar)) {
            check(jf.getName().equals(jar.getPath()), "getName " + jf.getName());
            check(jf.size() == 6, "size " + jf.size());
            Enumeration<JarEntry> es = jf.entries();
            while (es.hasMoreElements()) {
                JarEntry e = es.nextElement();
                all.add(e.getName());
                String n = e.getName();
                if (n.endsWith(".class")) classes.add(n.substring(0, n.indexOf(".class")).replace('/', '.'));
            }
            check(all.equals(List.of("META-INF/MANIFEST.MF", "p/", "p/FooPlugin.class", "p/sub/BarAnalyzer.class",
                    "p/sub/Inner$1.class", "META-INF/data/ExtensionPoint.manifest")), "entries in order: " + all);
            // JarOutputStream puts META-INF/ first only when it writes the manifest: here the manifest entry is the first
            check(classes.equals(List.of("p.FooPlugin", "p.sub.BarAnalyzer", "p.sub.Inner$1")), "class names " + classes);
            check(jf.stream().map(ZipEntry::getName).collect(Collectors.toList()).equals(all), "stream() order");
            check(jf.getEntry("p/") != null && jf.getEntry("p/").isDirectory(), "directory entry");
            check(jf.getEntry("p") != null, "getEntry of a directory without its slash");
            check(jf.getJarEntry("p/FooPlugin.class").getSize() == 8, "size of a class");
            check(jf.getEntry("absent.class") == null, "absent entry");
            JarEntry big1 = jf.getJarEntry("p/sub/BarAnalyzer.class");
            check(big1.getMethod() == ZipEntry.DEFLATED && big1.getSize() == 70000 && big1.getCompressedSize() < 70000,
                    "deflated entry: " + big1.getMethod() + " " + big1.getSize() + " " + big1.getCompressedSize());
            check(Arrays.equals(readAll(jf.getInputStream(big1)), big), "inflated bytes of a 70,000-byte entry");
            JarEntry st = jf.getJarEntry("META-INF/data/ExtensionPoint.manifest");
            check(st.getMethod() == ZipEntry.STORED, "stored entry");
            check(new String(readAll(jf.getInputStream(st)), "UTF-8").equals("# extension points\nPlugin\nAnalyzer\n"),
                    "stored entry's text");
            Manifest m = jf.getManifest();
            check(m != null && "p.Main".equals(m.getMainAttributes().getValue("Main-Class"))
                    && "scan-fixture".equals(m.getMainAttributes().getValue("Implementation-Title")), "the manifest");
            check(jf.getEntry("META-INF/MANIFEST.MF") != null, "the manifest's own entry");
        }
        // the jar's class names as a scanner collects them from the java.class.path-style path list
        String cp = jar.getPath() + File.pathSeparator + new File(dir.toFile(), "absent.jar").getPath()
                + File.pathSeparator + dir.toString();
        String[] elems = cp.split(File.pathSeparator);
        check(elems.length == 3, "class path split");
        int jars = 0, absent = 0, dirs = 0;
        for (String el : elems) {
            File f = new File(el);
            if (f.isDirectory()) dirs++;
            else if (f.isFile() && el.endsWith(".jar")) jars++;
            else absent++;
        }
        check(jars == 1 && absent == 1 && dirs == 1, "classification of the class path: " + jars + absent + dirs);

        // the control: an absent jar lists nothing, the JDK's own exception
        try {
            new JarFile(new File(dir.toFile(), "absent.jar")).close();
            check(false, "an absent jar opened");
        } catch (NoSuchFileException | FileNotFoundException e) {
            // NoSuchFileException from ZipFile on the JDK
            check(e instanceof NoSuchFileException, "absent jar's exception " + e.getClass().getName());
        }
        // a file that is not a zip
        File junk = new File(dir.toFile(), "junk.jar");
        Files.write(junk.toPath(), "not a zip file at all".getBytes("UTF-8"));
        try {
            new JarFile(junk).close();
            check(false, "a non-zip opened");
        } catch (ZipException e) {
            check(e.getMessage().contains("zip END header not found"), "non-zip's message: " + e.getMessage());
        }

        // a ZipFile over the same file, its entries as a stream and the comment
        try (ZipFile zf = new ZipFile(jar)) {
            check(zf.stream().count() == 6, "ZipFile stream");
            check(zf.getComment() == null, "no comment");
        }

        // the jar: URL: JarURLConnection over a file on disk
        String base = "jar:" + jar.toURI().toURL() + "!/";
        URL u = new URL(base + "p/sub/BarAnalyzer.class");
        check(u.getProtocol().equals("jar"), "protocol");
        URLConnection uc = u.openConnection();
        check(uc instanceof JarURLConnection, "JarURLConnection: " + uc.getClass().getName());
        JarURLConnection ju = (JarURLConnection) uc;
        check(ju.getEntryName().equals("p/sub/BarAnalyzer.class"), "entry name");
        check(ju.getJarFileURL().toString().equals(jar.toURI().toURL().toString()), "jar file URL " + ju.getJarFileURL());
        check(ju.getContentLength() == 70000, "content length " + ju.getContentLength());
        check(Arrays.equals(readAll(ju.getInputStream()), big), "bytes over the jar: URL");
        check(ju.getJarEntry().getName().equals("p/sub/BarAnalyzer.class"), "getJarEntry");
        check("p.Main".equals(ju.getMainAttributes().getValue("Main-Class")), "getMainAttributes");
        // the jar's directory as a URL: the connection's jar file lists the package's classes, as a package scan does
        JarURLConnection pj = (JarURLConnection) new URL(base + "p/").openConnection();
        try (JarFile jf = pj.getJarFile()) {
            check(jf.stream().filter(e -> e.getName().startsWith("p/") && e.getName().endsWith(".class")).count() == 3,
                    "a package scan through the jar: URL");
        }
        try {
            readAll(new URL(base + "p/Absent.class").openStream());
            check(false, "an absent entry opened");
        } catch (FileNotFoundException e) {
            // jdk26u restricts the names in this message by default (jdk.internal.util.Exceptions): only its start is stable
            check(e.getMessage().startsWith("JAR entry"), "absent entry's message: " + e.getMessage());
        }
        // the whole-jar URL
        JarURLConnection wj = (JarURLConnection) new URL(base).openConnection();
        check(wj.getEntryName() == null, "whole jar URL has no entry");

        // a directory walk, as ClassDir does one
        Path root = Files.createDirectories(dir.resolve("classes/p/sub"));
        Files.write(root.resolve("Baz.class"), new byte[] {1});
        Files.write(root.resolve("notes.txt"), new byte[] {2});
        Files.write(dir.resolve("classes/p/Top.class"), new byte[] {3});
        List<String> walked = new ArrayList<>();
        try (Stream<Path> w = Files.walk(dir.resolve("classes"))) {
            w.filter(Files::isRegularFile).forEach(p -> walked.add(dir.resolve("classes").relativize(p).toString()));
        }
        Collections.sort(walked);
        check(walked.equals(List.of("p/Top.class", "p/sub/Baz.class", "p/sub/notes.txt")), "walk " + walked);
        List<String> listed = new ArrayList<>();
        File[] kids = new File(dir.toFile(), "classes/p").listFiles();
        for (File k : kids) listed.add(k.getName() + (k.isDirectory() ? "/" : ""));
        Collections.sort(listed);
        check(listed.equals(List.of("Top.class", "sub/")), "listFiles " + listed);

        // a real jar from the JDK's tools
        String real = System.getProperty("jrt.real.jar");
        if (real != null) {
            List<String> expect = Files.readAllLines(Paths.get(System.getProperty("jrt.real.names")));
            try (JarFile jf = new JarFile(real)) {
                List<String> got = new ArrayList<>();
                long bytes = 0;
                for (Enumeration<JarEntry> es = jf.entries(); es.hasMoreElements(); ) {
                    JarEntry e = es.nextElement();
                    got.add(e.getName());
                    if (!e.isDirectory()) {
                        CRC32 crc = new CRC32();
                        byte[] b = readAll(jf.getInputStream(e));
                        crc.update(b);
                        bytes += b.length;
                        check(crc.getValue() == e.getCrc(), "CRC of " + e.getName());
                        check(e.getSize() < 0 || b.length == e.getSize(), "size of " + e.getName());
                    }
                }
                check(got.equals(expect), "the real jar's " + got.size() + " entries against unzip's " + expect.size());
                check(jf.getManifest() != null, "the real jar's manifest");
                System.out.println("real jar: " + got.size() + " entries, " + bytes + " bytes");
            }
            // one entry as a jar: URL on a real jar
            String first = expect.stream().filter(n -> n.endsWith(".class")).findFirst().get();
            URL ru = new URL("jar:" + new File(real).toURI().toURL() + "!/" + first);
            byte[] cls = readAll(ru.openStream());
            check(cls.length > 4 && (cls[0] & 0xFF) == 0xCA && (cls[1] & 0xFF) == 0xFE, "class bytes over the jar: URL");
        }
        System.out.println(fails == 0 ? "ok" : "FAILED " + fails);
        System.exit(fails == 0 ? 0 : 1);
    }
}
