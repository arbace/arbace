/*
 * Arbace (overlay/jdk/javac, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN3"): javac's
 * command line on Arbace. javac's own launcher (com.sun.tools.javac.Main) runs over its
 * JavacFileManager; this one parses the file manager's options itself, serves them by
 * FileManager (JFS5 (b)) and hands the rest to javac's API (JavacTool.getTask), whose
 * diagnostics javac prints as on its command line. Since queue 549 (JCS53 (a)) the file manager is
 * javac's context's, as com.sun.tools.javac.main.Main.compile makes it (BaseFileManager.setContext:
 * its log, options and locations), and -XDexpectKeys is judged as Main.compile judges it. Written for
 * javac's documented API (https://github.com/openjdk/jdk26u at baf63fb): Copyright (c) the Arbace
 * authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt.javac;

import com.sun.source.util.TaskEvent;
import com.sun.source.util.TaskListener;
import com.sun.tools.javac.api.JavacTaskImpl;
import com.sun.tools.javac.api.JavacTool;
import com.sun.tools.javac.main.JavaCompiler;
import com.sun.tools.javac.main.Option;
import com.sun.tools.javac.main.OptionHelper;
import com.sun.tools.javac.util.Context;
import com.sun.tools.javac.util.Log;
import com.sun.tools.javac.util.Options;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStream;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import javax.lang.model.SourceVersion;
import javax.tools.JavaFileObject;
import jdk.internal.opt.CommandLine;

/**
 * javac on Arbace:
 *
 * <pre>
 * Main [--platform DIR]... [-d DIR] [-s DIR] [-h DIR] [-sourcepath PATH] [-cp PATH] [--patch-module M=PATH]...
 *      [--module-source-path PATH] [--system none] [--module-path PATH] [-encoding CHARSET] [-Xstdout FILE]
 *      [JAVAC-OPTION...] [@ARGFILE...] FILE.java...
 * </pre>
 *
 * --platform DIR serves each module directory of DIR (one holding a module-info.class) as a
 * system module, as an exploded JDK's jdk/modules; -d, -sourcepath (--source-path), -cp
 * (-classpath, --class-path; default the current directory, as javac's), --patch-module and
 * --module-source-path (javac's module-pattern form) are the file manager's (FileManager),
 * --system none and an empty --module-path are accepted as what the file manager does anyway, a
 * --module-path of elements that do not exist is BaseFileManager's (its Locations: each missing
 * element warned of, path.element.not.found, as javac's command line warns; queue 549b, 549-3 (b)),
 * one naming an existing file or directory refused (no jar file system, no module path served), and
 * -encoding is the file manager's charset (BaseFileManager's, javac's API hands it the option); every
 * other option is javac's (JavacTool.getTask's, e.g.
 * -g:none, -source, --enable-preview, -XD...). @ARGFILE expands as on javac's command line
 * (jdk.internal.opt.CommandLine). A file named twice (by any spelling of its path) is compiled once,
 * under its first name, as by javac's command line. An operand that is neither a .java file nor a class name
 * (Option.SOURCEFILE's), the empty one among them, is javac's invalid flag, a .java operand that does not exist javac's
 * "file not found" and one that is no regular file javac's "not a file", each reported as javac's Arguments reports it,
 * its usage after (the user's ruling of 2026-12-18); an option's value is never an operand (OWN, UNSERVED, WITH_ARG:
 * javac's Option table), and an option javac does not know (Option.lookup's none) is javac's invalid flag, judged in the
 * command line's order as operands are; -s and -h are the file manager's source and header outputs, -d, -s and -h each
 * refused as javac refuses an existing non-directory ("not a directory"), -Xstdout FILE javac's: the diagnostics from
 * there on written to FILE; javac's file manager's options this command line does not serve are refused (unsupported on
 * Arbace). An option javac's API refuses is reported as javac's command line reports it: the error once, then the usage.
 * The options that print and stop (INFO: --version, --full-version, --help, --help-extra and --help-lint, by every name)
 * print to standard output where they stand, and with no source file end with status 0; no argument at all is --help's
 * text with status 2, and no source file without them is javac's error once the options are judged.
 * The exit status is javac's: 0 when the compilation succeeds, 1 when it reports errors, 2 for a bad command line.
 */
