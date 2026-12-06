package demo.rbprops;

import java.io.ByteArrayInputStream;
import java.nio.charset.StandardCharsets;
import java.util.Locale;
import java.util.MissingResourceException;
import java.util.PropertyResourceBundle;
import java.util.ResourceBundle;
import java.util.TreeSet;
import javax.xml.parsers.SAXParser;
import javax.xml.parsers.SAXParserFactory;
import org.xml.sax.SAXParseException;
import org.xml.sax.helpers.DefaultHandler;

/**
 * The java.properties format of ResourceBundle.getBundle (jrt-rbprops-1206, the last non-pass of the Ghidra demo's G2,
 * ThreadedXmlParserTest.testBadXml): the program's own bundles as .properties resources (a base bundle, a locale's bundle
 * chained to it, the fallback to the default locale, a class bundle found before a properties file of its name, a
 * missing bundle), then Xerces reporting a malformed document's fatal error through a SAX ErrorHandler, its message
 * formatted from java.xml's XMLMessages.properties.
 */
public class Main {
    static String kind(ResourceBundle b) {
        return b instanceof PropertyResourceBundle ? "properties" : b.getClass().getName();
    }

    public static void main(String[] args) throws Exception {
        Locale.setDefault(Locale.US);
        ResourceBundle base = ResourceBundle.getBundle("demo.rbprops.Messages");
        System.out.println("Messages: " + kind(base) + ", greeting=" + base.getString("greeting")
                           + ", farewell=" + base.getString("farewell") + ", keys=" + new TreeSet<>(base.keySet()));
        ResourceBundle root = ResourceBundle.getBundle("demo.rbprops.Messages", Locale.ROOT);
        System.out.println("Messages (root): greeting=" + root.getString("greeting") + ", utf8=" + root.getString("utf8"));
        ResourceBundle fr = ResourceBundle.getBundle("demo.rbprops.Messages", Locale.FRENCH);
        System.out.println("Messages (fr, the default locale's): greeting=" + fr.getString("greeting"));
        ResourceBundle both = ResourceBundle.getBundle("demo.rbprops.Both");
        System.out.println("Both: " + kind(both) + ", source=" + both.getString("source")
                           + ", marker=" + both.containsKey("marker"));
        try {
            ResourceBundle.getBundle("demo.rbprops.Missing");
            System.out.println("Missing: found");
        } catch (MissingResourceException e) {
            System.out.println("Missing: " + e.getMessage() + " [" + e.getClassName() + "] [" + e.getKey() + "]");
        }

        SAXParser sp = SAXParserFactory.newInstance().newSAXParser();
        String doc = "<?xml version=\"1.0\"?>\n<a>\n  <b>text</a>\n";
        try {
            sp.parse(new ByteArrayInputStream(doc.getBytes(StandardCharsets.UTF_8)), new DefaultHandler() {
                @Override
                public void fatalError(SAXParseException e) throws SAXParseException {
                    System.out.println("fatalError: line " + e.getLineNumber() + ", column " + e.getColumnNumber()
                                       + ": " + e.getMessage());
                    throw e;
                }
            });
            System.out.println("parsed");
        } catch (SAXParseException e) {
            System.out.println("parse failed: " + e.getMessage());
        }
    }
}
