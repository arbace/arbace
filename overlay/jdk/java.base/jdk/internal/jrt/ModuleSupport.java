/*
 * Arbace (overlay/jdk, doc/go/JAVA-BASE.md, "As built: JB3"): the Java half of java.lang.Module's module-system members
 * and of the boot layer in the Go build. jrt's Module is hand-written Go (go/arbace/jrt/module.ae): its instances are
 * the ones Class.getModule answers (java.base, the named modules of module_table.ae, the loaders' unnamed modules). The
 * module system's public API is jdk26u's own Java, translated (java.lang.module, java.lang.ModuleLayer,
 * jdk.internal.module); what the JVM's java.lang.Module holds for it (a module's layer, descriptor, reads, exported and
 * open packages) is kept here, by module, and j2g writes Module's getDescriptor, getLayer, canRead, isExported, isOpen
 * and getPackages to call these (arbace.j2g.out/support-forms). ModuleLayer's constructor defines its modules here
 * (defineModules, Module.defineModules' rules), and ModuleLayer.boot() is bootLayer: the modules of the program's image
 * resolved as ModuleBootstrap resolves them for a program on the class path (DefaultRoots.compute's roots, the
 * configuration resolved and bound), the system modules found by systemFinder: the 68 modules of the image, each
 * module's module-info.class as the image holds it, embedded by bin/jrt-convert as resource data
 * (jdk/internal/jrt/modules/MODULE/module-info.class, the list in jdk/internal/jrt/modules/modules.txt).
 *
 * The bodies of defineModules, initExportsAndOpens, findModule, canRead, implIsExportedOrOpen,
 * isExplicitlyExportedOrOpened, allows, isReflectivelyExportedOrOpened, implAddReads and implAddExportsOrOpens are
 * transcribed from https://github.com/openjdk/jdk26u at baf63fb: src/java.base/share/classes/java/lang/Module.java,
 * their receiver a parameter here, the VM's calls (addReads0, addExports0, addExportsToAll0, the services catalogs)
 * dropped (the closed world encapsulates nothing); DefaultRoots.compute from jdk/internal/module/DefaultRoots.java and
 * the system finder's references from jdk/internal/module/SystemModuleFinders.java (ofModuleInfos,
 * toModuleReference): Copyright (c) 2014, 2025, Oracle and/or its affiliates, under the GNU General Public License
 * version 2 with the Classpath Exception (LICENSE.md). The rest is Arbace's own, under the Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.UncheckedIOException;
import java.lang.module.Configuration;
import java.lang.module.ModuleDescriptor;
import java.lang.module.ModuleDescriptor.Exports;
import java.lang.module.ModuleDescriptor.Opens;
import java.lang.module.ModuleFinder;
import java.lang.module.ModuleReader;
import java.lang.module.ModuleReference;
import java.lang.module.ResolvedModule;
import java.net.URI;
import java.nio.ByteBuffer;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Optional;
import java.util.Set;
import java.util.concurrent.ConcurrentHashMap;
import java.util.function.Function;
import java.util.function.Supplier;
import java.util.stream.Collectors;
import java.util.stream.Stream;
import jdk.internal.module.ModuleInfo;
import jdk.internal.module.ModuleReferenceImpl;
import jdk.internal.module.ModuleResolution;

/** The module system's state of jrt's modules, and the boot layer (jrt's Go and j2g's Module methods call it). */
public final class ModuleSupport {
    private ModuleSupport() {
    }

    // -- natives (go/arbace/jrt/module.ae) --

    /**
     * The module jrt names name: java.base, a module of module_table.ae, else one made once for the name, its loader the
     * one ModuleLoaderMap gives the image's modules (the bootstrap loader, null; the platform loader; the application
     * loader).
     */
    private static native Module module0(String name);

    /** A new named module of the loader (a layer's module but the boot layer's). */
    private static native Module newModule0(String name, ClassLoader loader);

    // -- the modules' state, Module's fields in the JDK --

    /** The everyone and all-unnamed targets of Module's maps (Module.EVERYONE_MODULE, ALL_UNNAMED_MODULE). */
    private static final Object EVERYONE = new Object();
    private static final Object ALL_UNNAMED = new Object();
    private static final Set<Object> EVERYONE_SET = Set.of(EVERYONE);

