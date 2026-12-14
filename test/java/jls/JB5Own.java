/*
 * @test
 * @summary JB5's own members (queue 622, doc/go/JAVA-BASE-SURVEY.md, "As built: JB5's own"): InvocationHandler.invokeDefault
 *          (JBS52 (a): an interpreted or a translated interface's default method run on the proxy; jdk26u's checks and
 *          its exceptions), RecordComponent.getAnnotatedType (JBS58 (a)), URLClassLoader's findClass (a class file of a
 *          directory URL defined), definePackage(String, Manifest, URL) and getPermissions, and ResourceBundle's
 *          getBundle with a Control, clearCache, Control.newBundle and needsReload (JBS57), against the JDK's run
 */
import java.io.ByteArrayInputStream;
import java.lang.annotation.Annotation;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;
import java.lang.reflect.AnnotatedParameterizedType;
import java.lang.reflect.AnnotatedType;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.lang.reflect.RecordComponent;
import java.net.URL;
import java.net.URLClassLoader;
import java.nio.file.Files;
import java.nio.file.Path;
import java.security.CodeSigner;
import java.security.CodeSource;
import java.security.PermissionCollection;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.HexFormat;
import java.util.List;
import java.util.Collections;
import java.util.Enumeration;
import java.util.Map;
import java.util.TreeMap;
import java.util.Locale;
import java.util.MissingResourceException;
import java.util.ResourceBundle;
import java.util.jar.Manifest;

public class JB5Own {
    interface Body { Object call() throws Throwable; }

    static void t(String what, Body c) {
        Object r;
        try {
            r = c.call();
        } catch (Throwable e) {
            r = e.getClass().getSimpleName() + ": " + e.getMessage();
        }
        System.out.println(what + ": " + r);
    }

    static void tc(String what, Body c) {
        Object r;
        try {
            r = c.call();
        } catch (Throwable e) {
            r = e.getClass().getSimpleName();
        }
        System.out.println(what + ": " + r);
    }

    // ---- InvocationHandler.invokeDefault
    public interface Greeter {
        String name();
        default String greet(String who) { return "Hello " + who + " from " + name(); }
    }
    public interface Loud extends Greeter {
        default String shout() { return greet("all").toUpperCase(); }
        default int twice(int x) { return 2 * x; }
    }
    public interface Quiet extends Greeter {
        default String greet(String who) { return "psst " + who; }
    }
    public interface Failing {
        default void fail() { throw new IllegalStateException("boom"); }
    }

    static final InvocationHandler DEFAULTS = (proxy, m, args) -> {
        if (m.isDefault()) {
            return InvocationHandler.invokeDefault(proxy, m, args);
        }
        if (m.getName().equals("name")) {
            return "proxy";
        }
        if (m.getName().equals("compare")) {
            return ((String) args[0]).compareTo((String) args[1]);
        }
        throw new UnsupportedOperationException(m.getName());
    };

    @SuppressWarnings("unchecked")
    static void invokeDefault() throws Exception {
        ClassLoader l = JB5Own.class.getClassLoader();
        Loud loud = (Loud) Proxy.newProxyInstance(l, new Class<?>[] {Loud.class}, DEFAULTS);
        Quiet quiet = (Quiet) Proxy.newProxyInstance(l, new Class<?>[] {Quiet.class}, DEFAULTS);
        Failing failing = (Failing) Proxy.newProxyInstance(l, new Class<?>[] {Failing.class}, DEFAULTS);
        Comparator<String> cmp = (Comparator<String>) Proxy.newProxyInstance(l, new Class<?>[] {Comparator.class}, DEFAULTS);
        Method greet = Greeter.class.getMethod("greet", String.class);
        Method name = Greeter.class.getMethod("name");
        Method twice = Loud.class.getMethod("twice", int.class);
        t("greet through the proxy", () -> loud.greet("you"));
        t("shout (a default calling a default)", () -> loud.shout());
        t("twice (a primitive argument and result)", () -> loud.twice(21));
        t("invokeDefault of an inherited default", () -> InvocationHandler.invokeDefault(loud, greet, "me"));
        t("invokeDefault with a boxed int", () -> InvocationHandler.invokeDefault(loud, twice, 5));
        t("quiet's own greet", () -> quiet.greet("you"));
        t("quiet's own greet by invokeDefault", () -> InvocationHandler.invokeDefault(quiet, Quiet.class.getMethod("greet", String.class), "x"));
        t("Greeter.greet on quiet (overridden)", () -> InvocationHandler.invokeDefault(quiet, greet, "x"));
        t("not a proxy", () -> InvocationHandler.invokeDefault("x", greet, "x"));
        t("an abstract method", () -> InvocationHandler.invokeDefault(loud, name));
        t("a default no proxy interface declares", () -> InvocationHandler.invokeDefault(loud, Comparator.class.getMethod("reversed")));
        t("a null proxy", () -> InvocationHandler.invokeDefault(null, greet, "x"));
        t("a null method", () -> InvocationHandler.invokeDefault(loud, null, "x"));
        tc("no arguments for one parameter", () -> InvocationHandler.invokeDefault(loud, greet, (Object[]) null));
        tc("a wrong argument type", () -> InvocationHandler.invokeDefault(loud, greet, 42));
        tc("a null for a primitive", () -> InvocationHandler.invokeDefault(loud, twice, (Object) null));
        t("the default's exception, as it is", () -> { failing.fail(); return "returned"; });
        t("the default's exception through invokeDefault", () -> InvocationHandler.invokeDefault(failing, Failing.class.getMethod("fail")));
        t("Comparator.reversed (a JDK interface's default)", () -> Integer.signum(cmp.reversed().compare("a", "b")));
        t("Comparator.thenComparing", () -> Integer.signum(cmp.thenComparing(Comparator.comparing(String::length)).compare("b", "a")));
    }

