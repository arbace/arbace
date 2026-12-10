// Arbace's own declaration stub (test/java/frameworks/frameworks.edn, :stubs): the part of the API TestNG 7.3.0 names,
// written from the API's public documentation, no code of it; no behaviour. Guice itself is not in the
// test world: an injector asked for is an UnsupportedOperationException.
package com.google.inject;

public final class Guice {
    private Guice() {
    }

    public static Injector createInjector(Stage stage, Module... modules) {
        throw new UnsupportedOperationException("Guice is not in Arbace's test world (test/java/frameworks/stubs)");
    }
}
