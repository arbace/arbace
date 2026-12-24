/*
 * jrt's own java.util.ResourceBundle for the Go build (doc/go/JRT-NOTES.md, "Time" and "Text
 * and locales", "Bundles in the java.properties format"). Its lookups (getObject, containsKey,
 * keySet, handleKeySet and the key set's computation), its Control's formats, candidate locales
 * (createCandidateList, getDefaultList), fallback locale and bundle names, and the default
 * Control's newBundle0 for its two formats (the java.properties format's resource name,
 * toResourceName0's refusal of a name with "://", and the bundle read from the resource's stream
 * by PropertyResourceBundle), and since queue 622 (JB5) getBundle's loading with a Control
 * (getBundleImpl, findBundle, loadBundle, checkList, throwMissingResourceException, CacheKey's
 * setCause), clearCache, Control's newBundle, newBundle0, needsReload and toResourceName0, and
 * Bundles.toOtherBundleName (sun/util/resources/Bundles.java) are transcribed from openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/java/util/ResourceBundle.java, Copyright (c) Oracle and/or its
 * affiliates, under the GNU General Public License version 2 with the Classpath Exception
 * (LICENSE.md); the rest is Arbace's own.
 */
package java.util;

/**
 * java.util.ResourceBundle for the Go build: a bundle's lookups through its parent chain, as
 * the JDK's, for the bundles the Go build has as classes (the CLDR locale data of java.base,
 * and of jdk.localedata, which jrt's locale providers chain themselves), and Control's
 * candidate locales, which the providers use. getBundle(baseName) and getBundle(baseName,
 * locale) find a bundle name's bundle in the default Control's two formats, in its order: the
 * java.class format, the world's classes (j2g translates every concrete ResourceBundle
 * subclass's public no-argument constructor, which Class.forName and reflection reach; javac's
 * messages, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN2"), else the java.properties
 * format, the resource NAME.properties (the bundle name's dots as slashes) of the program's class
 * path (its embedded resources, then ARBACE_PATH: Class.getResourceAsStream's absolute name, as
 * the JDK's newBundle asks the caller's loader for the resource) read by PropertyResourceBundle; each
 * format's class or resource the world does not hold is then asked of the loader given, else of the
 * caller's (a class file's program: its bundles are its class path's, jvm-lookup-1224)
 * (Xerces' messages, a library's or a program's own bundles); by the candidate and fallback
 * locales as the JDK's getBundle searches them, and chain them, each with its locale and base
 * name (getLocale, getBaseBundleName). The getBundle overloads with a Control load through it as
 * the JDK's (its formats, candidate and fallback locales, newBundle, time to live), from the
 * loader (the caller's: the application loader, there being no modules); Control's newBundle and
 * needsReload are the JDK's, from the loader's classes and resources (the module checks of a
 * named module's bundle class left out: the Go build's classes are of no named module). There is
 * no cache: every getBundle loads its bundles anew (the JDK's returns the cached instance until it
 * expires), so clearCache has none to remove. Not here: the module overloads (JB3).
 */
public abstract class ResourceBundle {
    /** The parent bundle, consulted by getObject when this bundle has no value for a key. */
    protected ResourceBundle parent = null;

    private volatile Set<String> handleKeys;

    /** The locale of the bundle as getBundle loaded it, or null. */
    private volatile Locale locale = null;

    /** The base name of the bundle as getBundle loaded it, or null. */
    private volatile String name;

    /** Sole constructor. */
    public ResourceBundle() {
    }

    /** The base name of the bundle: getBundle's, null for a bundle it did not load. */
    public String getBaseBundleName() {
        return name;
    }

    public final String getString(String key) {
        return (String) getObject(key);
    }

    public final String[] getStringArray(String key) {
        return (String[]) getObject(key);
    }

    public final Object getObject(String key) {
        Object obj = handleGetObject(key);
        if (obj == null) {
            if (parent != null) {
                obj = parent.getObject(key);
            }
            if (obj == null) {
                throw new MissingResourceException("Can't find resource for bundle "
                                                   + this.getClass().getName()
                                                   + ", key " + key,
                                                   this.getClass().getName(),
                                                   key);
            }
        }
        return obj;
    }

