// Arbace's own declaration stub (test/java/frameworks/frameworks.edn, :stubs): the part of the API TestNG 7.3.0 names,
// written from the API's public documentation, no code of it; no behaviour. Guice is optional in TestNG: its own @Guice
// integration alone reaches it (jtreg ships guice 5.1.0, which no jdk26u test uses).
package com.google.inject;

public interface Injector {
    <T> T getInstance(Class<T> type);
}
