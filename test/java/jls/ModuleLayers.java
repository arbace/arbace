/*
 * @test
 * @summary JLS 7.7, java.lang.ModuleLayer, java.lang.Module (JB3, doc/go/JAVA-BASE.md, "As built: JB3"): the boot
 *          layer of a program on the class path (its modules, their descriptors: names, requires, exports, packages;
 *          its parent, configuration and loaders), Class.getModule's modules as the boot layer's, the unnamed module,
 *          and Module's isExported, isOpen, canRead, getPackages by their descriptors
 */
import java.lang.module.*;
import java.lang.module.ModuleDescriptor.*;
import java.util.*;
import java.util.stream.*;

public class ModuleLayers {
    static String requires(ModuleDescriptor d) {
        return d.requires().stream()
                .map(r -> r.name() + new TreeSet<>(r.modifiers().stream().map(Enum::name).toList()))
                .sorted().collect(Collectors.joining(" "));
    }

    static String exports(ModuleDescriptor d) {
        return d.exports().stream()
                .map(e -> e.source() + (e.isQualified() ? " to " + new TreeSet<>(e.targets()) : ""))
                .sorted().collect(Collectors.joining("; "));
    }

    static void describe(ModuleLayer boot, String name) {
        Module m = boot.findModule(name).orElseThrow();
        ModuleDescriptor d = m.getDescriptor();
        System.out.println("module " + d.name() + ": open " + d.isOpen() + ", automatic " + d.isAutomatic()
                           + ", layer is boot " + (m.getLayer() == boot) + ", same descriptor in the configuration "
                           + d.equals(boot.configuration().findModule(name).orElseThrow().reference().descriptor()));
        System.out.println("  requires " + requires(d));
        System.out.println("  exports " + d.exports().size() + ", unqualified "
                           + d.exports().stream().filter(e -> !e.isQualified()).count()
                           + ", opens " + d.opens().size() + ", packages " + d.packages().size()
                           + ", uses " + d.uses().size() + ", provides " + d.provides().size());
        System.out.println("  getPackages equals the descriptor's " + m.getPackages().equals(d.packages()));
        if (d.exports().size() < 12)
            System.out.println("  " + exports(d));
        System.out.println("  version present " + d.version().isPresent() + ", rawVersion present "
                           + d.rawVersion().isPresent() + ", main class " + d.mainClass());
    }

    public static void main(String[] args) throws Exception {
        ModuleLayer boot = ModuleLayer.boot();
        System.out.println("boot: " + (boot != null) + ", same again " + (ModuleLayer.boot() == boot));
        System.out.println("parents: " + boot.parents().size() + ", the empty layer " + (boot.parents().get(0) == ModuleLayer.empty()));
        System.out.println("empty: " + ModuleLayer.empty().modules().size() + " modules, "
                           + ModuleLayer.empty().parents().size() + " parents, configuration empty "
                           + (ModuleLayer.empty().configuration() == Configuration.empty()));
        System.out.println("modules " + boot.modules().size() + ", configuration's " + boot.configuration().modules().size()
                           + ", its parents " + boot.configuration().parents().size());
        System.out.println("java.base: " + boot.findModule("java.base").isPresent()
                           + ", Object's module " + (boot.findModule("java.base").get() == Object.class.getModule())
                           + ", no.such " + boot.findModule("no.such").isPresent());
        System.out.println("java.sql: Connection's module " + (boot.findModule("java.sql").get() == java.sql.Connection.class.getModule()));
        System.out.println("names: " + Stream.of("java.base", "java.sql", "java.xml", "java.logging", "java.naming",
                                                 "jdk.zipfs", "jdk.httpserver", "jdk.compiler", "java.se", "jdk.incubator.vector")
                .map(n -> n + "=" + boot.findModule(n).isPresent()).collect(Collectors.joining(" ")));
        System.out.println("loaders: java.base " + boot.findLoader("java.base")
                           + ", java.sql platform " + (boot.findLoader("java.sql") == ClassLoader.getPlatformClassLoader())
                           + ", java.logging " + boot.findLoader("java.logging")
                           + ", jdk.compiler app " + (boot.findLoader("jdk.compiler") == ClassLoader.getSystemClassLoader()));
        try {
            boot.findLoader("no.such");
        } catch (IllegalArgumentException e) {
            System.out.println("findLoader: " + e.getMessage());
        }
        for (String n : List.of("java.base", "java.sql", "java.logging", "java.xml", "jdk.zipfs"))
            describe(boot, n);

        Module base = Object.class.getModule();
        Module sql = java.sql.Connection.class.getModule();
        Module unsupported = boot.findModule("jdk.unsupported").get();
        Module me = ModuleLayers.class.getModule();
        System.out.println("java.base exports java.lang " + base.isExported("java.lang")
                           + ", java.lang.module " + base.isExported("java.lang.module")
                           + ", jdk.internal.misc " + base.isExported("jdk.internal.misc")
                           + ", jdk.internal.misc to jdk.unsupported " + base.isExported("jdk.internal.misc", unsupported)
                           + ", jdk.internal.misc to java.sql " + base.isExported("jdk.internal.misc", sql)
                           + ", jdk.internal.misc to itself " + base.isExported("jdk.internal.misc", base)
                           + ", no.such " + base.isExported("no.such"));
        System.out.println("java.base opens java.lang " + base.isOpen("java.lang") + ", to the unnamed module "
                           + base.isOpen("java.lang", me) + ", to itself " + base.isOpen("java.lang", base));
        System.out.println("canRead: java.sql java.base " + sql.canRead(base) + ", java.sql java.xml " + sql.canRead(boot.findModule("java.xml").get())
                           + ", java.base java.sql " + base.canRead(sql) + ", java.base itself " + base.canRead(base)
                           + ", java.base the unnamed " + base.canRead(me) + ", the unnamed java.sql " + me.canRead(sql));
        System.out.println("unnamed: named " + me.isNamed() + ", descriptor " + me.getDescriptor() + ", layer " + me.getLayer()
                           + ", exports anything " + me.isExported("x.y") + ", opens anything " + me.isOpen("x.y", base));
        System.out.println("java.base packages: java.lang " + base.getPackages().contains("java.lang")
                           + ", java.lang.module " + base.getPackages().contains("java.lang.module")
                           + ", jdk.internal.module " + base.getPackages().contains("jdk.internal.module"));
        System.out.println("String's module's descriptor is java.base's " + (String.class.getModule().getDescriptor() == base.getDescriptor()));
        try {
            base.isExported(null);
        } catch (NullPointerException e) {
            System.out.println("isExported(null): NullPointerException");
        }
        try {
            base.isExported("java.lang", null);
        } catch (NullPointerException e) {
            System.out.println("isExported(pn, null): NullPointerException");
        }
        System.out.println("toString: " + base + ", " + sql);
    }
}