    /** The locale of the bundle: the candidate locale getBundle loaded it for, null for a bundle it did not load. */
    public Locale getLocale() {
        return locale;
    }

    protected void setParent(ResourceBundle parent) {
        this.parent = parent;
    }

    /** The bundle of baseName for the default locale (getBundle(String, Locale)). */
    public static final ResourceBundle getBundle(String baseName) {
        return getBundle(baseName, Locale.getDefault());
    }

    /**
     * The bundle of baseName for locale (getBundle(String, Locale)), loader asked for what the world's
     * class registry and resources do not hold (F5: java.util.logging's Logger and LogRecord call this form).
     */
    public static ResourceBundle getBundle(String baseName, Locale locale, ClassLoader loader) {
        Objects.requireNonNull(loader);
        return getBundle0(baseName, locale, loader);
    }

    /**
     * The defining loader of getBundle's caller (the JDK's getLoader of Reflection.getCallerClass), java.util.logging's
     * callers behind it (Logger gives the JDK's getBundle its own caller's module), or the system class loader
     * for a caller with none.
     */
    private static ClassLoader callerLoader() {
        Class<?> caller = StackWalker.getInstance(StackWalker.Option.RETAIN_CLASS_REFERENCE).walk(s -> {
            Iterator<StackWalker.StackFrame> frames = s.iterator();
            while (frames.hasNext()) {
                Class<?> c = frames.next().getDeclaringClass();
                if (c != null && c != ResourceBundle.class && !c.getName().startsWith("java.util.logging.")) {
                    return c;
                }
            }
            return null;
        });
        ClassLoader loader = caller == null ? null : caller.getClassLoader();
        return loader == null ? ClassLoader.getSystemClassLoader() : loader;
    }

    /**
     * The bundle of baseName for locale, as the JDK's getBundle finds it with the default
     * Control: for the locale, then for each fallback locale, the bundles of the candidate
     * locales' bundle names (newBundle), the first found holding the others found after it as its parents;
     * a base bundle alone (Locale.ROOT's) is the result only when no fallback finds more.
     */
    public static final ResourceBundle getBundle(String baseName, Locale locale) {
        return getBundle0(baseName, locale, callerLoader());
    }

    private static ResourceBundle getBundle0(String baseName, Locale locale, ClassLoader loader) {
        Objects.requireNonNull(baseName);
        Objects.requireNonNull(locale);
        Control control = Control.INSTANCE;
        ResourceBundle baseBundle = null;
        for (Locale target = locale; target != null; target = control.getFallbackLocale(baseName, target)) {
            List<Locale> candidates = control.getCandidateLocales(baseName, target);
            ResourceBundle bundle = null;
            ResourceBundle last = null;
            Locale found = null;
            for (Locale l : candidates) {
                ResourceBundle b = newBundle(control.toBundleName(baseName, l), loader);
                if (b == null) {
                    continue;
                }
                b.name = baseName;
                b.locale = l;
                if (bundle == null) {
                    bundle = b;
                    found = l;
                } else {
                    last.setParent(b);
                }
                last = b;
            }
            if (bundle != null) {
                boolean isBaseBundle = Locale.ROOT.equals(found);
                if (!isBaseBundle || found.equals(locale)
                        || (candidates.size() == 1 && found.equals(candidates.get(0)))) {
                    return bundle;
                }
                if (baseBundle == null) {
                    baseBundle = bundle;
                }
            }
        }
        if (baseBundle == null) {
            throw new MissingResourceException("Can't find bundle for base name " + baseName
                                               + ", locale " + locale,
                                               baseName + "_" + locale, "");
        }
        return baseBundle;
    }

    /** The bundle of baseName for the default locale, loaded through control (the caller's loader). */
    public static final ResourceBundle getBundle(String baseName, Control control) {
        return getBundleImpl(baseName, Locale.getDefault(), ClassLoader.getSystemClassLoader(), control);
    }

    /** The bundle of baseName for targetLocale, loaded through control (the caller's loader). */
    public static final ResourceBundle getBundle(String baseName, Locale targetLocale, Control control) {
        return getBundleImpl(baseName, targetLocale, ClassLoader.getSystemClassLoader(), control);
    }