public final class Main {
    /*
     * javac's options whose value is the next argument, every name of jdk26u's Option (baf63fb) whose ArgKind is
     * REQUIRED and whose name ends in neither ':' nor '=' (45 names; a --NAME also takes its value as --NAME=VALUE,
     * Option.matches), in three sets: those parsed here (OWN: the file manager's this command line serves, and
     * -Xstdout, javac's Log's, which javac's API refuses as an INFO option, Option.java:586, Arguments.java:259), those
     * of javac's file manager it does not serve (UNSERVED), and the rest (WITH_ARG), handed to javac's API with their
     * value (-encoding among them: the file manager's, handed to it by the API). Until java-javac-1220's second round a
     * value of an option missing from WITH_ARG was read as an operand (-h ./hdr: "invalid flag: ./hdr").
     */
    static final Set<String> OWN = Set.of("-d", "-s", "-h", "-sourcepath", "--source-path", "-cp", "-classpath",
            "--class-path", "--module-source-path", "--system", "--module-path", "-p", "--patch-module", "-Xstdout",
            "--platform");
    static final Set<String> UNSERVED = Set.of("--processor-path", "-processorpath",
            "--processor-module-path", "--boot-class-path", "-bootclasspath", "-extdirs", "-endorseddirs",
            "--upgrade-module-path", "--multi-release");
    static final Set<String> WITH_ARG = Set.of("-source", "--source", "-target", "--target", "--release",
            "-encoding", "-Xmaxerrs", "-Xmaxwarns", "--add-exports", "--add-opens", "--add-reads",
            "--add-modules", "--limit-modules", "--module-version", "--module", "-m", "-processor",
            "--default-module-for-created-files", "-profile", "--debug", "--should-stop", "--diags");

    /** Option's primary name of an option's spelling, as javac's req.arg names it. */
    static String primary(String a) {
        return switch (a) {
            case "-sourcepath" -> "--source-path";
            case "-cp", "-classpath" -> "--class-path";
            case "-p" -> "--module-path";
            case "-processorpath" -> "--processor-path";
            case "-bootclasspath" -> "--boot-class-path";
            case "-source" -> "--source";
            case "-target" -> "--target";
            case "-m" -> "--module";
            default -> a;
        };
    }

    /**
     * javac's options that print and stop: of its INFO group those its API refuses and its command line serves (jdk26u
     * Option.java:390-537; Arguments.validate, Arguments.java:459-468, then allows no source file).
     */
    static final Set<Option> INFO = Set.of(Option.VERSION, Option.FULLVERSION, Option.HELP, Option.X, Option.HELP_LINT);

    /**
     * What an option finds of the command line while it is judged (Arguments' cmdLineHelper): the options before it, and a
     * log whose standard output is what INFO's options print to.
     */
    static final class Judge extends OptionHelper.GrumpyHelper {
        private final Options options;

        Judge(Context context) {
            super(Log.instance(context));
            options = Options.instance(context);
        }

        @Override
        public String getOwnName() {
            return "javac";
        }

        @Override
        public String get(Option option) {
            return options.get(option);
        }

        @Override
        public void put(String name, String value) {
            options.put(name, value);
        }

        @Override
        public void remove(String name) {
            options.remove(name);
        }

        @Override
        public boolean handleFileManagerOption(Option option, String value) {
            options.put(option, value);
            return true;
        }

        @Override
        public void initialize() {
            options.initialize();
        }

        /** Option o, spelled a, its value the first of rest: javac's refusal of the value, null when it takes it. */
        String refusal(Option o, String a, List<String> rest, PrintWriter stdout) {
            getLog().setWriter(Log.WriterKind.STDOUT, stdout);
            try {
                o.handleOption(this, a, rest.iterator());
            } catch (Option.InvalidValueException e) {
                return unprefixed(e.getMessage());
            }
            stdout.flush();
            return null;
        }
    }

    /** JavaCompiler.explicitAnnotationProcessingRequested, of the options this command line serves (jdk26u JavaCompiler.java:1306). */
    static boolean processingAsked(Options os) {
        return os.isSet(Option.PROCESSOR) || os.isSet(Option.PROC, "only") || os.isSet(Option.PROC, "full")
                || os.isSet(Option.A) || os.isSet(Option.XPRINT);
    }

    static List<File> path(String p) {
        List<File> fs = new ArrayList<>();
        for (String s : p.split(File.pathSeparator, -1)) {
            fs.add(new File(s.isEmpty() ? "." : s));
        }
        return fs;
    }

