/*
 * Arbace (overlay/jdk, doc/go/JRT-NOTES.md, "Security", jdk-providers-1211): dlopen's failure, in musl's words, for the
 * natives of the JDK's providers whose libraries jrt does not load (PC/SC's libpcsclite, a PKCS#11 module, NSS: the
 * derived overlays of test/jrt/derive.ae's provider-derivations). jrt loads no native library (no JNI, no cgo): each
 * of those natives answers as the JDK's does when dlopen fails, with dlerror's text, which musl writes as "Error loading
 * shared library NAME: REASON" (ldso/dynlink.c): a name without a slash searched in musl's default path (/lib,
 * /usr/local/lib, /usr/lib) and not found, or a path that names no file, "No such file or directory" (ENOENT); a file
 * that is not an ELF object, "Exec format error" (ENOEXEC), as the JDK on Alpine answers for /etc/passwd. A file that
 * is an ELF object the JDK would load; jrt cannot, and says so in the same words (Arbace's limitation, recorded in
 * doc/classes/JAVA-CONFORMANCE-SURVEY.md, "The providers' natives").
 * Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;

public final class Dlopen {
    private Dlopen() {}

    private static final String[] MUSL_PATH = { "/lib", "/usr/local/lib", "/usr/lib" };

    /** dlerror's text after dlopen(name) failed, as musl writes it. */
    public static String error(String name) {
        File f = null;
        if (name.indexOf('/') >= 0) {
            f = new File(name);
        } else {
            for (String dir : MUSL_PATH) {
                File c = new File(dir, name);
                if (c.isFile()) {
                    f = c;
                    break;
                }
            }
        }
        String reason;
        if (f == null || !f.exists()) {
            reason = "No such file or directory";
        } else if (!isElf(f)) {
            reason = "Exec format error";
        } else {
            reason = "Arbace loads no native library (jrt: no JNI)";
        }
        return "Error loading shared library " + name + ": " + reason;
    }

    private static boolean isElf(File f) {
        byte[] b = new byte[4];
        try (FileInputStream in = new FileInputStream(f)) {
            int n = 0;
            while (n < 4) {
                int k = in.read(b, n, 4 - n);
                if (k < 0) {
                    return false;
                }
                n += k;
            }
        } catch (IOException e) {
            return false;
        }
        return b[0] == 0x7f && b[1] == 'E' && b[2] == 'L' && b[3] == 'F';
    }
}
