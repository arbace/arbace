/*
 * Arbace (overlay/jdk, doc/go/JRT-NOTES.md "Resources by URL"): java.net.URLClassLoader of the
 * Go build. A class is found by name in the closed world through the parent; findClass defines one
 * from a class file in the loader's URLs as the JDK's does, an interpreted class (defineClass from
 * bytes, JD3; queue 622, JB5). Resources are found as the JDK's finds them: the parent first,
 * then the loader's URLs in order, a file: URL ending with / a directory (as the JDK's
 * URLClassPath.FileLoader: jdk.internal.jrt.ClassPathResources.inDirectory). Deviations from jdk26u's
 * (src/java.base/share/classes/java/net/URLClassLoader.java, whose public API this keeps): the
 * superclass is ClassLoader (SecureClassLoader is outside the world: getPermissions is declared
 * here, and a class is defined without a CodeSource); jar URLs and other protocols find nothing;
 * getResource and getResources are declared here, the Go build's ClassLoader having none of its own.
 * findClass, getAndVerifyPackage, definePackage(String, Manifest, URL), isSealed and getPermissions
 * are transcribed from jdk26u at baf63fb (that file, Copyright (c) 1997, 2025, Oracle and/or its
 * affiliates, under the GNU General Public License version 2 with the Classpath Exception,
 * LICENSE.md), the manifest's attributes read by Manifest.getAttributes where jdk26u asks
 * JavaUtilJarAccess.getTrustedAttributes (the same entries; its copy is not needed here), and
 * ClassLoader's defineClass and 8-argument definePackage called as super's (jrt's ClassLoader is
 * hand-written and its class interface does not declare them; defineClass is final, so only a
 * subclass's own override of that definePackage, which jdk26u would call, is not called). The rest
 * is Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.net;

import java.io.Closeable;
import java.io.IOException;
import java.io.InputStream;
import java.security.CodeSource;
import java.security.PermissionCollection;
import java.security.Permissions;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Enumeration;
import java.util.List;
import java.util.Objects;
import java.util.jar.Attributes;
import java.util.jar.Attributes.Name;
import java.util.jar.Manifest;
import jdk.internal.jrt.ClassPathResources;

/** A class loader of URLs: its classes defined from class files, and its resources. */
public class URLClassLoader extends ClassLoader implements Closeable {

    private final List<URL> urls = new ArrayList<>();
    private final String name;
    private boolean closed;

    public URLClassLoader(URL[] urls, ClassLoader parent) {
        this(null, urls, parent);
    }

    public URLClassLoader(URL[] urls) {
        this(null, urls, ClassLoader.getSystemClassLoader());
    }

    public URLClassLoader(URL[] urls, ClassLoader parent, URLStreamHandlerFactory factory) {
        this(null, urls, parent);
    }

    public URLClassLoader(String name, URL[] urls, ClassLoader parent) {
        super(parent);
        this.name = name;
        for (URL u : urls) {
            if (u == null)
                throw new NullPointerException();
            this.urls.add(u);
        }
    }

    public URLClassLoader(String name, URL[] urls, ClassLoader parent, URLStreamHandlerFactory factory) {
        this(name, urls, parent);
    }

    public static URLClassLoader newInstance(URL[] urls, ClassLoader parent) {
        return new URLClassLoader(urls, parent);
    }

    public static URLClassLoader newInstance(URL[] urls) {
        return new URLClassLoader(urls);
    }

    /** The loader's name, or null. */
    @Override
    public String getName() {
        return name;
    }

    /** The URLs, in search order. */
    public URL[] getURLs() {
        synchronized (urls) {
            return urls.toArray(new URL[0]);
        }
    }

    /**
     * Appends url to the URLs searched: ignored when null, once closed, or when the list holds it already (as
     * jdk26u's URLClassPath.addURL: "If the URL specified is null or is already in the list of URLs, ... then
     * invoking this method has no effect").
     */
    protected void addURL(URL url) {
        synchronized (urls) {
            if (url != null && !closed && !urls.contains(url))
                urls.add(url);
        }
    }