    /** Does module path p name only elements that do not exist (javac then warns of each, and serves none)? */
    static boolean missingOnly(String p) {
        for (String s : p.split(File.pathSeparator, -1)) {
            if (s.isEmpty() || new File(s).exists()) {
                return false;
            }
        }
        return true;
    }

    /** Option.SOURCEFILE's class name: a legal type name, or MODULE/TYPE. */
    static boolean className(String s) {
        int sep = s.indexOf('/');
        return sep != -1 ? SourceVersion.isName(s.substring(0, sep)) && SourceVersion.isName(s.substring(sep + 1))
                : SourceVersion.isName(s);
    }

    /**
     * A bad command line as javac's Arguments reports one (errorMode LOG: the error, then Arguments.init's usage,
     * javac.msg.usage with javac's own name): the status 2, CMDERR.
     */
    static int usage(PrintWriter err, String msg) {
        err.println("error: " + msg);
        err.println("Usage: javac <options> <source files>");
        err.println("use --help for a list of possible options");
        err.flush();
        return 2;
    }

    /**
     * A message of javac's API without its "error: ": Arguments' errors in API mode carry the diagnostic formatter's
     * prefix (Arguments.reportDiag: Log.localize, JavacMessages.getLocalizedString's diagFormatter; Option's
     * InvalidValueException likewise, OptionHelper.newInvalidValueException), which javac's command line prints once.
     */
    static String unprefixed(String m) {
        return m != null && m.startsWith("error: ") ? m.substring("error: ".length()) : m;
    }

    /**
     * Arguments.validate's checkDirectory (jdk26u Arguments.java:879-890), for -d, -s and -h in that order: the first
     * value naming an existing file that is no directory, as typed; null when there is none.
     */
    static String notDirectory(String... values) {
        for (String v : values) {
            if (v != null && new File(v).exists() && !new File(v).isDirectory()) {
                return v;
            }
        }
        return null;
    }

    /** FSInfo.getCanonicalFile's path: the real one, else the absolute. */
    static String canonical(File f) {
        try {
            return f.getCanonicalPath();
        } catch (IOException e) {
            return f.getAbsolutePath();
        }
    }

    static boolean onlyPlatforms(String[] argv) {
        for (int i = 0; i < argv.length; i++) {
            if (argv[i].equals("--platform")) {
                i++;
            } else if (!argv[i].startsWith("--platform=")) {
                return false;
            }
        }
        return true;
    }

    static List<String> expand(String[] args) throws IOException {
        List<String> out = new ArrayList<>();
        for (String a : args) {
            if (a.startsWith("@") && !a.startsWith("@@")) {
                try (InputStream in = new FileInputStream(a.substring(1))) {
                    CommandLine.loadCmdFile(in, out);
                }
            } else {
                out.add(a.startsWith("@@") ? a.substring(1) : a);
            }
        }
        return out;
    }

    /**
     * A refused value (javac's InvalidValueException, a missing file's too) as usage says it; its status is 0 after an INFO
     * option with no source file before it, for Arguments.error counts no error and validate then asks for no file.
     */
    static int refused(PrintWriter err, String msg, boolean shown, List<String> files) {
        int st = usage(err, msg);
        return shown && files.isEmpty() ? 0 : st;
    }