    /** The bundle of baseName for targetLocale, loaded through control from loader. */
    public static ResourceBundle getBundle(String baseName, Locale targetLocale,
                                           ClassLoader loader, Control control) {
        if (loader == null || control == null) {
            throw new NullPointerException();
        }
        return getBundleImpl(baseName, targetLocale, loader, control);
    }

    /**
     * jdk26u's getBundleImpl without its cache: for the target locale, then each fallback locale,
     * the candidate locales' bundles (findBundle), the first found the result unless it is the
     * base bundle of another locale, kept until no fallback finds more.
     */
    private static ResourceBundle getBundleImpl(String baseName, Locale locale,
                                                ClassLoader loader, Control control) {
        if (locale == null || control == null) {
            throw new NullPointerException();
        }
        Objects.requireNonNull(baseName);
        Throwable[] cause = new Throwable[1];
        ResourceBundle bundle = null;

        boolean isKnownControl = (control == Control.INSTANCE) ||
                                   (control instanceof SingleFormatControl);
        List<String> formats = control.getFormats(baseName);
        if (!isKnownControl && !checkList(formats)) {
            throw new IllegalArgumentException("Invalid Control: getFormats");
        }

        ResourceBundle baseBundle = null;
        for (Locale targetLocale = locale;
             targetLocale != null;
             targetLocale = control.getFallbackLocale(baseName, targetLocale)) {
            List<Locale> candidateLocales = control.getCandidateLocales(baseName, targetLocale);
            if (!isKnownControl && !checkList(candidateLocales)) {
                throw new IllegalArgumentException("Invalid Control: getCandidateLocales");
            }

            bundle = findBundle(baseName, loader, candidateLocales, formats, 0, control, baseBundle, cause);

            // If the loaded bundle is the base bundle and exactly for the
            // requested locale or the only candidate locale, then take the
            // bundle as the resulting one. If the loaded bundle is the base
            // bundle, it's put on hold until we finish processing all
            // fallback locales.
            if (bundle != null) {
                boolean isBaseBundle = Locale.ROOT.equals(bundle.locale);
                if (!isBaseBundle || bundle.locale.equals(locale)
                    || (candidateLocales.size() == 1
                        && bundle.locale.equals(candidateLocales.get(0)))) {
                    break;
                }

                // If the base bundle has been loaded, keep the reference in
                // baseBundle so that we can avoid any redundant loading in case
                // the control specify not to cache bundles.
                if (isBaseBundle && baseBundle == null) {
                    baseBundle = bundle;
                }
            }
        }

        if (bundle == null) {
            if (baseBundle == null) {
                throwMissingResourceException(baseName, locale, cause[0]);
            }
            bundle = baseBundle;
        }
        return bundle;
    }

    /**
     * Checks if the given {@code List} is not null, not empty,
     * not having null in its elements.
     */
    private static boolean checkList(List<?> a) {
        boolean valid = (a != null && !a.isEmpty());
        if (valid) {
            int size = a.size();
            for (int i = 0; valid && i < size; i++) {
                valid = (a.get(i) != null);
            }
        }
        return valid;
    }

    /**
     * jdk26u's findBundle without its cache: the bundle of candidate index, its parent the bundle of
     * the candidates after it; the control's time to live asked of each, as the JDK's cache asks it
     * (an invalid one IllegalArgumentException).
     */
    private static ResourceBundle findBundle(String baseName, ClassLoader loader,
                                             List<Locale> candidateLocales,
                                             List<String> formats,
                                             int index,
                                             Control control,
                                             ResourceBundle baseBundle,
                                             Throwable[] cause) {
        Locale targetLocale = candidateLocales.get(index);
        ResourceBundle parent = null;
        if (index != candidateLocales.size() - 1) {
            parent = findBundle(baseName, loader, candidateLocales, formats, index + 1,
                                control, baseBundle, cause);
        } else if (baseBundle != null && Locale.ROOT.equals(targetLocale)) {
            return baseBundle;
        }

        ResourceBundle bundle = loadBundle(baseName, targetLocale, loader, formats, control, cause);
        checkTimeToLive(control, baseName, targetLocale);
        if (bundle != null) {
            if (bundle.parent == null) {
                bundle.setParent(parent);
            }
            bundle.locale = targetLocale;
            return bundle;
        }
        return parent;
    }

