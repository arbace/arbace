/*
 * @test
 * @summary JLS 7.7, java.lang.module.ModuleFinder, Configuration, ModuleLayer.defineModules (JB3, doc/go/JAVA-BASE.md,
 *          "As built: JB3"): the system modules, a module path of a directory (an automatic module's jar, an exploded
 *          module), configurations resolved against the boot layer's and against none (ResolutionException's
 *          message), service binding, and a layer of the configuration's modules
 */
import java.io.*;
import java.lang.module.*;
import java.lang.module.ModuleDescriptor.*;
import java.nio.file.*;
import java.util.*;
import java.util.jar.*;
import java.util.stream.*;

public class ModuleFinders {
    static void jar(Path file, String... entries) throws IOException {
        try (JarOutputStream out = new JarOutputStream(Files.newOutputStream(file))) {
            for (String e : entries) {
                out.putNextEntry(new JarEntry(e));
                out.write(e.endsWith("/services/q.Service") ? "q.impl.ServiceImpl\n".getBytes() : new byte[] {1, 2, 3});
                out.closeEntry();
            }
        }
    }

    public static void main(String[] args) throws Exception {
        ModuleFinder system = ModuleFinder.ofSystem();
        Set<String> names = system.findAll().stream().map(r -> r.descriptor().name()).collect(Collectors.toCollection(TreeSet::new));
        System.out.println("system: " + names.size() + " modules, java.base " + names.contains("java.base")
                           + ", jdk.zipfs " + names.contains("jdk.zipfs") + ", find no.such " + system.find("no.such").isPresent());
        System.out.println("same reference twice " + (system.find("java.base").get() == system.find("java.base").get()));
        System.out.println("java.base's reference: " + system.find("java.base").get());

        // a module path: a directory with an automatic module's jar and an exploded module (java.sql's module-info)
        Path dir = Files.createDirectories(Path.of("mods"));
        jar(dir.resolve("foo-bar-1.2.3.jar"), "p/A.class", "p/q/B.class", "META-INF/services/q.Service", "q/impl/ServiceImpl.class", "res/x.txt");
        jar(dir.resolve("baz.jar"), "z/Z.class");
        Path exploded = Files.createDirectories(dir.resolve("sqlcopy"));
        try (ModuleReader r = system.find("java.sql").get().open()) {
            Files.write(exploded.resolve("module-info.class"), r.open("module-info.class").orElseThrow().readAllBytes());
        }
        for (String p : system.find("java.sql").get().descriptor().packages())
            Files.createDirectories(exploded.resolve(p.replace('.', '/')));
        ModuleFinder path = ModuleFinder.of(dir);
        System.out.println("path: " + path.findAll().stream().map(r -> r.descriptor().name()).sorted().toList());
        ModuleDescriptor foo = path.find("foo.bar").orElseThrow().descriptor();
        System.out.println("foo.bar: automatic " + foo.isAutomatic() + ", version " + foo.version().orElseThrow()
                           + ", packages " + new TreeSet<>(foo.packages()) + ", requires " + foo.requires()
                           + ", provides " + foo.provides());
        System.out.println("baz: " + path.find("baz").get().descriptor().toNameAndVersion());
        System.out.println("exploded java.sql equals the system's " + path.find("java.sql").get().descriptor().equals(system.find("java.sql").get().descriptor()));
        try (ModuleReader r = path.find("foo.bar").get().open()) {
            System.out.println("foo.bar's resources: " + r.list().sorted().toList());
            System.out.println("  res/x.txt " + r.open("res/x.txt").orElseThrow().readAllBytes().length + " bytes, no/such "
                               + r.find("no/such").isPresent());
        }
        System.out.println("compose: " + ModuleFinder.compose(ModuleFinder.of(), path).find("baz").isPresent()
                           + ", of() finds " + ModuleFinder.of().findAll().size());

        // resolution against nothing: java.base is missing
        try {
            Configuration.resolve(path, List.of(Configuration.empty()), ModuleFinder.of(), Set.of("baz"));
        } catch (FindException e) {
            System.out.println("FindException: " + e.getMessage());
        }
        // two automatic modules with the same package: ResolutionException
        Path dir2 = Files.createDirectories(Path.of("mods2"));
        jar(dir2.resolve("dup.jar"), "p/C.class");
        try {
            ModuleLayer.boot().configuration().resolve(ModuleFinder.of(dir, dir2), ModuleFinder.of(), Set.of("foo.bar", "dup"));
            System.out.println("split package: resolved");
        } catch (ResolutionException e) {
            String msg = e.getMessage();
            System.out.println("ResolutionException: names p " + msg.contains("package p ") + ", names both "
                               + (msg.contains("foo.bar") && msg.contains("dup")));
        }
        try {
            Configuration.empty().resolve(ModuleFinder.of(), ModuleFinder.of(), Set.of("no.such"));
        } catch (FindException e) {
            System.out.println("FindException: " + e.getMessage());
        }

        // resolution against the boot layer's configuration
        ModuleLayer boot = ModuleLayer.boot();
        Configuration cf = boot.configuration().resolve(path, ModuleFinder.of(), Set.of("foo.bar"));
        ResolvedModule rm = cf.findModule("foo.bar").orElseThrow();
        System.out.println("resolved: " + cf.modules().stream().map(ResolvedModule::name).sorted().toList()
                           + ", foo.bar reads java.base " + rm.reads().stream().anyMatch(x -> x.name().equals("java.base"))
                           + ", reads baz " + rm.reads().stream().anyMatch(x -> x.name().equals("baz"))
                           + ", parents " + cf.parents().size() + ", findModule java.base in parents " + cf.findModule("java.base").isPresent());
        Configuration bound = boot.configuration().resolveAndBind(path, ModuleFinder.of(), Set.of("baz"));
        System.out.println("bound: " + bound.modules().stream().map(ResolvedModule::name).sorted().toList());

        // a layer of the configuration
        ModuleLayer layer = boot.defineModulesWithOneLoader(cf, ClassLoader.getSystemClassLoader());
        Module m = layer.findModule("foo.bar").orElseThrow();
        System.out.println("layer: " + layer.modules().stream().map(Module::getName).sorted().toList()
                           + ", parents boot " + (layer.parents().get(0) == boot) + ", module's layer " + (m.getLayer() == layer)
                           + ", descriptor " + (m.getDescriptor() == foo || m.getDescriptor().equals(foo))
                           + ", named " + m.isNamed() + ", java.base found through it " + (layer.findModule("java.base").get() == Object.class.getModule()));
        System.out.println("  automatic: exports p " + m.isExported("p") + ", opens p.q " + m.isOpen("p.q") + ", reads the unnamed "
                           + m.canRead(ModuleFinders.class.getModule()) + ", reads java.base " + m.canRead(Object.class.getModule())
                           + ", loader is the system's " + (m.getClassLoader() == ClassLoader.getSystemClassLoader())
                           + ", one loader " + (layer.findLoader("foo.bar") == layer.findLoader("baz")));
        ModuleLayer many = boot.defineModulesWithManyLoaders(boot.configuration().resolve(path, ModuleFinder.of(), Set.of("baz")),
                                                             ClassLoader.getSystemClassLoader());
        System.out.println("many: " + many.modules().stream().map(Module::getName).sorted().toList());
        try {
            ModuleLayer.empty().defineModules(cf, n -> null);
        } catch (IllegalArgumentException e) {
            System.out.println("defineModules: IllegalArgumentException: " + e.getMessage());
        }
        try {
            boot.defineModules(cf, n -> null);
        } catch (LayerInstantiationException e) {
            System.out.println("defineModules: LayerInstantiationException");
        } catch (IllegalArgumentException e) {
            System.out.println("defineModules to the boot loader: IllegalArgumentException");
        }
    }
}
