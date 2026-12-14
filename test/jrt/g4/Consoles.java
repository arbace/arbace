// The G2 analyze's java.io.Console item (doc/go/JRT-NOTES.md, "As built: java.io.Console"): System.console() is null unless
// standard input and standard output are both terminals (jdk26u's Console.instantiateConsole), and then a working console:
// a writer and a reader, printf and format, flush and a charset
// (nothing is typed, so no read). The mode is the property jrt.console: "null" (run with the standard streams redirected: the
// program's usual case, Ghidra's 140 test runs under a build tool) or "tty" (run under script(1), a pseudo-terminal on
// both). Prints "ok" and exits 0 when every check holds.
package jrtg4;

import java.io.*;
import java.nio.charset.Charset;

public class Consoles {
    static int fails;

    static void check(boolean ok, String what) {
        if (!ok) {
            fails++;
            System.out.println("FAIL: " + what);
        }
    }

    public static void main(String[] args) throws Exception {
        String mode = System.getProperty("jrt.console", "null");
        java.io.Console c = System.console();
        check(c == System.console(), "System.console() answers the same console twice");
        if (mode.equals("null")) {
            check(c == null, "no console when the standard streams are redirected");
        } else {
            check(c != null, "a console on a terminal");
            if (c != null) {
                check(c.writer() != null && c.reader() != null, "a writer and a reader");
                check(c.writer() == c.writer() && c.reader() == c.reader(), "the same writer and reader each time");
                check(c.charset() != null, "a charset: " + c.charset());
                PrintWriter w = c.writer();
                w.println("console: println");
                c.printf("console: %s %d%n", "printf", 42);
                c.format("console: format%n");
                c.flush();
            }
        }
        System.out.println(fails == 0 ? "ok" : "failed: " + fails);
        System.exit(fails == 0 ? 0 : 1);
    }
}