    /** javac's command line, its diagnostics to err, what --version and --help print to stdout; the exit status. */
    public static int run(String[] argv, PrintWriter stdout, PrintWriter err) throws IOException {
        List<String> args;
        // javac's Main.compile: no argument at all, before an @-file is read, is --help and a bad command line (jdk26u
        // Main.java:206-218); --platform is this command line's own, no argument of javac's
        if (onlyPlatforms(argv)) {
            new Judge(new Context()).refusal(Option.HELP, "-help", List.of(), stdout);
            return 2;
        }
        try {
            args = expand(argv);
        } catch (IOException e) {
            err.println("error: " + e.getMessage());
            err.flush();
            return 2;
        }
        List<File> platforms = new ArrayList<>();
        List<File> sourcePath = null;
        List<File> classPath = null;
        File out = null;
        File sourceOut = null;
        File headerOut = null;
        // -d, -s and -h as typed (javac's checkDirectory names the option's value)
        String outV = null;
        String sourceOutV = null;
        String headerOutV = null;
        // an INFO option has printed
        boolean shown = false;
        Judge judge = new Judge(new Context());
        // --module (-m): Arguments.validate's isEmpty allows no operand (jdk26u Arguments.java:459-468)
        boolean module = false;
        List<String[]> patches = new ArrayList<>();
        String moduleSourcePath = null;
        String modulePath = null;
        List<String> opts = new ArrayList<>();
        List<String> files = new ArrayList<>();
        for (int i = 0; i < args.size(); i++) {
            String a = args.get(i);
            boolean more = i + 1 < args.size();
            // an option parsed here or refused here: its value, --NAME=VALUE's or the next argument (javac's
            // Option.handleOption: none left is req.arg)
            String v = null;
            int eq = a.startsWith("--") ? a.indexOf('=') : -1;
            if (eq > 0 && (OWN.contains(a.substring(0, eq)) || UNSERVED.contains(a.substring(0, eq)))) {
                v = a.substring(eq + 1);
                a = a.substring(0, eq);
            } else if (OWN.contains(a) || UNSERVED.contains(a)) {
                if (!more) {
                    return refused(err, primary(a) + " requires an argument", shown, files);
                }
                v = args.get(++i);
            }
            if (UNSERVED.contains(a)) {
                // javac's file manager's options this command line does not serve (no processor, boot or upgrade path,
                // no multi-release): refused as --system's and --module-path's are, never read as operands
                err.println("error: unsupported on Arbace: " + a + " " + v);
                err.flush();
                return 2;
            }
            switch (a) {
                case "--platform" -> platforms.add(new File(v));
                case "-d" -> {
                    out = new File(v);
                    outV = v;
                }
                case "-s" -> {
                    sourceOut = new File(v);
                    sourceOutV = v;
                }
                case "-h" -> {
                    headerOut = new File(v);
                    headerOutV = v;
                }
                case "-Xstdout" -> {
                    // javac's Option.XSTDOUT (jdk26u Option.java:586-596): the log's writers from here on, a FileWriter
                    // on FILE; one that cannot be opened is error.writing.file, an InvalidValueException (its usage after)
                    try {
                        err = new PrintWriter(new FileWriter(v), true);
                        stdout = err;
                    } catch (IOException e) {
                        return refused(err, "error writing " + v + "; " + e.getMessage(), shown, files);
                    }
                }
                case "-sourcepath", "--source-path" -> sourcePath = path(v);
                case "-cp", "-classpath", "--class-path" -> classPath = path(v);
                case "--module-source-path" -> moduleSourcePath = v;
                case "--system", "--module-path", "-p" -> {
                    boolean as = a.equals("--system") ? v.equals("none") : v.isEmpty() || missingOnly(v);
                    if (as && !a.equals("--system") && !v.isEmpty()) {
                        modulePath = v;
                    }
                    if (!as) {
                        err.println("error: unsupported on Arbace: " + a + " " + v);
                        err.flush();
                        return 2;
                    }
                }
                case "--patch-module" -> {
                    int peq = v.indexOf('=');
                    if (peq <= 0) {
                        err.println("error: bad value for --patch-module: " + v);
                        err.flush();
                        return 2;
                    }
                    patches.add(new String[] {v.substring(0, peq), v.substring(peq + 1)});
                }
                default -> {
                    // javac's Arguments.doProcessArgs (jdk26u Arguments.java:371-411): an argument starting with '-' is
                    // the first option of all that matches it (Option.lookup over getJavaCompilerOptions, every option,
                    // Option.SOURCEFILE among them: "-x.java" is a source file); none is an invalid flag, the first
                    // stopping the command line, before any later argument is judged
                    Option o = a.startsWith("-") ? Option.lookup(a) : null;
                    if (a.startsWith("-") && o == null) {
                        return usage(err, "invalid flag: " + a);
                    }
                    module |= o == Option.MODULE;
                    if (a.startsWith("-") && o != Option.SOURCEFILE) {
                        // each option judged where it stands, as Arguments.doProcessArgs does: the first refused stops the
                        // command line, before a later --version prints (-J is the launcher's, refused by javac's API below)
                        String no = o == Option.J ? null : judge.refusal(o, a, args.subList(i + 1, args.size()), stdout);
                        if (no != null) {
                            return refused(err, no, shown, files);
                        }
                        if (INFO.contains(o)) {
                            shown = true;
                            continue;
                        }
                        opts.add(a);
                        if (WITH_ARG.contains(a)) {
                            opts.add(args.get(++i));
                        }
                    } else if (a.endsWith(".java")) {
                        // javac's Option.SOURCEFILE.process, in the command line's order: a .java operand that does not
                        // exist is file.not.found, one that is no regular file (a directory) file.not.file, each naming
                        // Paths.get(option) (jdk26u Option.java:797-805), the operand's path normalized as java.io.File's
                        // getPath normalizes it on Unix (a//X.java: a/X.java)
                        File file = new File(a);
                        if (!file.exists()) {
                            return refused(err, "file not found: " + file.getPath(), shown, files);
                        }
                        if (!file.isFile()) {
                            return refused(err, "not a file: " + file.getPath(), shown, files);
                        }
                        files.add(a);
                    } else if (className(a)) {
                        files.add(a);
                    } else {
                        // javac's Arguments.doProcessArgs: an operand Option.SOURCEFILE does not match (not a .java
                        // file, not a type's name or MODULE/TYPE: "//", the empty one) is an invalid flag, the first
                        // stopping the command line; until the user's ruling of 2026-12-18 it reached the file manager,
                        // whose PathFileObject refuses a directory with an IllegalArgumentException no one caught
                        // (test/java/divergences.edn's :javac-operand-directory, retired with it)
                        return usage(err, "invalid flag: " + a);
                    }
                }
            }
        }
        FileManager fm = new FileManager(sourcePath, classPath == null ? path(".") : classPath, out);
        for (File p : platforms) {
            fm.addPlatform(p);
        }
        for (String[] p : patches) {
            fm.addPatch(p[0], path(p[1]));
        }
        if (moduleSourcePath != null) {
            fm.setModuleSourcePath(moduleSourcePath);
        }
        // -s and -h: one directory each (javac's per module ones under --module-source-path are not served)
        if (moduleSourcePath != null && (sourceOut != null || headerOut != null)) {
            err.println("error: unsupported on Arbace: "
                    + (sourceOut == null ? "-h" : headerOut == null ? "-s" : "-s and -h") + " with --module-source-path");
            err.flush();
            return 2;
        }
        fm.setSourceOutput(sourceOut);
        fm.setHeaderOutput(headerOut);
        // a file named twice, by any spelling, compiled once under its first name, as javac's command
        // line: Arguments keeps its files in a set, made file objects whose equality is the canonical
        // path (JavacFileManager.getJavaFileObjectsFromPaths, FSInfo.getCanonicalFile) in a set too;
        // javac's API cannot do it here, it wraps each of a client's file objects apart (ClientCodeWrapper)
        List<JavaFileObject> units = new ArrayList<>();
        Set<String> named = new HashSet<>();
        // a name that is not a .java file but a type's (or MODULE/TYPE), a class for annotation processing, as
        // javac's Option.SOURCEFILE takes it (helper.addClassName; queue 575, @compile/process's class names)
        List<String> classNames = new ArrayList<>();
        for (String f : files) {
            if (!f.endsWith(".java") && className(f)) {
                classNames.add(f);
                continue;
            }
            File file = new File(f);
            if (named.add(canonical(file))) {
                try {
                    units.add(fm.source(file));
                } catch (IllegalArgumentException e) {
                    // the file manager's refusal (PathFileObject's: a directory named NAME.java) is javac's
                    // Option.SOURCEFILE's file.not.file for a .java operand that is no regular file
                    return usage(err, file.isDirectory() ? "not a file: " + f : e.getMessage());
                }
            }
        }
        Boolean ok;
        boolean compiledRan;
        Log log;
        JavaCompiler comp;
        // javac's API's Arguments.init (errorMode ILLEGAL_ARGUMENT, jdk26u Arguments.java:250-262): an option it refuses
        // (one outside its BASIC group, a bad value, --release's unsupported version) is javac's command line's
        // Arguments.init error, printed once and followed by the usage (Arguments.java:194-205), status 2
        final JavacTaskImpl task;
        try {
            task = (JavacTaskImpl) JavacTool.create().getTask(err, fm, null, opts,
                    classNames.isEmpty() ? null : classNames, units);
        } catch (IllegalArgumentException e) {
            // (each option's own value is judged above; what is left is what Arguments counts as an error, --release's)
            return usage(err, unprefixed(e.getMessage()));
        }
        try {
            // javac's Main.compile: the file manager given the context once the options are
            // processed ("reinit with options"), before they are validated
            Context context = task.getContext();
            fm.setContext(context);
            // javac's Main.compile hands the file manager its options once it has the context
            // (BaseFileManager.handleOptions): a module path of missing elements, each warned of
            if (modulePath != null) {
                fm.handleOption(Option.MODULE_PATH, modulePath);
            }
            log = Log.instance(context);
            // javac's Arguments.validate, once every option is judged: no operand is allowed with an INFO option, nothing
            // then compiled, and with --module, whose module's files javac gathers itself (jdk26u Arguments.java:424-481)
            if (units.isEmpty() && classNames.isEmpty() && !module) {
                if (shown) {
                    return 0;
                }
                err.println("error: no source files" + (processingAsked(Options.instance(context)) ? " or class names" : ""));
                err.flush();
                return 2;
            }
            // javac's Main.compile: Arguments.validate after the file manager's options, its checkDirectory over -d, -s
            // and -h (jdk26u Main.java:262-280, Arguments.java:483-491): log.error, no usage, status 2, nothing compiled
            String nd = notDirectory(outV, sourceOutV, headerOutV);
            if (nd != null) {
                err.println("error: not a directory: " + nd);
                err.flush();
                return 2;
            }
            // whether JavaCompiler.compile ran (it prints the counts at its end, whatever stopped it): its
            // COMPILATION event, the listener removed at once so that no later taskListener.isEmpty() sees it
            // (compile's todo.retainFiles, the events' guards); a source read is no witness, an error of
            // compile's annotation processing (-processor NotThere -proc:only, t07537) stops it before parsing
            boolean[] compiled = {false};
            TaskListener entered = new TaskListener() {
                @Override
                public void started(TaskEvent e) {
                    if (e.getKind() == TaskEvent.Kind.COMPILATION) {
                        compiled[0] = true;
                        task.removeTaskListener(this);
                    }
                }
            };
            task.addTaskListener(entered);
            ok = task.call();
            compiledRan = compiled[0];
            // the context's compiler (the task's cleanup closed it; its counts' printing needs the log alone)
            comp = JavaCompiler.instance(context);
        } catch (IllegalArgumentException | IllegalStateException e) {
            // the API's Arguments.validate (errorMode ILLEGAL_STATE): javac's command line logs it, no usage
            err.println("error: " + unprefixed(e.getMessage()));
            err.flush();
            return 2;
        }
        // an error of the task's preparation (a plug-in not found, -Werror over Arguments' warnings):
        // javac's API task returns before JavaCompiler.compile, whose end prints the counts; Main.compile
        // goes on into it (the files are parsed, nothing more after the error), so its counts are printed
        if (!ok && !compiledRan) {
            comp.printCount("error", comp.errorCount());
            comp.printCount("warn", comp.warningCount());
        }
        // -XDexpectKeys=KEY,...: Main.compile's verdict over the compilation's
        if (log.expectDiagKeys != null) {
            if (log.expectDiagKeys.isEmpty()) {
                log.printRawLines("all expected diagnostics found");
                ok = true;
            } else {
                log.printRawLines("expected diagnostic keys not found: " + log.expectDiagKeys);
                ok = false;
            }
        }
        log.flush();
        err.flush();
        return ok ? 0 : 1;
    }