    private static final class State {
        final ModuleLayer layer;
        final ModuleDescriptor descriptor;
        volatile Set<Module> reads;
        volatile Map<String, Set<Object>> openPackages;
        volatile Map<String, Set<Object>> exportedPackages;
        /** addReads' and addExports' reflective reads and exports (Module.ReflectionData): target -> package -> open */
        final Map<Object, Boolean> reflectiveReads = new ConcurrentHashMap<>();
        final Map<Object, Map<String, Boolean>> reflectiveExports = new ConcurrentHashMap<>();

        State(ModuleLayer layer, ModuleDescriptor descriptor) {
            this.layer = layer;
            this.descriptor = descriptor;
        }
    }

    private static final Map<Module, State> states = new ConcurrentHashMap<>();

    /** The state of m, a named module: the boot layer made first when m is one of jrt's (Class.getModule's). */
    private static State state(Module m) {
        if (!m.isNamed())
            return null;
        State s = states.get(m);
        if (s == null) {
            bootLayer();
            s = states.get(m);
            if (s == null) {
                // one of jrt's named modules the boot layer does not resolve: its system descriptor, no layer
                Optional<ModuleReference> r = systemFinder().find(m.getName());
                if (r.isPresent()) {
                    states.putIfAbsent(m, new State(null, r.get().descriptor()));
                    s = states.get(m);
                }
            }
        }
        return s;
    }

    /** Module.getDescriptor: null for an unnamed module. */
    public static ModuleDescriptor descriptor(Module m) {
        State s = state(m);
        return s == null ? null : s.descriptor;
    }

    /** Module.getLayer: null for an unnamed module, and for a named module in no layer. */
    public static ModuleLayer layer(Module m) {
        State s = state(m);
        return s == null ? null : s.layer;
    }

    /** Module.getPackages of a named module with a descriptor (descriptor.packages()), else null. */
    public static Set<String> packages(Module m) {
        ModuleDescriptor d = descriptor(m);
        return d == null ? null : d.packages();
    }

    // -- the boot layer --

    private static volatile ModuleLayer boot;
    private static boolean definingBoot;
    private static volatile ModuleFinder system;

    /**
     * ModuleLayer.boot(): made once, on first use; null while it is being defined, as System.bootLayer is during the
     * module system's initialization (ModuleLayer.defineModules asks).
     */
    public static ModuleLayer bootLayer() {
        ModuleLayer l = boot;
        if (l != null)
            return l;
        synchronized (ModuleSupport.class) {
            if (boot != null)
                return boot;
            if (definingBoot)
                return null;
            definingBoot = true;
            try {
                ModuleFinder finder = systemFinder();
                // ModuleBootstrap.boot2 for a program on the class path: the default roots (DefaultRoots.compute
                // with the system modules as both finders), the configuration resolved and bound
                // (Modules.newBootLayerConfiguration), the modules defined to the loaders ModuleLoaderMap names
                Set<String> roots = defaultRoots(finder);
                Configuration cf = Configuration.resolveAndBind(finder, List.of(Configuration.empty()),
                                                                ModuleFinder.of(), roots);
                boot = ModuleLayer.empty().defineModules(cf, mn -> module0(mn).getClassLoader());
            } finally {
                definingBoot = false;
            }
            return boot;
        }
    }

    /** DefaultRoots.compute(finder, finder). */
    private static Set<String> defaultRoots(ModuleFinder finder) {
        return finder.findAll().stream()
                .filter(mref -> !ModuleResolution.doNotResolveByDefault(mref))
                .map(ModuleReference::descriptor)
                .filter(descriptor -> finder.find(descriptor.name()).isPresent()
                                      && exportsAPI(descriptor))
                .map(ModuleDescriptor::name)
                .collect(Collectors.toSet());
    }

    private static boolean exportsAPI(ModuleDescriptor descriptor) {
        return descriptor.exports()
                .stream()
                .filter(e -> !e.isQualified())
                .findAny()
                .isPresent();
    }

    // -- the system modules (ModuleFinder.ofSystem) --

    private static final String MODULES = "/jdk/internal/jrt/modules/";

    private static byte[] resource(String name) {
        try (InputStream in = ModuleSupport.class.getResourceAsStream(MODULES + name)) {
            return in == null ? null : in.readAllBytes();
        } catch (IOException e) {
            throw new UncheckedIOException(e);
        }
    }