    /** The bundle of the first format control.newBundle finds, or null; an exception it throws kept as the cause. */
    private static ResourceBundle loadBundle(String baseName, Locale targetLocale, ClassLoader loader,
                                             List<String> formats, Control control, Throwable[] cause) {
        ResourceBundle bundle = null;
        for (String format : formats) {
            try {
                // ResourceBundle.Control.newBundle may be overridden
                bundle = control.newBundle(baseName, targetLocale, format, loader, false);
            } catch (LinkageError | Exception error) {
                // CacheKey.setCause: the first, unless a ClassNotFoundException
                if (cause[0] == null || cause[0] instanceof ClassNotFoundException) {
                    cause[0] = error;
                }
            }
            if (bundle != null) {
                bundle.name = baseName;
                bundle.locale = targetLocale;
                break;
            }
        }
        return bundle;
    }

    /** setExpirationTime's check of the control's time to live (the cache's, which is not here). */
    private static void checkTimeToLive(Control control, String baseName, Locale locale) {
        long ttl = control.getTimeToLive(baseName, locale);
        if (ttl < Control.TTL_NO_EXPIRATION_CONTROL) {
            throw new IllegalArgumentException("Invalid Control: TTL=" + ttl);
        }
    }

    private static void throwMissingResourceException(String baseName,
                                                      Locale locale,
                                                      Throwable cause) {
        // If the cause is a MissingResourceException, avoid creating
        // a long chain. (6355009)
        if (cause instanceof MissingResourceException) {
            cause = null;
        }
        throw new MissingResourceException("Can't find bundle for base name "
                                           + baseName + ", locale " + locale,
                                           baseName + "_" + locale, // className
                                           "",                      // key
                                           cause);
    }

    /**
     * Removes the bundles the caller's module loaded from the cache: the Go build's getBundle
     * caches none, so there is none to remove.
     */
    public static final void clearCache() {
    }

    /**
     * Removes the bundles loader loaded from the cache: none, as for clearCache().
     * NullPointerException for a null loader.
     */
    public static final void clearCache(ClassLoader loader) {
        Objects.requireNonNull(loader);
    }

    /**
     * A new bundle of bundle name, or null, as the default Control's newBundle tries its formats
     * (FORMAT_DEFAULT), the next when one finds none or fails: the java.class format, a class of
     * the name that is a bundle with a public no-argument constructor; then the java.properties
     * format, the resource toResourceName(name, "properties") of the program's class path read
     * into a PropertyResourceBundle (null for a name with "://", as toResourceName0, for no such
     * resource, and for one that does not read: an IOException, or Properties.load's
     * IllegalArgumentException of a malformed Unicode escape, which the JDK's getBundle catches too).
     * The class is found without its initialization, as newBundle0's loader.loadClass finds it: a
     * class of the name that is no bundle is left uninitialized (review-1206); a bundle class is
     * initialized by its construction. What the world does not hold, loader's class or resource.
     */
    private static ResourceBundle newBundle(String name, ClassLoader loader) {
        Class<?> c = null;
        try {
            c = Class.forName(name, false, null);
        } catch (ClassNotFoundException | LinkageError e) {
            try {
                c = loader.loadClass(name);
            } catch (ClassNotFoundException | LinkageError e2) {
            }
        }
        if (c != null && ResourceBundle.class.isAssignableFrom(c)) {
            try {
                return (ResourceBundle) c.getConstructor().newInstance();
            } catch (ReflectiveOperationException e) {
            }
        }
        if (name.contains("://")) {
            return null;
        }
        String resourceName = Control.INSTANCE.toResourceName(name, "properties");
        java.io.InputStream stream = ResourceBundle.class.getResourceAsStream("/" + resourceName);
        try {
            if (stream == null) {
                // the loader's URL: jrt's ClassLoader.getResourceAsStream reads the world's resources alone
                java.net.URL url = loader.getResource(resourceName);
                if (url == null) {
                    return null;
                }
                stream = url.openStream();
            }
            try {
                return new PropertyResourceBundle(stream);
            } finally {
                stream.close();
            }
        } catch (java.io.IOException | IllegalArgumentException e) {
            return null;
        }
    }

    protected abstract Object handleGetObject(String key);

