/*
 * @test
 * @summary java.security's providers 9, 11 and 12 (jdk-providers-1211, t04608): SunPCSC (java.smartcardio), JdkSASL
 *          (jdk.security.jgss) and SunPKCS11 (jdk.crypto.cryptoki) as the JDK has them on a host without libpcsclite, a
 *          PKCS#11 library or NSS, against the JDK's run on such a host: each provider's facts and its failure, with a
 *          control each that reaches the provider's own code past the missing library (SunPCSC's factory refusing a
 *          parameter; JdkSASL's GSSAPI client made; SunPKCS11's wrapper dlopen'ing a file that is no library), so a
 *          provider that only answers the failure, or is missing, does not pass
 */
import java.io.File;
import java.nio.file.Files;
import java.security.InvalidParameterException;
import java.security.KeyStore;
import java.security.Provider;
import java.security.Security;
import java.util.Enumeration;
import java.util.List;
import java.util.Map;
import java.util.TreeSet;
import javax.security.auth.callback.CallbackHandler;
import javax.security.sasl.Sasl;
import javax.security.sasl.SaslClient;
import javax.security.sasl.SaslClientFactory;
import javax.security.sasl.SaslServerFactory;
import javax.smartcardio.CardTerminals;
import javax.smartcardio.TerminalFactory;

public class NativeProviders {
    static void chain(String what, Throwable t) {
        System.out.println(what + ":");
        for (; t != null; t = t.getCause()) {
            System.out.println("  " + t.getClass().getName() + ": " + t.getMessage());
        }
    }

    static void facts(String name) {
        Provider p = Security.getProvider(name);
        if (p == null) {
            System.out.println(name + ": not installed");
            return;
        }
        System.out.println(name + ": " + p.getClass().getName() + " " + p.getVersionStr() + " \"" + p.getInfo()
                           + "\" configured " + p.isConfigured());
        TreeSet<String> services = new TreeSet<>();
        for (Provider.Service s : p.getServices()) {
            services.add(s.getType() + " " + s.getAlgorithm() + " " + s.getClassName());
        }
        for (String s : services) {
            System.out.println("  service " + s);
        }
    }

    public static void main(String[] args) throws Exception {
        List<String> names = new java.util.ArrayList<>();
        for (Provider p : Security.getProviders()) {
            names.add(p.getName());
        }
        // the three in java.security's order among those listed (XMLDSig, provider 8, aside: it is java.xml.crypto's)
        names.retainAll(List.of("SunPCSC", "JdkLDAP", "JdkSASL", "SunPKCS11"));
        System.out.println("order " + names);

        // SunPCSC: listed; PC/SC's factory fails as without libpcsclite
        facts("SunPCSC");
        try {
            TerminalFactory.getInstance("PC/SC", null);
            System.out.println("PC/SC: made");
        } catch (Exception e) {
            chain("PC/SC", e);
        }
        try {
            TerminalFactory.getInstance("PC/SC", null, "SunPCSC");
            System.out.println("PC/SC SunPCSC: made");
        } catch (Exception e) {
            chain("PC/SC SunPCSC", e);
        }
        // control: SunPCSC's own factory, which refuses a parameter before it asks for the library
        try {
            TerminalFactory.getInstance("PC/SC", new Object());
            System.out.println("PC/SC with a parameter: made");
        } catch (Exception e) {
            chain("PC/SC with a parameter (control)", e);
        }
        TerminalFactory none = TerminalFactory.getDefault();
        System.out.println("default " + none + ", type " + none.getType() + ", provider " + none.getProvider().getName()
                           + ", default type " + TerminalFactory.getDefaultType());
        CardTerminals ts = none.terminals();
        System.out.println("  terminals " + ts.list());

        // JdkSASL: GSSAPI's factories
        facts("JdkSASL");
        TreeSet<String> mechs = new TreeSet<>();
        for (Enumeration<SaslClientFactory> e = Sasl.getSaslClientFactories(); e.hasMoreElements(); ) {
            SaslClientFactory f = e.nextElement();
            for (String m : f.getMechanismNames(Map.of())) {
                mechs.add("client " + m + " " + f.getClass().getName());
            }
        }
        for (Enumeration<SaslServerFactory> e = Sasl.getSaslServerFactories(); e.hasMoreElements(); ) {
            SaslServerFactory f = e.nextElement();
            for (String m : f.getMechanismNames(Map.of())) {
                mechs.add("server " + m + " " + f.getClass().getName());
            }
        }
        for (String m : mechs) {
            if (m.contains("GSSAPI")) {
                System.out.println("  " + m);
            }
        }
        // control: the GSSAPI client is JdkSASL's, made over the world's GSS-API (no credential asked yet)
        // (a realm and a KDC named, as no krb5.conf may be on the host; nothing asks the KDC)
        System.setProperty("java.security.krb5.realm", "EXAMPLE.COM");
        System.setProperty("java.security.krb5.kdc", "kdc.example.com");
        CallbackHandler cbh = cbs -> { };
        try {
            SaslClient c = Sasl.createSaslClient(new String[] {"GSSAPI"}, null, "ldap", "server1", null, cbh);
            System.out.println("GSSAPI client (control): " + (c == null ? "none" : c.getClass().getName() + " "
                               + c.getMechanismName() + " initial response " + c.hasInitialResponse()));
        } catch (Exception e) {
            chain("GSSAPI client (control)", e);
        }

        // SunPKCS11: listed unconfigured; configure fails as without a PKCS#11 library
        facts("SunPKCS11");
        Provider pk = Security.getProvider("SunPKCS11");
        System.out.println("KeyStore PKCS11 service " + pk.getService("KeyStore", "PKCS11"));
        try {
            KeyStore.getInstance("PKCS11");
            System.out.println("KeyStore PKCS11: made");
        } catch (Exception e) {
            chain("KeyStore PKCS11", e);
        }
        try {
            pk.configure("NativeProviders-nonexistent.cfg");
            System.out.println("configure nonexistent.cfg: done");
        } catch (Exception e) {
            chain("configure nonexistent.cfg", e);
        }
        try {
            pk.configure("--name = absent\nlibrary = /nonexistent/libpkcs11.so\n");
            System.out.println("configure absent library: done");
        } catch (Exception e) {
            chain("configure absent library", e);
        }
        try {
            pk.configure(null);
            System.out.println("configure null: done");
        } catch (Exception e) {
            chain("configure null", e);
        }
        // control: a library that exists and is no ELF object: Config takes it, the wrapper's dlopen refuses it
        File dir = Files.createTempDirectory("np").toFile();
        File notLib = new File(dir, "libnotpkcs11.so");
        Files.writeString(notLib.toPath(), "not a library\n");
        try {
            pk.configure("--name = notlib\nlibrary = " + notLib + "\n");
            System.out.println("configure a file that is no library: done");
        } catch (Exception e) {
            String dirName = dir.toString();
            System.out.println("configure a file that is no library (control):");
            for (Throwable t = e; t != null; t = t.getCause()) {
                System.out.println("  " + t.getClass().getName() + ": " + String.valueOf(t.getMessage()).replace(dirName, "DIR"));
            }
        } finally {
            notLib.delete();
            dir.delete();
        }
        System.out.println("SunPKCS11 configured " + pk.isConfigured() + ", services " + pk.getServices().size());
    }
}