    /**
     * ModuleFinder.ofSystem(): the image's modules, each module's module-info.class parsed by ModuleInfo.read (with its
     * ModuleTarget, ModuleHashes and ModuleResolution attributes) into a ModuleReferenceImpl at jrt:/NAME, as
     * SystemModuleFinders.ofModuleInfos makes them.
     */
    public static ModuleFinder systemFinder() {
        ModuleFinder f = system;
        if (f != null)
            return f;
        synchronized (ModuleSupport.class) {
            if (system != null)
                return system;
            byte[] list = resource("modules.txt");
            if (list == null)
                throw new InternalError("Unable to detect the run-time image: no " + MODULES + "modules.txt");
            Map<String, ModuleReference> nameToModule = new HashMap<>();
            for (String mn : new String(list, StandardCharsets.UTF_8).split("\n")) {
                if (mn.isEmpty())
                    continue;
                byte[] b = resource(mn + "/module-info.class");
                if (b == null)
                    throw new Error("Missing or invalid module-info.class for module: " + mn);
                ModuleInfo.Attributes attrs = ModuleInfo.read(ByteBuffer.wrap(b), null);
                nameToModule.put(mn, toModuleReference(attrs, b));
            }
            Map<String, ModuleReference> map = Map.copyOf(nameToModule);
            Set<ModuleReference> mrefs = Set.copyOf(map.values());
            system = new ModuleFinder() {
                @Override
                public Optional<ModuleReference> find(String name) {
                    Objects.requireNonNull(name);
                    return Optional.ofNullable(map.get(name));
                }

                @Override
                public Set<ModuleReference> findAll() {
                    return mrefs;
                }
            };
            return system;
        }
    }

    private static ModuleReference toModuleReference(ModuleInfo.Attributes attrs, byte[] moduleInfo) {
        String mn = attrs.descriptor().name();
        URI uri = URI.create("jrt:/".concat(mn));
        Supplier<ModuleReader> readerSupplier = () -> new SystemModuleReader(mn, moduleInfo);
        return new ModuleReferenceImpl(attrs.descriptor(), uri, readerSupplier, null, attrs.target(),
                                       attrs.recordedHashes(), null, attrs.moduleResolution());
    }

    /**
     * A system module's reader: the closed world holds no class files nor the modules' resources by module, so a system
     * module's content is its module-info.class alone (by design: Arbace loads no bytecode).
     */
    private static final class SystemModuleReader implements ModuleReader {
        private final String module;
        private final byte[] moduleInfo;
        private volatile boolean closed;

        SystemModuleReader(String module, byte[] moduleInfo) {
            this.module = module;
            this.moduleInfo = moduleInfo;
        }

        private boolean containsResource(String name) throws IOException {
            Objects.requireNonNull(name);
            if (closed)
                throw new IOException("ModuleReader is closed");
            return name.equals("module-info.class");
        }

        @Override
        public Optional<URI> find(String name) throws IOException {
            if (containsResource(name))
                return Optional.of(URI.create("jrt:/" + module + "/" + name));
            return Optional.empty();
        }

        @Override
        public Optional<InputStream> open(String name) throws IOException {
            if (containsResource(name))
                return Optional.of(new ByteArrayInputStream(moduleInfo));
            return Optional.empty();
        }

        @Override
        public Optional<ByteBuffer> read(String name) throws IOException {
            if (containsResource(name))
                return Optional.of(ByteBuffer.wrap(moduleInfo.clone()));
            return Optional.empty();
        }

        @Override
        public Stream<String> list() throws IOException {
            if (closed)
                throw new IOException("ModuleReader is closed");
            return Stream.of("module-info.class");
        }

        @Override
        public void close() {
            closed = true;
        }
    }

    // -- a layer's modules (Module.defineModules) --