    /** Closes the loader: its URLs are no longer searched. */
    @Override
    public void close() throws IOException {
        synchronized (urls) {
            closed = true;
        }
    }

    /**
     * Finds and defines the class of binary name name from the loader's URLs, as jdk26u's: the class
     * file NAME.class (the name's dots as slashes) in the URLs, as findResource finds it, its package
     * defined first when this loader has not (no manifest outside a jar: definePackage with no
     * specification, implementation or seal; getAndVerifyPackage's sealing check), then the class
     * defined from its bytes (an interpreted class in the Go build, JD3). ClassNotFoundException
     * when no URL holds it, or with the IOException as its cause when it does not read.
     */
    protected Class<?> findClass(final String name) throws ClassNotFoundException {
        String path = name.replace('.', '/').concat(".class");
        URL res = findResource(path);
        if (res != null) {
            try {
                return defineClass(name, res);
            } catch (IOException e) {
                throw new ClassNotFoundException(name, e);
            }
        }
        throw new ClassNotFoundException(name);
    }

    /*
     * Retrieve the package using the specified package name.
     * If non-null, verify the package using the specified code
     * source and manifest.
     */
    private Package getAndVerifyPackage(String pkgname,
                                        Manifest man, URL url) {
        Package pkg = getDefinedPackage(pkgname);
        if (pkg != null) {
            // Package found, so check package sealing.
            if (pkg.isSealed()) {
                // Verify that code source URL is the same.
                if (!pkg.isSealed(url)) {
                    throw new SecurityException(
                        "sealing violation: package " + pkgname + " is sealed");
                }
            } else {
                // Make sure we are not attempting to seal the package
                // at this code source URL.
                if ((man != null) && isSealed(pkgname, man)) {
                    throw new SecurityException(
                        "sealing violation: can't seal package " + pkgname +
                        ": already loaded");
                }
            }
        }
        return pkg;
    }

    /*
     * jdk26u's defineClass(String, Resource) for a class file of a directory URL (no manifest, no
     * signers): the package, then the class from the file's bytes.
     */
    private Class<?> defineClass(String name, URL res) throws IOException {
        int i = name.lastIndexOf('.');
        if (i != -1) {
            String pkgname = name.substring(0, i);
            // Check if package already loaded.
            if (getAndVerifyPackage(pkgname, null, res) == null) {
                try {
                    super.definePackage(pkgname, null, null, null, null, null, null, null);
                } catch (IllegalArgumentException iae) {
                    // parallel-capable class loaders: re-verify in case of a
                    // race condition
                    if (getAndVerifyPackage(pkgname, null, res) == null) {
                        // Should never happen
                        throw new AssertionError("Cannot find package " +
                                                 pkgname);
                    }
                }
            }
        }
        byte[] b;
        try (InputStream in = res.openStream()) {
            b = in.readAllBytes();
        }
        return super.defineClass(name, b, 0, b.length);
    }