    public static int run(String[] argv) throws IOException {
        return run(argv, new PrintWriter(System.out, true), new PrintWriter(System.err, true));
    }

    /**
     * javac's command line against the platform javax.tools' system compiler attributes against
     * (SystemCompiler's property jdk.internal.jrt.javac.platform, each of its directories a
     * --platform), its diagnostics to err, what --version and --help print to stdout: what com.sun.tools.javac.Main's compile methods do on
     * javac's tool (their variant, overlay/jdk/javac/variants/JavacMain.ae; F6,
     * doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F6"). An I/O error is a bad command line's
     * status, 2, its message on err.
     */
    public static int runOnPlatform(String[] argv, PrintWriter stdout, PrintWriter err) {
        List<String> args = new ArrayList<>();
        String p = System.getProperty(SystemCompiler.PLATFORM);
        if (p != null && !p.isEmpty()) {
            for (String d : p.split(File.pathSeparator)) {
                args.add("--platform");
                args.add(d);
            }
        }
        for (String a : argv) {
            args.add(a);
        }
        try {
            return run(args.toArray(new String[0]), stdout, err);
        } catch (IOException e) {
            err.println("error: " + e.getMessage());
            err.flush();
            return 2;
        }
    }

    public static void main(String[] args) throws IOException {
        System.exit(run(args));
    }
}