    /**
     * Module.defineModules(cf, clf, layer): the modules of the configuration, each with its layer, descriptor, reads,
     * exported and open packages; the boot layer's are jrt's own (module0), another layer's new (newModule0), whose
     * loader may be neither null nor the platform loader.
     */
    public static Map<String, Module> defineModules(Configuration cf, Function<String, ClassLoader> clf,
                                                    ModuleLayer layer) {
        boolean isBootLayer = (ModuleLayer.boot() == null);

        int numModules = cf.modules().size();
        Map<String, Module> nameToModule = HashMap.newHashMap(numModules);

        ResolvedModule[] resolvedModules = cf.modules().toArray(new ResolvedModule[numModules]);
        Module[] modules = new Module[numModules];
        ClassLoader[] classLoaders = new ClassLoader[numModules];

        ClassLoader pcl = ClassLoader.getPlatformClassLoader();
        for (int index = 0; index < numModules; index++) {
            String name = resolvedModules[index].name();
            ClassLoader loader = clf.apply(name);
            if ((loader == null || loader == pcl) && !isBootLayer) {
                throw new IllegalArgumentException("loader can't be 'null'"
                        + " or the platform class loader");
            }
            classLoaders[index] = loader;
        }

        // define each module in the configuration
        for (int index = 0; index < numModules; index++) {
            ModuleDescriptor descriptor = resolvedModules[index].reference().descriptor();
            String name = descriptor.name();
            Module m = isBootLayer ? module0(name) : newModule0(name, classLoaders[index]);
            states.put(m, new State(layer, descriptor));
            nameToModule.put(name, m);
            modules[index] = m;
        }

        // setup readability and exports/opens
        for (int index = 0; index < numModules; index++) {
            ResolvedModule resolvedModule = resolvedModules[index];
            ModuleDescriptor descriptor = resolvedModule.reference().descriptor();
            Module m = modules[index];
            State s = states.get(m);

            // reads
            Set<Module> reads = new HashSet<>();

            // name -> source Module when in parent layer
            Map<String, Module> nameToSource = Map.of();

            for (ResolvedModule other : resolvedModule.reads()) {
                Module m2 = null;
                if (other.configuration() == cf) {
                    // this configuration
                    m2 = nameToModule.get(other.name());
                } else {
                    // parent layer
                    for (ModuleLayer parent : layer.parents()) {
                        m2 = findModule(parent, other);
                        if (m2 != null)
                            break;
                    }
                    if (nameToSource.isEmpty())
                        nameToSource = new HashMap<>();
                    nameToSource.put(other.name(), m2);
                }
                reads.add(m2);
            }
            s.reads = reads;

            // automatic modules read all unnamed modules
            if (descriptor.isAutomatic()) {
                implAddReads(m, s, ALL_UNNAMED);
            }

            // export and open packages, skipped for open and automatic
            // modules since they are treated as if all packages are open
            if (!descriptor.isOpen() && !descriptor.isAutomatic()) {
                initExportsAndOpens(s, nameToSource, nameToModule, layer.parents());
            }
        }
        return nameToModule;
    }

    /** Find the runtime Module corresponding to the given ResolvedModule in the given parent layer (or its parents). */
    private static Module findModule(ModuleLayer parent, ResolvedModule resolvedModule) {
        Configuration cf = resolvedModule.configuration();
        String dn = resolvedModule.name();
        return Stream.concat(Stream.of(parent), allParents(parent))
                .filter(l -> l.configuration() == cf)
                .findAny()
                .map(layer -> layer.findModule(dn).get())
                .orElse(null);
    }

    /** ModuleLayer.layers() less the layer itself: its parents, depth first, each once. */
    private static Stream<ModuleLayer> allParents(ModuleLayer layer) {
        List<ModuleLayer> out = new ArrayList<>();
        Set<ModuleLayer> seen = new HashSet<>();
        List<ModuleLayer> stack = new ArrayList<>(layer.parents());
        java.util.Collections.reverse(stack);
        while (!stack.isEmpty()) {
            ModuleLayer l = stack.remove(stack.size() - 1);
            if (seen.add(l)) {
                out.add(l);
                List<ModuleLayer> ps = new ArrayList<>(l.parents());
                java.util.Collections.reverse(ps);
                stack.addAll(ps);
            }
        }
        return out.stream();
    }