    /**
     * Defines a new package by name in this URLClassLoader, its version and sealing information
     * from the manifest's attributes: the package's entry (NAME/, the dots as slashes), then the
     * main attributes; a sealed package is sealed at url. IllegalArgumentException when this
     * loader has defined the package already.
     */
    protected Package definePackage(String name, Manifest man, URL url) {
        String specTitle = null, specVersion = null, specVendor = null;
        String implTitle = null, implVersion = null, implVendor = null;
        String sealed = null;
        URL sealBase = null;

        Attributes attr = man.getAttributes(name.replace('.', '/').concat("/"));
        if (attr != null) {
            specTitle   = attr.getValue(Name.SPECIFICATION_TITLE);
            specVersion = attr.getValue(Name.SPECIFICATION_VERSION);
            specVendor  = attr.getValue(Name.SPECIFICATION_VENDOR);
            implTitle   = attr.getValue(Name.IMPLEMENTATION_TITLE);
            implVersion = attr.getValue(Name.IMPLEMENTATION_VERSION);
            implVendor  = attr.getValue(Name.IMPLEMENTATION_VENDOR);
            sealed      = attr.getValue(Name.SEALED);
        }
        attr = man.getMainAttributes();
        if (attr != null) {
            if (specTitle == null) {
                specTitle = attr.getValue(Name.SPECIFICATION_TITLE);
            }
            if (specVersion == null) {
                specVersion = attr.getValue(Name.SPECIFICATION_VERSION);
            }
            if (specVendor == null) {
                specVendor = attr.getValue(Name.SPECIFICATION_VENDOR);
            }
            if (implTitle == null) {
                implTitle = attr.getValue(Name.IMPLEMENTATION_TITLE);
            }
            if (implVersion == null) {
                implVersion = attr.getValue(Name.IMPLEMENTATION_VERSION);
            }
            if (implVendor == null) {
                implVendor = attr.getValue(Name.IMPLEMENTATION_VENDOR);
            }
            if (sealed == null) {
                sealed = attr.getValue(Name.SEALED);
            }
        }
        if ("true".equalsIgnoreCase(sealed)) {
            sealBase = url;
        }
        return super.definePackage(name, specTitle, specVersion, specVendor,
                             implTitle, implVersion, implVendor, sealBase);
    }

    /*
     * Returns true if the specified package name is sealed according to the
     * given manifest.
     */
    private boolean isSealed(String name, Manifest man) {
        Attributes attr = man.getAttributes(name.replace('.', '/').concat("/"));
        String sealed = null;
        if (attr != null) {
            sealed = attr.getValue(Name.SEALED);
        }
        if (sealed == null) {
            if ((attr = man.getMainAttributes()) != null) {
                sealed = attr.getValue(Name.SEALED);
            }
        }
        return "true".equalsIgnoreCase(sealed);
    }

    /**
     * The permissions of a class of codesource: none, as jdk26u's (the security manager is gone:
     * an empty Permissions). NullPointerException for a null codesource.
     */
    protected PermissionCollection getPermissions(CodeSource codesource) {
        Objects.requireNonNull(codesource);
        return new Permissions();
    }

    /** The resource in this loader's URLs, or null. */
    public URL findResource(String name) {
        for (URL base : getURLs()) {
            URL u = inURL(base, name);
            if (u != null)
                return u;
        }
        return null;
    }

    /** The resources in this loader's URLs. */
    public Enumeration<URL> findResources(String name) throws IOException {
        List<URL> found = new ArrayList<>();
        for (URL base : getURLs()) {
            URL u = inURL(base, name);
            if (u != null)
                found.add(u);
        }
        return Collections.enumeration(found);
    }

    private URL inURL(URL base, String name) {
        synchronized (urls) {
            if (closed)
                return null;
        }
        if ("file".equals(base.getProtocol()) && base.getFile().endsWith("/"))
            return ClassPathResources.inDirectory(base, name);
        return null;
    }

    /** ClassLoader.getResource: the parent's (or the class path's), else findResource. */
    public URL getResource(String name) {
        ClassLoader parent = getParent();
        URL url = parent == null ? null : ClassPathResources.getResource(parent, name);
        if (url == null)
            url = findResource(name);
        return url;
    }

    /** ClassLoader.getResources: the parent's, then findResources'. */
    public Enumeration<URL> getResources(String name) throws IOException {
        List<URL> all = new ArrayList<>();
        ClassLoader parent = getParent();
        if (parent != null)
            all.addAll(Collections.list(ClassPathResources.getResources(parent, name)));
        all.addAll(Collections.list(findResources(name)));
        return Collections.enumeration(all);
    }

    /** The resource's stream, as getResource finds it, or null. */
    public InputStream getResourceAsStream(String name) {
        URL url = getResource(name);
        try {
            return url == null ? null : url.openStream();
        } catch (IOException e) {
            return null;
        }
    }
}
