// Each class of the running JDK, a line NAME SUPER i|c (the superclass or -, interface or class), for tools/jdkcuts/cuts.ae.
// Run on java 26, on the main host: java tools/jdkcuts/Supers.java > OUT
// Copyright (c) the Arbace authors; Eclipse Public License 1.0.
import java.lang.classfile.ClassFile;
import java.net.URI;
import java.nio.file.FileSystems;
import java.nio.file.Files;
import java.nio.file.Path;

public class Supers {
    public static void main(String[] args) throws Exception {
        try (var s = Files.walk(FileSystems.getFileSystem(URI.create("jrt:/")).getPath("/modules"))) {
            for (Path p : (Iterable<Path>) s.filter(x -> x.toString().endsWith(".class") && !x.endsWith("module-info.class")).sorted()::iterator) {
                var m = ClassFile.of().parse(Files.readAllBytes(p));
                System.out.println(m.thisClass().asInternalName() + " " + m.superclass().map(c -> c.asInternalName()).orElse("-")
                    + ((m.flags().flagsMask() & 0x200) != 0 ? " i" : " c"));
            }
        }
    }
}