    private static void initExportsAndOpens(State s, Map<String, Module> nameToSource,
                                            Map<String, Module> nameToModule, List<ModuleLayer> parents) {
        ModuleDescriptor descriptor = s.descriptor;
        Map<String, Set<Object>> openPackages = new HashMap<>();
        Map<String, Set<Object>> exportedPackages = new HashMap<>();

        // process the open packages first
        for (Opens opens : descriptor.opens()) {
            String source = opens.source();

            if (opens.isQualified()) {
                // qualified opens
                Set<Object> targets = new HashSet<>();
                for (String target : opens.targets()) {
                    Module m2 = findModule(target, nameToSource, nameToModule, parents);
                    if (m2 != null) {
                        targets.add(m2);
                    }
                }
                if (!targets.isEmpty()) {
                    openPackages.put(source, targets);
                }
            } else {
                // unqualified opens
                openPackages.put(source, EVERYONE_SET);
            }
        }

        // next the exports, skipping exports when the package is open
        for (Exports exports : descriptor.exports()) {
            String source = exports.source();

            // skip export if package is already open to everyone
            Set<Object> openToTargets = openPackages.get(source);
            if (openToTargets != null && openToTargets.contains(EVERYONE))
                continue;

            if (exports.isQualified()) {
                // qualified exports
                Set<Object> targets = new HashSet<>();
                for (String target : exports.targets()) {
                    Module m2 = findModule(target, nameToSource, nameToModule, parents);
                    if (m2 != null) {
                        // skip qualified export if already open to m2
                        if (openToTargets == null || !openToTargets.contains(m2)) {
                            targets.add(m2);
                        }
                    }
                }
                if (!targets.isEmpty()) {
                    exportedPackages.put(source, targets);
                }
            } else {
                // unqualified exports
                exportedPackages.put(source, EVERYONE_SET);
            }
        }

        if (!openPackages.isEmpty())
            s.openPackages = openPackages;
        if (!exportedPackages.isEmpty())
            s.exportedPackages = exportedPackages;
    }

    private static Module findModule(String target, Map<String, Module> nameToSource,
                                     Map<String, Module> nameToModule, List<ModuleLayer> parents) {
        Module m = nameToSource.get(target);
        if (m == null) {
            m = nameToModule.get(target);
            if (m == null) {
                for (ModuleLayer parent : parents) {
                    m = parent.findModule(target).orElse(null);
                    if (m != null) break;
                }
            }
        }
        return m;
    }

    // -- Module's members --

    /** Module.canRead(other). */
    public static boolean canRead(Module m, Module other) {
        Objects.requireNonNull(other);

        // an unnamed module reads all modules
        if (!m.isNamed())
            return true;

        // all modules read themselves
        if (other == m)
            return true;

        State s = state(m);
        if (s == null)
            return true;

        // check if this module reads other
        if (other.isNamed()) {
            Set<Module> reads = s.reads; // volatile read
            if (reads != null && reads.contains(other))
                return true;
        }

        // check if this module reads the other module reflectively
        if (s.reflectiveReads.containsKey(other))
            return true;

        // if other is an unnamed module then check if this module reads
        // all unnamed modules
        if (!other.isNamed() && s.reflectiveReads.containsKey(ALL_UNNAMED))
            return true;

        return false;
    }

    /** Module.isExported(pn, other); other null: Module.isExported(pn). */
    public static boolean isExported(Module m, String pn, Module other) {
        Objects.requireNonNull(pn);
        return implIsExportedOrOpen(m, pn, other == null ? EVERYONE : other, false);
    }

    /** Module.isOpen(pn, other); other null: Module.isOpen(pn). */
    public static boolean isOpen(Module m, String pn, Module other) {
        Objects.requireNonNull(pn);
        return implIsExportedOrOpen(m, pn, other == null ? EVERYONE : other, true);
    }

    private static boolean implIsExportedOrOpen(Module m, String pn, Object other, boolean open) {
        // all packages in unnamed modules are open
        if (!m.isNamed())
            return true;

        State s = state(m);
        if (s == null)
            return true;
        ModuleDescriptor descriptor = s.descriptor;

        // all packages are exported/open to self
        if (other == m && descriptor.packages().contains(pn))
            return true;

        // all packages in open and automatic modules are open
        if (descriptor.isOpen() || descriptor.isAutomatic())
            return descriptor.packages().contains(pn);

        // exported/opened via module declaration/descriptor
        if (isExplicitlyExportedOrOpened(s, pn, other, open))
            return true;

        // exported via addExports/addOpens
        if (isReflectivelyExportedOrOpened(s, pn, other, open))
            return true;

        // not exported or open to other
        return false;
    }

    private static boolean isExplicitlyExportedOrOpened(State s, String pn, Object other, boolean open) {
        // test if package is open to everyone or <other>
        Map<String, Set<Object>> openPackages = s.openPackages;
        if (openPackages != null && allows(openPackages.get(pn), other)) {
            return true;
        }

        if (!open) {
            // test package is exported to everyone or <other>
            Map<String, Set<Object>> exportedPackages = s.exportedPackages;
            if (exportedPackages != null && allows(exportedPackages.get(pn), other)) {
                return true;
            }
        }

        return false;
    }