    public abstract Enumeration<String> getKeys();

    public boolean containsKey(String key) {
        if (key == null) {
            throw new NullPointerException();
        }
        for (ResourceBundle rb = this; rb != null; rb = rb.parent) {
            if (rb.handleKeySet().contains(key)) {
                return true;
            }
        }
        return false;
    }

    public Set<String> keySet() {
        Set<String> keys = new HashSet<>();
        for (ResourceBundle rb = this; rb != null; rb = rb.parent) {
            keys.addAll(rb.handleKeySet());
        }
        return keys;
    }

    protected Set<String> handleKeySet() {
        Set<String> keys = handleKeys;
        if (keys == null) {
            keys = new HashSet<>();
            Enumeration<String> enumKeys = getKeys();
            while (enumKeys.hasMoreElements()) {
                String key = enumKeys.nextElement();
                if (handleGetObject(key) != null) {
                    keys.add(key);
                }
            }
            handleKeys = keys;
        }
        return keys;
    }

    /**
     * ResourceBundle.Control: the formats, the candidate locales, the fallback locale, the
     * bundle names and the loading (newBundle, needsReload), as the JDK's.
     */
    public static class Control {
        public static final List<String> FORMAT_DEFAULT
            = List.of("java.class", "java.properties");

        public static final List<String> FORMAT_CLASS = List.of("java.class");

        public static final List<String> FORMAT_PROPERTIES
            = List.of("java.properties");

        public static final long TTL_DONT_CACHE = -1;

        public static final long TTL_NO_EXPIRATION_CONTROL = -2;

        private static final Control INSTANCE = new Control();

        protected Control() {
        }

        public static final Control getControl(List<String> formats) {
            if (formats.equals(Control.FORMAT_PROPERTIES)) {
                return SingleFormatControl.PROPERTIES_ONLY;
            }
            if (formats.equals(Control.FORMAT_CLASS)) {
                return SingleFormatControl.CLASS_ONLY;
            }
            if (formats.equals(Control.FORMAT_DEFAULT)) {
                return Control.INSTANCE;
            }
            throw new IllegalArgumentException();
        }

        public static final Control getNoFallbackControl(List<String> formats) {
            if (formats.equals(Control.FORMAT_DEFAULT)) {
                return NoFallbackControl.NO_FALLBACK;
            }
            if (formats.equals(Control.FORMAT_PROPERTIES)) {
                return NoFallbackControl.PROPERTIES_ONLY_NO_FALLBACK;
            }
            if (formats.equals(Control.FORMAT_CLASS)) {
                return NoFallbackControl.CLASS_ONLY_NO_FALLBACK;
            }
            throw new IllegalArgumentException();
        }

        public List<String> getFormats(String baseName) {
            if (baseName == null) {
                throw new NullPointerException();
            }
            return FORMAT_DEFAULT;
        }

        public List<Locale> getCandidateLocales(String baseName, Locale locale) {
            if (baseName == null) {
                throw new NullPointerException();
            }
            return new ArrayList<>(CANDIDATES_CACHE.computeIfAbsent(locale.getBaseLocale(),
                    Control::createCandidateList));
        }

        private static final Map<sun.util.locale.BaseLocale, List<Locale>> CANDIDATES_CACHE =
            new java.util.concurrent.ConcurrentHashMap<>();

