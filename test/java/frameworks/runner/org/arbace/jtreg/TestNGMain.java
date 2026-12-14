/*
 * The vendored frameworks' runner for TestNG (JB6, doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JB6 (light)"): the
 * main a `@run testng C` action becomes when bin/java-check's plan takes the vendored frameworks
 * (JAVA_CHECK_FRAMEWORKS=vendored; java.check/runner-of), beside the clean-room org.arbace.jtreg.Runner (JCS331 (a)), the
 * default. Run as `TestNGMain testng C` (the clean-room runner's arguments). TestNG 7.3.0 (test/java/frameworks/forms/testng) runs C's tests as jtreg's
 * TestNGRunner does: one class, no default listeners or reports, a listener of its own.
 *
 * The verdict is jtreg's: the run fails (an AssertionError out of main, status 1) when a test or a configuration
 * (container) failed, or when no test ran; a skipped test is not a failure. The summary is printed, as jtreg's
 * runners print theirs, not compared. One class a framework: a test's source set holds only its own framework's
 * runner. Arbace's own (EPL 1.0); it names only the framework's public API.
 */
package org.arbace.jtreg;

import org.testng.ITestResult;
import org.testng.TestListenerAdapter;
import org.testng.TestNG;

public final class TestNGMain {
    private TestNGMain() {
    }

    public static void main(String[] args) throws Exception {
        if (args.length != 2 || !args[0].equals("testng")) {
            throw new IllegalArgumentException("usage: TestNGMain testng CLASS");
        }
        Class<?> c = Class.forName(args[1], true, TestNGMain.class.getClassLoader());
        TestListenerAdapter l = new TestListenerAdapter();
        TestNG tng = new TestNG(false);
        tng.setVerbose(0);
        tng.setTestClasses(new Class<?>[] {c});
        tng.addListener(l);
        tng.run();
        int passed = l.getPassedTests().size(), failed = l.getFailedTests().size(), skipped = l.getSkippedTests().size();
        int confFailed = l.getConfigurationFailures().size();
        for (ITestResult r : l.getFailedTests()) {
            System.out.println("FAILED: " + r.getMethod().getQualifiedName());
            if (r.getThrowable() != null) {
                r.getThrowable().printStackTrace(System.out);
            }
        }
        for (ITestResult r : l.getConfigurationFailures()) {
            System.out.println("FAILED CONFIGURATION: " + r.getMethod().getQualifiedName());
            if (r.getThrowable() != null) {
                r.getThrowable().printStackTrace(System.out);
            }
        }
        System.out.println("===============================================");
        System.out.println("Total tests run: " + (passed + failed + skipped) + ", Passes: " + passed + ", Failures: "
                           + failed + ", Skips: " + skipped + ", Configuration failures: " + confFailed);
        System.out.println("===============================================");
        if (failed > 0 || confFailed > 0 || tng.hasFailure()) {
            throw new AssertionError("TestNG: " + failed + " tests and " + confFailed + " configurations failed");
        }
        if (passed + failed + skipped == 0) {
            throw new AssertionError("TestNG: no test ran in " + c.getName());
        }
    }
}
