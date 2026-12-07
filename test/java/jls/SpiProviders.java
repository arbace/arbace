/*
 * @test
 * @summary java.base's service provider interfaces (Java SE API): ServiceLoader finding no provider of
 *          java.util.spi's ResourceBundleProvider and ResourceBundleControlProvider and java.net.spi's
 *          InetAddressResolverProvider and URLStreamHandlerProvider; a provider of each made and used
 *          directly; AbstractResourceBundleProvider's formats, bundle names and checks
 */
import java.net.InetAddress;
import java.net.URLStreamHandler;
import java.net.URLStreamHandlerFactory;
import java.net.spi.InetAddressResolver;
import java.net.spi.InetAddressResolverProvider;
import java.net.spi.URLStreamHandlerProvider;
import java.util.ListResourceBundle;
import java.util.Locale;
import java.util.ResourceBundle;
import java.util.ServiceLoader;
import java.util.spi.AbstractResourceBundleProvider;
import java.util.spi.ResourceBundleControlProvider;
import java.util.spi.ResourceBundleProvider;
import java.util.stream.Stream;

public class SpiProviders {
    public static class Messages extends ListResourceBundle {
        public Messages() { }
        @Override
        protected Object[][] getContents() {
            return new Object[][] { { "greeting", "hello" }, { "farewell", "bye" } };
        }
    }

    public static class Messages_fr extends ListResourceBundle {
        public Messages_fr() { }
        @Override
        protected Object[][] getContents() {
            return new Object[][] { { "greeting", "bonjour" } };
        }
    }

    static class ClassProvider extends AbstractResourceBundleProvider {
        ClassProvider() { super("java.class"); }
    }

    static class BothProvider extends AbstractResourceBundleProvider {
        BothProvider() { super("java.properties", "java.class"); }
        @Override
        protected String toBundleName(String baseName, Locale locale) {
            String n = super.toBundleName(baseName, locale);
            return n;
        }
    }

    static class PropertiesProvider extends AbstractResourceBundleProvider { }

    static <S> String count(Class<S> service) {
        long n = 0;
        for (S s : ServiceLoader.load(service)) n++;
        long m = ServiceLoader.load(service).stream().count();
        boolean first = ServiceLoader.load(service).findFirst().isPresent();
        return service.getSimpleName() + ": " + n + " " + m + " " + first;
    }

    public static void main(String[] args) throws Exception {
        System.out.println(count(ResourceBundleProvider.class));
        System.out.println(count(ResourceBundleControlProvider.class));
        System.out.println(count(InetAddressResolverProvider.class));
        System.out.println(count(URLStreamHandlerProvider.class));

        String base = SpiProviders.class.getName() + "$Messages";
        ResourceBundleProvider cp = new ClassProvider();
        ResourceBundle root = cp.getBundle(base, Locale.ROOT);
        System.out.println("class format: " + root.getString("greeting") + " " + root.keySet().size());
        ResourceBundle fr = cp.getBundle(base, Locale.FRENCH);
        System.out.println("class format, fr: " + fr.getString("greeting"));
        System.out.println("class format, de: " + cp.getBundle(base, Locale.GERMAN));
        System.out.println("class format, no class: " + cp.getBundle(base + "Missing", Locale.ROOT));
        System.out.println("both formats: " + new BothProvider().getBundle(base, Locale.ROOT).getString("farewell"));
        System.out.println("properties format, no resource: " + new PropertiesProvider().getBundle(base, Locale.ROOT));
        System.out.println("properties format, a URL name: " + new PropertiesProvider().getBundle("http://x/y", Locale.ROOT));
        try {
            new AbstractResourceBundleProvider("java.xml") { };
        } catch (IllegalArgumentException e) {
            System.out.println("bad format: " + e.getMessage());
        }
        try {
            new AbstractResourceBundleProvider(new String[0]) { };
        } catch (IllegalArgumentException e) {
            System.out.println("no format: " + e.getMessage());
        }

        ResourceBundleControlProvider rbcp = baseName -> baseName.startsWith("x.")
            ? ResourceBundle.Control.getNoFallbackControl(ResourceBundle.Control.FORMAT_CLASS) : null;
        System.out.println("control provider: " + (rbcp.getControl("x.y") != null) + " " + rbcp.getControl("y"));

        URLStreamHandlerProvider up = new URLStreamHandlerProvider() {
            @Override
            public URLStreamHandler createURLStreamHandler(String protocol) {
                return null;
            }
        };
        System.out.println("URLStreamHandlerProvider: factory=" + (up instanceof URLStreamHandlerFactory)
                           + " handler=" + up.createURLStreamHandler("custom"));

        InetAddressResolverProvider ip = new InetAddressResolverProvider() {
            @Override
            public InetAddressResolver get(Configuration configuration) {
                return new InetAddressResolver() {
                    @Override
                    public Stream<InetAddress> lookupByName(String host, LookupPolicy policy) {
                        return Stream.empty();
                    }
                    @Override
                    public String lookupByAddress(byte[] addr) {
                        return "host-" + addr.length;
                    }
                };
            }
            @Override
            public String name() {
                return "test resolver";
            }
        };
        InetAddressResolver res = ip.get(null);
        System.out.println("InetAddressResolverProvider: " + ip.name() + " " + res.lookupByAddress(new byte[4]) + " "
                           + res.lookupByName("x", InetAddressResolver.LookupPolicy.of(InetAddressResolver.LookupPolicy.IPV4)).count());
        System.out.println("Configuration: interface=" + InetAddressResolverProvider.Configuration.class.isInterface()
                           + " declared by " + InetAddressResolverProvider.Configuration.class.getDeclaringClass().getSimpleName());
    }
}