    // ---- RecordComponent.getAnnotatedType
    @Target(ElementType.TYPE_USE) @Retention(RetentionPolicy.RUNTIME) public @interface TA { String value(); }

    public record Pair(@TA("list") List<@TA("elem") String> xs, @TA("int") int n, String plain) {}

    static String values(Annotation[] as) {
        List<String> vs = new ArrayList<>();
        for (Annotation a : as) {
            vs.add(a instanceof TA ta ? ta.value() : a.annotationType().getSimpleName());
        }
        return vs.toString();
    }

    static String describe(AnnotatedType at) {
        String s = at.getType().getTypeName().replace(JB5Own.class.getName() + "$", "") + " " + values(at.getAnnotations());
        if (at instanceof AnnotatedParameterizedType apt) {
            List<String> args = new ArrayList<>();
            for (AnnotatedType a : apt.getAnnotatedActualTypeArguments()) {
                args.add(describe(a));
            }
            s += " " + args;
        }
        return s;
    }

    static void recordComponents() throws Exception {
        for (RecordComponent rc : Pair.class.getRecordComponents()) {
            t("component " + rc.getName(), () -> describe(rc.getAnnotatedType()));
            t("field " + rc.getName(), () -> describe(Pair.class.getDeclaredField(rc.getName()).getAnnotatedType()));
            t("component " + rc.getName() + " TA", () -> {
                TA ta = rc.getAnnotatedType().getAnnotation(TA.class);
                return ta == null ? "none" : ta.value();
            });
        }
    }

    // ---- URLClassLoader
    // jb5own.Hello (javac --release 8 -g:none): public class Hello { public String toString() { return "hello from a class file"; } }
    static final String HELLO =
        "cafebabe00000034000e0a000200030700040c000500060100106a6176612f6c616e672f4f626a6563740100063c696e69743e01000328"
        + "295608000801001768656c6c6f2066726f6d206120636c6173732066696c6507000a01000c6a62356f776e2f48656c6c6f010004436f"
        + "6465010008746f537472696e6701001428294c6a6176612f6c616e672f537472696e673b0021000900020000000000020001000500"
        + "060001000b0000001100010001000000052ab70001b1000000000001000c000d0001000b0000000f00010001000000031207b00000"
        + "00000000";

    static class Loader extends URLClassLoader {
        Loader(URL[] urls) { super(urls, ClassLoader.getSystemClassLoader()); }
        Package define(String name, Manifest man, URL url) { return definePackage(name, man, url); }
        PermissionCollection permissions(CodeSource cs) { return getPermissions(cs); }
        Class<?> find(String name) throws ClassNotFoundException { return findClass(name); }
    }

    static final String MANIFEST = "Manifest-Version: 1.0\r\nSpecification-Title: Spec\r\nSpecification-Version: 1.2\r\n"
        + "Implementation-Vendor: Vendor\r\nSealed: true\r\n\r\nName: jb5own/open/\r\nSealed: false\r\n"
        + "Specification-Title: Open\r\n\r\n";

