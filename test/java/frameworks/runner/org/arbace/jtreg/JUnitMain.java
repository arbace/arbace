/*
 * The vendored frameworks' runner for JUnit 5 (JB6, doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JB6 (light)"): the
 * main a `@run junit C` action becomes when bin/java-check's plan takes the vendored frameworks
 * (JAVA_CHECK_FRAMEWORKS=vendored; java.check/runner-of), beside the clean-room org.arbace.jtreg.Runner (JCS331 (a)), the
 * default. Run as `JUnitMain junit C` (the clean-room runner's arguments). The JUnit platform 1.13.4 runs C on Jupiter 5.13.4
 * (test/java/frameworks/forms/junit5) as jtreg's JUnitRunner does: the class selected, a summary listener; the engine
 * and the listener registered here, not found by ServiceLoader (no META-INF/services in the test world).
 *
 * The verdict is jtreg's: the run fails (an AssertionError out of main, status 1) when a test or a configuration
 * (container) failed, or when no test ran; a skipped test is not a failure. The summary is printed, as jtreg's
 * runners print theirs, not compared. One class a framework: a test's source set holds only its own framework's
 * runner. Arbace's own (EPL 1.0); it names only the framework's public API.
 */
package org.arbace.jtreg;

import java.io.PrintWriter;
import org.junit.jupiter.engine.JupiterTestEngine;
import org.junit.platform.launcher.Launcher;
import org.junit.platform.launcher.LauncherDiscoveryRequest;
import org.junit.platform.launcher.core.LauncherConfig;
import org.junit.platform.launcher.core.LauncherDiscoveryRequestBuilder;
import org.junit.platform.launcher.core.LauncherFactory;
import org.junit.platform.launcher.listeners.SummaryGeneratingListener;
import org.junit.platform.launcher.listeners.TestExecutionSummary;
import static org.junit.platform.engine.discovery.DiscoverySelectors.selectClass;

public final class JUnitMain {
    private JUnitMain() {
    }

    public static void main(String[] args) throws Exception {
        if (args.length != 2 || !args[0].equals("junit")) {
            throw new IllegalArgumentException("usage: JUnitMain junit CLASS");
        }
        Class<?> c = Class.forName(args[1], true, JUnitMain.class.getClassLoader());
        SummaryGeneratingListener l = new SummaryGeneratingListener();
        LauncherConfig config = LauncherConfig.builder()
            .enableTestEngineAutoRegistration(false)
            .enableLauncherSessionListenerAutoRegistration(false)
            .enableLauncherDiscoveryListenerAutoRegistration(false)
            .enablePostDiscoveryFilterAutoRegistration(false)
            .enableTestExecutionListenerAutoRegistration(false)
            .addTestEngines(new JupiterTestEngine())
            .addTestExecutionListeners(l)
            .build();
        Launcher launcher = LauncherFactory.create(config);
        LauncherDiscoveryRequest request = LauncherDiscoveryRequestBuilder.request().selectors(selectClass(c)).build();
        launcher.execute(request);
        TestExecutionSummary s = l.getSummary();
        PrintWriter out = new PrintWriter(System.out, true);
        s.printTo(out);
        s.printFailuresTo(out, 25);
        out.flush();
        if (s.getTotalFailureCount() > 0) {
            throw new AssertionError("JUnit: " + s.getTestsFailedCount() + " tests and " + s.getContainersFailedCount()
                                     + " containers failed");
        }
        if (s.getTestsStartedCount() == 0) {
            throw new AssertionError("JUnit: no test ran in " + c.getName());
        }
    }
}