    private static boolean allows(Set<Object> targets, Object module) {
        if (targets != null) {
            if (targets.contains(EVERYONE))
                return true;
            if (module != EVERYONE) {
                if (targets.contains(module))
                    return true;
                if (!((Module) module).isNamed() && targets.contains(ALL_UNNAMED))
                    return true;
            }
        }
        return false;
    }

    private static boolean isReflectivelyExportedOrOpened(State s, String pn, Object other, boolean open) {
        // exported or open to all modules
        if (allowsReflectively(s.reflectiveExports.get(EVERYONE), pn, open))
            return true;

        if (other != EVERYONE) {
            // exported or open to other
            if (allowsReflectively(s.reflectiveExports.get(other), pn, open))
                return true;

            // other is an unnamed module && exported or open to all unnamed
            if (!((Module) other).isNamed() && allowsReflectively(s.reflectiveExports.get(ALL_UNNAMED), pn, open))
                return true;
        }

        return false;
    }

    private static boolean allowsReflectively(Map<String, Boolean> exports, String pn, boolean open) {
        if (exports != null) {
            Boolean b = exports.get(pn);
            if (b != null) {
                boolean isOpen = b.booleanValue();
                if (!open || isOpen) return true;
            }
        }
        return false;
    }

    /** ModuleLayer.Controller.addReads: Module.implAddReads(other). */
    public static void addReads(Module m, Module other) {
        Objects.requireNonNull(other);
        State s = state(m);
        if (s != null)
            implAddReads(m, s, other);
    }

    private static void implAddReads(Module m, State s, Object other) {
        if (other == ALL_UNNAMED || !canRead(m, (Module) other)) {
            // add reflective read
            s.reflectiveReads.putIfAbsent(other, Boolean.TRUE);
        }
    }

    /** ModuleLayer.Controller.addExports and addOpens: Module.implAddExportsOrOpens(pn, other, open, true). */
    public static void addExportsOrOpens(Module m, String pn, Module other, boolean open) {
        Objects.requireNonNull(other);
        Objects.requireNonNull(pn);

        // all packages are open in unnamed, open, and automatic modules
        State s = state(m);
        if (s == null || s.descriptor.isOpen() || s.descriptor.isAutomatic())
            return;

        // check if the package is already exported/open to other
        if (implIsExportedOrOpen(m, pn, other, open))
            return;

        // can only export a package in the module
        if (!s.descriptor.packages().contains(pn)) {
            throw new IllegalArgumentException("package " + pn
                                               + " not in contents");
        }

        // add package name to the reflective exports if absent
        Map<String, Boolean> map = s.reflectiveExports.computeIfAbsent(other, k -> new ConcurrentHashMap<>());
        if (open) {
            map.put(pn, Boolean.TRUE);  // may need to promote from FALSE to TRUE
        } else {
            map.putIfAbsent(pn, Boolean.FALSE);
        }
    }

    // -- the class loaders of ModuleLayer.defineModulesWithOneLoader and defineModulesWithManyLoaders --

    /**
     * A class loader of a layer's modules: Arbace loads no bytecode, so it loads nothing of its own (its parent's classes
     * by delegation), in place of jdk.internal.loader.Loader.
     */
    private static ClassLoader layerLoader(ClassLoader parent) {
        return new ClassLoader(parent) {
        };
    }

    /**
     * defineModulesWithOneLoader's loader: IllegalArgumentException when two modules of the configuration have the
     * same package, as jdk.internal.loader.Loader's constructor (its remote packages, the classes it would load from
     * other loaders, are not computed).
     */
    public static ClassLoader oneLoader(Configuration cf, ClassLoader parent) {
        Set<String> packages = new HashSet<>();
        for (ResolvedModule resolvedModule : cf.modules()) {
            for (String pn : resolvedModule.reference().descriptor().packages()) {
                if (!packages.add(pn))
                    throw new IllegalArgumentException("Package "
                        + pn + " in more than one module");
            }
        }
        return layerLoader(parent);
    }

    /** defineModulesWithManyLoaders' loaders: one per module of the configuration (jdk.internal.loader.LoaderPool). */
    public static Function<String, ClassLoader> manyLoaders(Configuration cf, ClassLoader parent) {
        Map<String, ClassLoader> loaders = new HashMap<>();
        for (ResolvedModule resolvedModule : cf.modules()) {
            loaders.put(resolvedModule.name(), layerLoader(parent));
        }
        return loaders::get;
    }
}