    static void urlClassLoader() throws Exception {
        Path dir = Files.createTempDirectory("jb5own");
        Path pkg = Files.createDirectories(dir.resolve("jb5own"));
        Path file = Files.write(pkg.resolve("Hello.class"), HexFormat.of().parseHex(HELLO));
        URL url = dir.toUri().toURL();
        try (Loader loader = new Loader(new URL[] {url})) {
            Class<?> c = loader.loadClass("jb5own.Hello");
            t("loadClass's class", () -> c.getName());
            t("its loader", () -> c.getClassLoader() == loader);
            t("its package", () -> c.getPackage().getName() + " sealed " + c.getPackage().isSealed()
                + " title " + c.getPackage().getSpecificationTitle());
            t("an instance", () -> c.getDeclaredConstructor().newInstance().toString());
            t("loadClass again", () -> loader.loadClass("jb5own.Hello") == c);
            t("findClass of no class file", () -> loader.find("jb5own.Missing"));
            t("loadClass of no class file", () -> loader.loadClass("jb5own.Missing"));
            Manifest man = new Manifest(new ByteArrayInputStream(MANIFEST.getBytes("UTF-8")));
            URL seal = new URL("file:/sealed/");
            t("definePackage, the main attributes", () -> {
                Package p = loader.define("jb5own.sealed", man, seal);
                return p.getName() + " " + p.getSpecificationTitle() + " " + p.getSpecificationVersion() + " "
                    + p.getImplementationVendor() + " sealed " + p.isSealed() + " at seal " + p.isSealed(seal)
                    + " at url " + p.isSealed(url);
            });
            t("definePackage, the package's entry", () -> {
                Package p = loader.define("jb5own.open", man, seal);
                return p.getName() + " " + p.getSpecificationTitle() + " " + p.getSpecificationVersion() + " sealed " + p.isSealed();
            });
            t("definePackage again", () -> loader.define("jb5own.open", man, seal));
            t("getPermissions", () -> {
                PermissionCollection pc = loader.permissions(new CodeSource(url, (CodeSigner[]) null));
                return pc.getClass().getSimpleName() + " " + pc.elements().hasMoreElements() + " " + pc.isReadOnly();
            });
            t("getPermissions of null", () -> loader.permissions(null));
        }
        // a class of a package sealed at another URL (getAndVerifyPackage)
        try (Loader loader = new Loader(new URL[] {url})) {
            Manifest sealed = new Manifest(new ByteArrayInputStream("Manifest-Version: 1.0\r\nSealed: true\r\n\r\n".getBytes("UTF-8")));
            loader.define("jb5own", sealed, new URL("file:/elsewhere/"));
            t("a class of a package sealed elsewhere", () -> loader.loadClass("jb5own.Hello"));
        }
        Files.delete(file);
        Files.delete(pkg);
        Files.delete(dir);
    }

    // ---- ResourceBundle with a Control
    // ResourceBundle's own subclasses (a ListResourceBundle is not extendable by the Go build's interpreter yet)
    public static class Bundle extends ResourceBundle {
        private final Map<String, Object> map = new TreeMap<>();
        Bundle(String... kvs) {
            for (int i = 0; i < kvs.length; i += 2) {
                map.put(kvs[i], kvs[i + 1]);
            }
        }
        protected Object handleGetObject(String key) { return map.get(key); }
        public Enumeration<String> getKeys() { return Collections.enumeration(map.keySet()); }
    }
    public static class Res extends Bundle {
        public Res() { super("k", "root value", "only", "in root"); }
    }
    public static class Res_fr extends Bundle {
        public Res_fr() { super("k", "valeur"); }
    }
    public static class Res_iw extends Bundle {
        public Res_iw() { super("k", "shalom"); }
    }

    static ResourceBundle.Control custom(List<String> log) {
        return new ResourceBundle.Control() {
            public List<String> getFormats(String baseName) {
                return List.of("custom");
            }
            public ResourceBundle newBundle(String baseName, Locale locale, String format, ClassLoader loader, boolean reload) {
                log.add(format + ":" + locale);
                if (!locale.equals(Locale.ROOT)) {
                    return null;
                }
                return new Bundle("k", "custom root");
            }
        };
    }

