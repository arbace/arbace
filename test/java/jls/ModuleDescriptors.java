/*
 * @test
 * @summary JLS 7.7, java.lang.module.ModuleDescriptor (JB3, doc/go/JAVA-BASE.md, "As built: JB3"): descriptors read
 *          from module-info classes (a system module's, a stream's, a corrupt one's), made by the builder (normal,
 *          open and automatic modules, their toString, compareTo, equals and the builder's checks), and versions
 *          (Version.parse, its toString and its order)
 */
import java.io.*;
import java.lang.module.*;
import java.lang.module.ModuleDescriptor.*;
import java.nio.ByteBuffer;
import java.util.*;
import java.util.stream.*;

public class ModuleDescriptors {
    static String requires(ModuleDescriptor d) {
        return d.requires().stream().map(Requires::toString).sorted().collect(Collectors.joining(", "));
    }

    static void attempt(String what, Runnable r) {
        try {
            r.run();
            System.out.println(what + ": no exception");
        } catch (RuntimeException e) {
            System.out.println(what + ": " + e.getClass().getSimpleName() + ": " + e.getMessage());
        }
    }

    public static void main(String[] args) throws Exception {
        // a system module's module-info.class, read
        ModuleReference ref = ModuleFinder.ofSystem().find("java.sql").orElseThrow();
        System.out.println("location " + ref.location().orElseThrow());
        byte[] bytes;
        try (ModuleReader reader = ref.open()) {
            bytes = reader.open("module-info.class").orElseThrow().readAllBytes();
            System.out.println("find " + reader.find("module-info.class").orElseThrow() + ", no such resource "
                               + reader.find("no/such/Resource.txt").isPresent());
        }
        ModuleDescriptor d = ModuleDescriptor.read(ByteBuffer.wrap(bytes));
        System.out.println("read: " + d.name() + ", equals the finder's " + d.equals(ref.descriptor())
                           + ", hashCode equal " + (d.hashCode() == ref.descriptor().hashCode()));
        System.out.println("  requires " + requires(d));
        System.out.println("  exports " + new TreeSet<>(d.exports().stream().map(Exports::toString).toList()));
        System.out.println("  uses " + new TreeSet<>(d.uses()) + ", packages " + new TreeSet<>(d.packages()));
        System.out.println("  version " + d.version().map(v -> "present").orElse("none") + ", toNameAndVersion has @ "
                           + d.toNameAndVersion().startsWith("java.sql@"));
        ModuleDescriptor fromStream = ModuleDescriptor.read(new ByteArrayInputStream(bytes), () -> d.packages());
        System.out.println("read from a stream: equals " + fromStream.equals(d));

        // a corrupt one
        byte[] bad = bytes.clone();
        bad[0] = 0;
        try {
            ModuleDescriptor.read(ByteBuffer.wrap(bad));
        } catch (InvalidModuleDescriptorException e) {
            System.out.println("corrupt: " + e.getMessage());
        }
        byte[] cut = Arrays.copyOf(bytes, 20);
        try {
            ModuleDescriptor.read(ByteBuffer.wrap(cut));
        } catch (InvalidModuleDescriptorException e) {
            System.out.println("truncated: InvalidModuleDescriptorException");
        }

        // the builder
        ModuleDescriptor m = ModuleDescriptor.newModule("com.example.app")
                .requires(Set.of(Requires.Modifier.TRANSITIVE), "java.sql")
                .exports("com.example.api")
                .opens("com.example.impl")
                .uses("com.example.spi.Plugin")
                .provides("com.example.spi.Plugin", List.of("com.example.impl.PluginImpl"))
                .packages(Set.of("com.example.internal"))
                .version("1.2.3")
                .mainClass("com.example.impl.Main")
                .build();
        System.out.println("built: " + m.name() + " " + m.version().orElseThrow() + " main " + m.mainClass().orElseThrow());
        System.out.println("  requires " + requires(m));
        System.out.println("  packages " + new TreeSet<>(m.packages()));
        System.out.println("  exports " + m.exports() + " opens " + m.opens() + " uses " + m.uses() + " provides " + m.provides());
        System.out.println("  toNameAndVersion " + m.toNameAndVersion() + ", modifiers " + m.modifiers());
        ModuleDescriptor open = ModuleDescriptor.newOpenModule("o").requires("java.base").build();
        System.out.println("open: " + open + ", isOpen " + open.isOpen() + ", modifiers " + open.modifiers());
        ModuleDescriptor auto = ModuleDescriptor.newAutomaticModule("a.b").packages(Set.of("a.b.c")).version("2").build();
        System.out.println("automatic: " + auto + ", isAutomatic " + auto.isAutomatic());
        ModuleDescriptor small = ModuleDescriptor.newModule("s").exports("s.p").build();
        System.out.println("toString: " + small);
        ModuleDescriptor small2 = ModuleDescriptor.newModule("s").exports("s.p").build();
        System.out.println("equals " + small.equals(small2) + ", compareTo " + Integer.signum(small.compareTo(small2))
                           + ", against o " + Integer.signum(small.compareTo(open)) + ", o against s " + Integer.signum(open.compareTo(small)));
        attempt("requires itself", () -> ModuleDescriptor.newModule("x").requires("x"));
        attempt("exports twice", () -> ModuleDescriptor.newModule("x").exports("p").exports("p"));
        attempt("a bad name", () -> ModuleDescriptor.newModule("1x"));
        attempt("opens in an open module", () -> ModuleDescriptor.newOpenModule("x").opens("p"));
        attempt("exports to itself", () -> ModuleDescriptor.newModule("x").exports("p", Set.of("x")).build());
        attempt("provides nothing", () -> ModuleDescriptor.newModule("x").provides("p.S", List.of()));
        attempt("main class in no package", () -> ModuleDescriptor.newModule("x").mainClass("Main"));

        // versions
        List<String> vs = List.of("1.10", "1.2", "1.2.0", "1", "1.2-ea", "1.2+5", "1.2-ea+5", "9.0.1", "10");
        System.out.println("versions sorted: " + vs.stream().map(Version::parse).sorted().map(Version::toString).toList());
        Version v = Version.parse("17.0.2-ea+11");
        System.out.println("parse: " + v + ", equals " + v.equals(Version.parse("17.0.2-ea+11"))
                           + ", hashCode equal " + (v.hashCode() == Version.parse("17.0.2-ea+11").hashCode())
                           + ", compareTo 17.0.2 " + Integer.signum(v.compareTo(Version.parse("17.0.2"))));
        attempt("an empty version", () -> Version.parse(""));
        attempt("a version with a bad start", () -> Version.parse("x1"));
        attempt("a null version", () -> Version.parse(null));
        Requires r = m.requires().stream().filter(q -> q.name().equals("java.sql")).findFirst().orElseThrow();
        System.out.println("requires java.sql: " + r + ", modifiers " + r.modifiers() + ", compiled version " + r.compiledVersion());
    }
}