        private static List<Locale> createCandidateList(sun.util.locale.BaseLocale base) {
            String language = base.getLanguage();
            String script = base.getScript();
            String region = base.getRegion();
            String variant = base.getVariant();

            // Special handling for Norwegian
            boolean isNorwegianBokmal = false;
            boolean isNorwegianNynorsk = false;
            if (language.equals("no")) {
                if (region.equals("NO") && variant.equals("NY")) {
                    variant = "";
                    isNorwegianNynorsk = true;
                } else {
                    isNorwegianBokmal = true;
                }
            }
            if (language.equals("nb") || isNorwegianBokmal) {
                List<Locale> tmpList = getDefaultList("nb", script, region, variant);
                // Insert a locale replacing "nb" with "no" for every list entry with precedence
                List<Locale> bokmalList = new ArrayList<>();
                for (Locale l_nb : tmpList) {
                    var isRoot = l_nb.getLanguage().isEmpty();
                    var l_no = Locale.getInstance(isRoot ? "" : "no",
                            l_nb.getScript(), l_nb.getCountry(), l_nb.getVariant(), null);
                    bokmalList.add(isNorwegianBokmal ? l_no : l_nb);
                    if (isRoot) {
                        break;
                    }
                    bokmalList.add(isNorwegianBokmal ? l_nb : l_no);
                }
                return bokmalList;
            } else if (language.equals("nn") || isNorwegianNynorsk) {
                // Insert no_NO_NY, no_NO, no after nn
                List<Locale> nynorskList = getDefaultList("nn", script, region, variant);
                int idx = nynorskList.size() - 1;
                nynorskList.add(idx++, Locale.getInstance("no", "NO", "NY"));
                nynorskList.add(idx++, Locale.getInstance("no", "NO", ""));
                nynorskList.add(idx++, Locale.getInstance("no", "", ""));
                return nynorskList;
            }
            // Special handling for Chinese
            else if (language.equals("zh")) {
                if (script.isEmpty() && !region.isEmpty()) {
                    // Supply script for users who want to use zh_Hans/zh_Hant
                    // as bundle names (recommended for Java7+)
                    switch (region) {
                        case "TW", "HK", "MO" -> script = "Hant";
                        case "CN", "SG"       -> script = "Hans";
                    }
                }
            }

            return getDefaultList(language, script, region, variant);
        }

        private static List<Locale> getDefaultList(String language, String script, String region, String variant) {
            List<String> variants = null;

            if (!variant.isEmpty()) {
                variants = new ArrayList<>();
                int idx = variant.length();
                while (idx != -1) {
                    variants.add(variant.substring(0, idx));
                    idx = variant.lastIndexOf('_', --idx);
                }
            }

            List<Locale> list = new ArrayList<>();

            if (variants != null) {
                for (String v : variants) {
                    list.add(Locale.getInstance(language, script, region, v, null));
                }
            }
            if (!region.isEmpty()) {
                list.add(Locale.getInstance(language, script, region, "", null));
            }
            if (!script.isEmpty()) {
                list.add(Locale.getInstance(language, script, "", "", null));
                // Special handling for Chinese
                if (language.equals("zh")) {
                    if (region.isEmpty()) {
                        // Supply region(country) for users who still package Chinese
                        // bundles using old convention.
                        switch (script) {
                            case "Hans" -> region = "CN";
                            case "Hant" -> region = "TW";
                        }
                    }
                }

                // With script, after truncating variant, region and script,
                // start over without script.
                if (variants != null) {
                    for (String v : variants) {
                        list.add(Locale.getInstance(language, "", region, v, null));
                    }
                }
                if (!region.isEmpty()) {
                    list.add(Locale.getInstance(language, "", region, "", null));
                }
            }
            if (!language.isEmpty()) {
                list.add(Locale.getInstance(language, "", "", "", null));
            }
            // Add root locale at the end
            list.add(Locale.ROOT);

            return list;
        }

        public Locale getFallbackLocale(String baseName, Locale locale) {
            if (baseName == null) {
                throw new NullPointerException();
            }
            Locale defaultLocale = Locale.getDefault();
            return locale.equals(defaultLocale) ? null : defaultLocale;
        }

        public long getTimeToLive(String baseName, Locale locale) {
            if (baseName == null || locale == null) {
                throw new NullPointerException();
            }
            return TTL_NO_EXPIRATION_CONTROL;
        }

        public String toBundleName(String baseName, Locale locale) {
            if (locale == Locale.ROOT) {
                return baseName;
            }

            String language = locale.getLanguage();
            String script = locale.getScript();
            String country = locale.getCountry();
            String variant = locale.getVariant();

            if (language == "" && country == "" && variant == "") {
                return baseName;
            }

            StringBuilder sb = new StringBuilder(baseName);
            sb.append('_');
            if (script != "") {
                if (variant != "") {
                    sb.append(language).append('_').append(script).append('_').append(country).append('_').append(variant);
                } else if (country != "") {
                    sb.append(language).append('_').append(script).append('_').append(country);
                } else {
                    sb.append(language).append('_').append(script);
                }
            } else {
                if (variant != "") {
                    sb.append(language).append('_').append(country).append('_').append(variant);
                } else if (country != "") {
                    sb.append(language).append('_').append(country);
                } else {
                    sb.append(language);
                }
            }
            return sb.toString();
        }