    static void resourceBundles() throws Exception {
        Locale.setDefault(Locale.US);
        String base = JB5Own.class.getName() + "$Res";
        ClassLoader loader = JB5Own.class.getClassLoader();
        ResourceBundle.Control classOnly = ResourceBundle.Control.getControl(ResourceBundle.Control.FORMAT_CLASS);
        t("getBundle(fr, class format)", () -> {
            ResourceBundle b = ResourceBundle.getBundle(base, Locale.FRANCE, classOnly);
            return b.getString("k") + " / " + b.getString("only") + " locale " + b.getLocale() + " base " + b.getBaseBundleName().equals(base);
        });
        t("getBundle(he, loader, class format): iw's bundle", () -> {
            ResourceBundle b = ResourceBundle.getBundle(base, Locale.of("he"), loader, classOnly);
            return b.getString("k") + " locale " + b.getLocale();
        });
        t("getBundle(de, no fallback)", () -> {
            ResourceBundle b = ResourceBundle.getBundle(base, Locale.GERMAN,
                ResourceBundle.Control.getNoFallbackControl(ResourceBundle.Control.FORMAT_DEFAULT));
            return b.getString("k") + " locale [" + b.getLocale() + "]";
        });
        t("getBundle(control) in the default locale", () -> {
            ResourceBundle b = ResourceBundle.getBundle(base, classOnly);
            return b.getString("k") + " locale [" + b.getLocale() + "]";
        });
        t("getBundle(fr) without a control: its locale and base name", () -> {
            ResourceBundle b = ResourceBundle.getBundle(base, Locale.FRANCE);
            return b.getString("k") + " locale " + b.getLocale() + " base " + b.getBaseBundleName().equals(base);
        });
        List<String> log = new ArrayList<>();
        t("a custom control's bundle", () -> {
            ResourceBundle b = ResourceBundle.getBundle("custom.Base1", Locale.FRANCE, custom(log));
            return b.getString("k") + " locale [" + b.getLocale() + "] base " + b.getBaseBundleName();
        });
        t("its newBundle calls", () -> log);
        // the JDK's cache would answer the next two from the bundles above: cleared first
        t("properties format only, none", () -> {
            ResourceBundle.clearCache();
            return ResourceBundle.getBundle(base, Locale.ROOT,
                ResourceBundle.Control.getControl(ResourceBundle.Control.FORMAT_PROPERTIES)).getClass().getSimpleName();
        });
        t("not a ResourceBundle class", () -> {
            try {
                return ResourceBundle.getBundle("java.lang.String", Locale.ROOT, classOnly);
            } catch (MissingResourceException e) {
                return "MissingResourceException, cause " + (e.getCause() == null ? null : e.getCause().getClass().getSimpleName());
            }
        });
        t("an empty getFormats", () -> ResourceBundle.getBundle("custom.Base2", Locale.ROOT, new ResourceBundle.Control() {
            public List<String> getFormats(String baseName) { return List.of(); }
        }));
        t("a null getCandidateLocales", () -> ResourceBundle.getBundle("custom.Base3", Locale.ROOT, new ResourceBundle.Control() {
            public List<Locale> getCandidateLocales(String baseName, Locale locale) { return null; }
        }));
        t("an invalid time to live", () -> {
            ResourceBundle.clearCache();
            return ResourceBundle.getBundle(base, Locale.ROOT, new ResourceBundle.Control() {
                public long getTimeToLive(String baseName, Locale locale) { return -5; }
            }).getClass().getSimpleName();
        });
        t("a null loader", () -> ResourceBundle.getBundle(base, Locale.ROOT, (ClassLoader) null, classOnly));
        t("a null control", () -> ResourceBundle.getBundle(base, Locale.ROOT, (ResourceBundle.Control) null));
        t("clearCache()", () -> { ResourceBundle.clearCache(); return "ok"; });
        t("clearCache(loader)", () -> { ResourceBundle.clearCache(loader); return "ok"; });
        t("clearCache(null)", () -> { ResourceBundle.clearCache(null); return "ok"; });
        t("after clearCache", () -> ResourceBundle.getBundle(base, Locale.FRANCE, classOnly).getString("k"));
        ResourceBundle.Control dflt = ResourceBundle.Control.getControl(ResourceBundle.Control.FORMAT_DEFAULT);
        t("newBundle, java.class", () -> dflt.newBundle(base, Locale.ROOT, "java.class", loader, false).getString("k"));
        t("newBundle, java.class, fr", () -> dflt.newBundle(base, Locale.FRENCH, "java.class", loader, false).getString("k"));
        t("newBundle, java.properties, none", () -> dflt.newBundle(base, Locale.ROOT, "java.properties", loader, false));
        t("newBundle, a name with ://", () -> dflt.newBundle("x://y", Locale.ROOT, "java.properties", loader, false));
        t("newBundle, an unknown format", () -> dflt.newBundle(base, Locale.ROOT, "bogus", loader, false));
        t("newBundle, no class of the name", () -> dflt.newBundle("no.such.Base", Locale.ROOT, "java.class", loader, false));
        ResourceBundle some = dflt.newBundle(base, Locale.ROOT, "java.class", loader, false);
        t("needsReload, no resource", () -> dflt.needsReload("no.such.Base", Locale.ROOT, "java.properties", loader, some, 0));
        t("needsReload, a null bundle", () -> dflt.needsReload(base, Locale.ROOT, "java.class", loader, null, 0));
    }

    public static void main(String[] args) throws Exception {
        invokeDefault();
        recordComponents();
        urlClassLoader();
        resourceBundles();
    }
}
