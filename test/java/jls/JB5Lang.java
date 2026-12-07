/*
 * @test
 * @summary JB5 (doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"): java.lang's and java.util's members jrt gained
 *          (String's compareToFoldCase, equalsFoldCase, UNICODE_CASEFOLD_ORDER (JBS51 (a)) and splitWithDelimiters;
 *          System.mapLibraryName, System.load
 *          and Runtime.load (by design: no library loads, the JDK's errors for a file that does not load),
 *          Runtime.runFinalization; Date's deprecated setters and toLocaleString; ClassLoader(String, ClassLoader),
 *          getClassLoadingLock, findClass(String, String), findLibrary, findResource(String, String),
 *          findResources, resources, getSystemResource(s), getSystemResourceAsStream), against the JDK's run
 */
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Date;
import java.util.List;
import java.util.Locale;
import java.util.TimeZone;

public class JB5Lang {
    static String thrown(Runnable r) {
        try { r.run(); return "nothing thrown"; } catch (Throwable e) { return e.getClass().getName() + ": " + e.getMessage(); }
    }

    static void strings() {
        String[][] pairs = {
            {"Fuß", "FUSS"}, {"FUSS", "Fuß"}, {"Straße", "STRASSE"}, {"a", "B"}, {"B", "a"}, {"abc", "ab"}, {"µ", "Μ"},
            {"ΣΑΣ", "σας"}, {"ǅ", "ǆ"}, {"İ", "i̇"}, {"ﬃ", "FFI"}, {"Ā", "a"}, {"", ""}, {"𐐀", "𐐨"}
        };
        for (String[] p : pairs) {
            System.out.println("fold " + Arrays.toString(p) + ": " + Integer.signum(p[0].compareToFoldCase(p[1])) + " "
                               + p[0].equalsFoldCase(p[1]) + " " + p[0].compareToIgnoreCase(p[1]));
        }
        System.out.println("compareToFoldCase(null): " + thrown(() -> "a".compareToFoldCase(null)).replaceAll(":.*", ""));
        System.out.println("equalsFoldCase(null): " + "a".equalsFoldCase(null));
        // JBS51 (a): String.UNICODE_CASEFOLD_ORDER, a stable sort's order of equal folds kept
        List<String> words = new ArrayList<>(List.of("STRASSE", "b", "Straße", "a", "\uFB03", "FFI", "A", "ffi", "\u00B5", "\u039C"));
        words.sort(String.UNICODE_CASEFOLD_ORDER);
        System.out.println("UNICODE_CASEFOLD_ORDER: " + words + " " + String.UNICODE_CASEFOLD_ORDER.getClass().getName() + " "
                           + (String.UNICODE_CASEFOLD_ORDER instanceof java.io.Serializable) + " "
                           + Integer.signum(String.UNICODE_CASEFOLD_ORDER.compare("Fu\u00DF", "FUSS")) + " "
                           + Integer.signum(String.UNICODE_CASEFOLD_ORDER.compare("a", "B")));
        try {
            System.out.println("UNICODE_CASEFOLD_ORDER by reflection: "
                               + (String.class.getField("UNICODE_CASEFOLD_ORDER").get(null) == String.UNICODE_CASEFOLD_ORDER));
        } catch (ReflectiveOperationException ex) {
            System.out.println("UNICODE_CASEFOLD_ORDER by reflection: " + ex);
        }
        String s = "a1b22c333";
        for (int limit : new int[] {0, 1, 2, 3, -1}) {
            System.out.println("splitWithDelimiters(\\d+, " + limit + "): " + Arrays.toString(s.splitWithDelimiters("\\d+", limit)));
        }
        System.out.println("splitWithDelimiters(empty): " + Arrays.toString("ab".splitWithDelimiters("", 0)) + " "
                           + Arrays.toString("".splitWithDelimiters(",", 0)) + " " + Arrays.toString(",a,".splitWithDelimiters(",", 0)));
    }

    static void libraries() {
        System.out.println("mapLibraryName: " + System.mapLibraryName("jb5"));
        System.out.println("mapLibraryName(null): " + thrown(() -> System.mapLibraryName(null)));
        System.out.println("mapLibraryName of 241 characters: " + thrown(() -> System.mapLibraryName("x".repeat(241))));
        System.out.println("mapLibraryName of 240: " + System.mapLibraryName("x".repeat(240)).length());
        System.out.println("load(relative): " + thrown(() -> System.load("libjb5.so")));
        System.out.println("load(absolute): " + thrown(() -> System.load("/nonexistent//jb5/libjb5.so")));
        System.out.println("load(null): " + thrown(() -> System.load(null)).replaceAll(":.*", ""));
        System.out.println("Runtime.load: " + thrown(() -> Runtime.getRuntime().load("/nonexistent/libjb5.so")));
        System.out.println("Runtime.load(relative): " + thrown(() -> Runtime.getRuntime().load("jb5")));
        System.out.println("loadLibrary: " + thrown(() -> System.loadLibrary("jb5nosuch")).replaceAll(":.*", ""));
        Runtime.getRuntime().runFinalization();
        System.out.println("runFinalization: nothing thrown");
    }

    @SuppressWarnings("deprecation")
    static void dates() {
        Date d = new Date(1234);
        d.setYear(100);
        System.out.println("setYear(100): " + d.getTime());
        d.setMonth(13);
        d.setDate(31);
        System.out.println("setMonth(13), setDate(31): " + d.getYear() + " " + d.getMonth() + " " + d.getDate());
        d.setHours(25);
        d.setMinutes(-1);
        d.setSeconds(61);
        System.out.println("setHours(25), setMinutes(-1), setSeconds(61): " + d + " " + d.getTime());
        d.setMonth(-1);
        System.out.println("setMonth(-1): " + d);
        Date leap = new Date(100, 1, 29);
        leap.setYear(101);
        System.out.println("February 29th in 2001: " + leap);
        System.out.println("toLocaleString: " + d.toLocaleString());
        Date subclass = new Date(0) {
            @Override public String toLocaleString() { return "its own"; }
        };
        System.out.println("a subclass's toLocaleString: " + subclass.toLocaleString());
    }

    static class Named extends ClassLoader {
        Named(String name) { super(name, null); }
        String probe() throws Exception {
            return getName() + " " + getParent() + " lock " + (getClassLoadingLock("a.B") == this) + " findClass "
                   + findClass("m", "a.B") + " " + findClass(null, "a.B") + " findLibrary " + findLibrary("z")
                   + " findResource " + findResource("m", "x") + " " + findResource(null, "x") + " findResources "
                   + findResources("x").hasMoreElements() + " resources " + resources("jb5/nosuch").count();
        }
    }

    static void loaders() throws Exception {
        System.out.println("ClassLoader(String, ClassLoader): " + new Named("jb5").probe());
        System.out.println("an unnamed one: " + new Named(null).getName());
        System.out.println("an empty name: " + thrown(() -> new Named("")));
        System.out.println("system resources: " + ClassLoader.getSystemResource("jb5/nosuch") + " "
                           + ClassLoader.getSystemResources("jb5/nosuch").hasMoreElements() + " "
                           + ClassLoader.getSystemResourceAsStream("jb5/nosuch"));
    }

    public static void main(String[] args) throws Exception {
        TimeZone.setDefault(TimeZone.getTimeZone("UTC"));
        Locale.setDefault(Locale.US);
        strings();
        libraries();
        dates();
        loaders();
    }
}
