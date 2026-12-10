/*
 * Arbace (overlay/jdk, doc/go/JAVA-BASE.md, "As built: JB1"): jrt's own java.util.spi.AbstractResourceBundleProvider
 * for the Go build. jdk26u's (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/java/util/spi/AbstractResourceBundleProvider.java) loads a bundle from the provider's
 * module: the class format by Class.forName(Module, String) and ResourceBundle's access (SharedSecrets'
 * JavaUtilResourceBundleAccess.newResourceBundle), the properties format by Module.getResourceAsStream, and tries the
 * legacy ISO language codes' other bundle name (sun.util.resources.Bundles.toOtherBundleName). The Go build has no
 * modules to load from (every class in one world, jrt's Module hand-written without getResourceAsStream) and jrt's own
 * ResourceBundle has neither that access nor Bundles (its header). As for a provider in the unnamed module, whose
 * module's loader is its class's: the class format is Class.forName(name, false, the provider's class loader) and the
 * bundle made by its public no-argument constructor (ResourceBundleProviderHelper.newResourceBundle's rule: none
 * public, null; its exceptions as there, the InvocationTargetException thrown unchecked), the properties format the resource of the provider's class by its absolute
 * name. No other bundle name is tried. The constructors, toBundleName, getBundle's order of the formats and
 * toResourceName are jdk26u's.
 * jdk26u's text: Copyright (c) 2015, 2024, Oracle and/or its affiliates, GPL 2 with the Classpath Exception
 * (LICENSE.md); the rest Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.util.spi;

import java.io.IOException;
import java.io.InputStream;
import java.io.UncheckedIOException;
import java.lang.reflect.Constructor;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Modifier;
import java.util.Locale;
import java.util.PropertyResourceBundle;
import java.util.ResourceBundle;

/**
 * {@code AbstractResourceBundleProvider} is an abstract class that provides
 * the basic support for a provider implementation class for
 * {@link ResourceBundleProvider}.
 *
 * @since 9
 */
public abstract class AbstractResourceBundleProvider implements ResourceBundleProvider {
    private static final String FORMAT_CLASS = "java.class";
    private static final String FORMAT_PROPERTIES = "java.properties";

    private final String[] formats;

    /**
     * Constructs an {@code AbstractResourceBundleProvider} with the
     * "java.properties" format. This constructor is equivalent to
     * {@code AbstractResourceBundleProvider("java.properties")}.
     */
    protected AbstractResourceBundleProvider() {
        this(FORMAT_PROPERTIES);
    }

    /**
     * Constructs an {@code AbstractResourceBundleProvider} with the specified
     * {@code formats}.
     *
     * @param formats the formats to be used for loading resource bundles
     * @throws NullPointerException if the given {@code formats} is null
     * @throws IllegalArgumentException if the given {@code formats} is not
     *         "java.class" or "java.properties".
     */
    protected AbstractResourceBundleProvider(String... formats) {
        this.formats = formats.clone();  // defensive copy
        if (this.formats.length == 0) {
            throw new IllegalArgumentException("empty formats");
        }
        for (String f : this.formats) {
            if (!FORMAT_CLASS.equals(f) && !FORMAT_PROPERTIES.equals(f)) {
                throw new IllegalArgumentException(f);
            }
        }
    }

    /**
     * Returns the bundle name for the given {@code baseName} and {@code
     * locale} that this provider provides.
     *
     * @param baseName the base name of the resource bundle, a fully qualified
     *                 class name
     * @param locale   the locale for which the resource bundle should be loaded
     * @return the bundle name for the resource bundle
     */
    protected String toBundleName(String baseName, Locale locale) {
        return ResourceBundle.Control.getControl(ResourceBundle.Control.FORMAT_DEFAULT)
            .toBundleName(baseName, locale);
    }

    /**
     * Returns a {@code ResourceBundle} for the given {@code baseName} and
     * {@code locale}.
     *
     * @param baseName the base bundle name of the resource bundle, a fully
     *                 qualified class name.
     * @param locale   the locale for which the resource bundle should be instantiated
     * @return {@code ResourceBundle} of the given {@code baseName} and
     *         {@code locale}, or {@code null} if no resource bundle is found
     * @throws NullPointerException if {@code baseName} or {@code locale} is
     *         {@code null}
     * @throws UncheckedIOException if any IO exception occurred during resource
     *         bundle loading
     */
    @Override
    public ResourceBundle getBundle(String baseName, Locale locale) {
        String bundleName = toBundleName(baseName, locale);
        ResourceBundle bundle = null;

        for (String format : formats) {
            try {
                if (FORMAT_CLASS.equals(format)) {
                    bundle = loadResourceBundle(bundleName);
                } else if (FORMAT_PROPERTIES.equals(format)) {
                    bundle = loadPropertyResourceBundle(bundleName);
                }
                if (bundle != null) {
                    break;
                }
            } catch (IOException e) {
                throw new UncheckedIOException(e);
            }
        }
        return bundle;
    }

    /** The class format: the bundle class of the provider's loader, made by its public no-argument constructor. */
    private ResourceBundle loadResourceBundle(String bundleName) {
        Class<?> c;
        try {
            c = Class.forName(bundleName, false, getClass().getClassLoader());
        } catch (ClassNotFoundException | LinkageError e) {
            return null;
        }
        if (!ResourceBundle.class.isAssignableFrom(c)) {
            return null;
        }
        try {
            Constructor<?> ctor = c.getConstructor();
            if (!Modifier.isPublic(ctor.getModifiers())) {
                return null;
            }
            try {
                return (ResourceBundle) ctor.newInstance((Object[]) null);
            } catch (InvocationTargetException e) {
                uncheckedThrow(e);
            } catch (InstantiationException | IllegalAccessException e) {
                throw new InternalError(e);
            }
        } catch (NoSuchMethodException e) {
            throw new InternalError(e);
        }
        return null;
    }

    /** jdk26u's ResourceBundle.uncheckedThrow: t thrown as it is, checked or not. */
    @SuppressWarnings("unchecked")
    private static <T extends Throwable> void uncheckedThrow(Throwable t) throws T {
        if (t != null)
            throw (T) t;
        else
            throw new Error("Unknown Exception");
    }

    /** The properties format: the resource of the provider's class, by its absolute name. */
    private ResourceBundle loadPropertyResourceBundle(String bundleName) throws IOException {
        String resourceName = toResourceName(bundleName, "properties");
        if (resourceName == null) {
            return null;
        }

        InputStream stream = getClass().getResourceAsStream("/" + resourceName);
        if (stream != null) {
            try (stream) {
                return new PropertyResourceBundle(stream);
            }
        } else {
            return null;
        }
    }

    private static String toResourceName(String bundleName, String suffix) {
        if (bundleName.contains("://")) {
            return null;
        }
        StringBuilder sb = new StringBuilder(bundleName.length() + 1 + suffix.length());
        sb.append(bundleName.replace('.', '/')).append('.').append(suffix);
        return sb.toString();
    }

}