        public final String toResourceName(String bundleName, String suffix) {
            StringBuilder sb = new StringBuilder(bundleName.length() + 1 + suffix.length());
            sb.append(bundleName.replace('.', '/')).append('.').append(suffix);
            return sb.toString();
        }

        private String toResourceName0(String bundleName, String suffix) {
            // application protocol check
            if (bundleName.contains("://")) {
                return null;
            } else {
                return toResourceName(bundleName, suffix);
            }
        }

        /**
         * A new bundle of baseName and locale in format, from loader, as the JDK's: the bundle
         * name's class for "java.class" (a ResourceBundle with a public no-argument constructor,
         * else ClassCastException or InstantiationException, IllegalAccessException), its
         * properties resource for "java.properties"; then the legacy ISO language's other bundle
         * name; null when none is found; IllegalArgumentException for another format.
         */
        public ResourceBundle newBundle(String baseName, Locale locale, String format,
                                        ClassLoader loader, boolean reload)
                    throws IllegalAccessException, InstantiationException, java.io.IOException {
            /*
             * Legacy mechanism to locate resource bundle in unnamed module only
             * that is visible to the given loader and accessible to the given caller.
             */
            String bundleName = toBundleName(baseName, locale);
            var bundle = newBundle0(bundleName, format, loader, reload);
            if (bundle == null) {
                // Try loading legacy ISO language's other bundles
                var otherBundleName = toOtherBundleName(baseName, bundleName, locale);
                if (!bundleName.equals(otherBundleName)) {
                    bundle = newBundle0(otherBundleName, format, loader, reload);
                }
            }

            return bundle;
        }

        private ResourceBundle newBundle0(String bundleName, String format,
                    ClassLoader loader, boolean reload)
                    throws IllegalAccessException, InstantiationException, java.io.IOException {
            ResourceBundle bundle = null;
            if (format.equals("java.class")) {
                try {
                    Class<?> c = loader.loadClass(bundleName);
                    // If the class isn't a ResourceBundle subclass, throw a
                    // ClassCastException.
                    if (ResourceBundle.class.isAssignableFrom(c)) {
                        @SuppressWarnings("unchecked")
                        Class<ResourceBundle> bundleClass = (Class<ResourceBundle>)c;
                        try {
                            java.lang.reflect.Constructor<ResourceBundle> ctor = bundleClass.getDeclaredConstructor();
                            if (!java.lang.reflect.Modifier.isPublic(ctor.getModifiers())) {
                                throw new IllegalAccessException("no-arg constructor in " +
                                    bundleClass.getName() + " is not publicly accessible.");
                            }

                            // java.base may not be able to read the bundleClass's module.
                            ctor.setAccessible(true);
                            bundle = ctor.newInstance((Object[]) null);
                        } catch (java.lang.reflect.InvocationTargetException e) {
                            uncheckedThrow(e);
                        } catch (NoSuchMethodException e) {
                            throw new InstantiationException("public no-arg constructor " +
                                    "does not exist in " + bundleClass.getName());
                        }
                    } else {
                        throw new ClassCastException(c.getName()
                                + " cannot be cast to ResourceBundle");
                    }
                } catch (ClassNotFoundException e) {
                }
            } else if (format.equals("java.properties")) {
                final String resourceName = toResourceName0(bundleName, "properties");
                if (resourceName == null) {
                    return bundle;
                }

                java.net.URL url = loader.getResource(resourceName);
                if (url == null) return null;

                java.net.URLConnection connection = url.openConnection();
                if (reload) {
                    // Disable caches to get fresh data for
                    // reloading.
                    connection.setUseCaches(false);
                }
                java.io.InputStream stream = connection.getInputStream();
                if (stream != null) {
                    try {
                        bundle = new PropertyResourceBundle(stream);
                    } finally {
                        stream.close();
                    }
                }
            } else {
                throw new IllegalArgumentException("unknown format: " + format);
            }
            return bundle;
        }

        /**
         * Whether bundle, loaded at loadTime, needs reloading, as the JDK's: its resource
         * (NAME.class or NAME.properties) found by loader modified at or after loadTime (a jar
         * entry's time, another resource's last modified); false when there is no such resource or
         * it does not answer. NullPointerException for a null bundle.
         */
        public boolean needsReload(String baseName, Locale locale,
                                   String format, ClassLoader loader,
                                   ResourceBundle bundle, long loadTime) {
            if (bundle == null) {
                throw new NullPointerException();
            }
            if (format.equals("java.class") || format.equals("java.properties")) {
                format = format.substring(5);
            }
            boolean result = false;
            try {
                String resourceName = toResourceName0(toBundleName(baseName, locale), format);
                if (resourceName == null) {
                    return result;
                }
                java.net.URL url = loader.getResource(resourceName);
                if (url != null) {
                    long lastModified = 0;
                    java.net.URLConnection connection = url.openConnection();
                    if (connection != null) {
                        // disable caches to get the correct data
                        connection.setUseCaches(false);
                        if (connection instanceof java.net.JarURLConnection) {
                            java.util.jar.JarEntry ent = ((java.net.JarURLConnection)connection).getJarEntry();
                            if (ent != null) {
                                lastModified = ent.getTime();
                                if (lastModified == -1) {
                                    lastModified = 0;
                                }
                            }
                        } else {
                            lastModified = connection.getLastModified();
                        }
                    }
                    result = lastModified >= loadTime;
                }
            } catch (NullPointerException npe) {
                throw npe;
            } catch (Exception e) {
                // ignore other exceptions
            }
            return result;
        }

        /**
         * Bundles.toOtherBundleName: the other bundle name for languages that have changed
         * (he/iw, id/in, yi/ji), or the same name for the others.
         */
        private static String toOtherBundleName(String baseName, String bundleName, Locale locale) {
            var simpleName= baseName.substring(baseName.lastIndexOf('.') + 1);
            var suffix = bundleName.substring(bundleName.lastIndexOf(simpleName) + simpleName.length());
            var otherSuffix = switch(locale.getLanguage()) {
                case "he" -> suffix.replaceFirst("^_he(_.*)?$", "_iw$1");
                case "id" -> suffix.replaceFirst("^_id(_.*)?$", "_in$1");
                case "yi" -> suffix.replaceFirst("^_yi(_.*)?$", "_ji$1");
                case "iw" -> suffix.replaceFirst("^_iw(_.*)?$", "_he$1");
                case "in" -> suffix.replaceFirst("^_in(_.*)?$", "_id$1");
                case "ji" -> suffix.replaceFirst("^_ji(_.*)?$", "_yi$1");
                default -> suffix;
            };

            if (suffix.equals(otherSuffix)) {
                return bundleName;
            } else {
                return bundleName.substring(0, bundleName.lastIndexOf(suffix)) + otherSuffix;
            }
        }
    }

    @SuppressWarnings("unchecked")
    private static <T extends Throwable> void uncheckedThrow(Throwable t) throws T {
        if (t != null)
            throw (T)t;
        else
            throw new Error("Unknown Exception");
    }

    private static class SingleFormatControl extends Control {
        private static final Control PROPERTIES_ONLY
            = new SingleFormatControl(FORMAT_PROPERTIES);

        private static final Control CLASS_ONLY
            = new SingleFormatControl(FORMAT_CLASS);

        private final List<String> formats;

        protected SingleFormatControl(List<String> formats) {
            this.formats = formats;
        }

        public List<String> getFormats(String baseName) {
            if (baseName == null) {
                throw new NullPointerException();
            }
            return formats;
        }
    }

    private static final class NoFallbackControl extends SingleFormatControl {
        private static final Control NO_FALLBACK
            = new NoFallbackControl(FORMAT_DEFAULT);

        private static final Control PROPERTIES_ONLY_NO_FALLBACK
            = new NoFallbackControl(FORMAT_PROPERTIES);

        private static final Control CLASS_ONLY_NO_FALLBACK
            = new NoFallbackControl(FORMAT_CLASS);

        protected NoFallbackControl(List<String> formats) {
            super(formats);
        }

        public Locale getFallbackLocale(String baseName, Locale locale) {
            if (baseName == null || locale == null) {
                throw new NullPointerException();
            }
            return null;
        }
    }
}
