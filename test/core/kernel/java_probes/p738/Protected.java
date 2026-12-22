package p738;

import java.io.ByteArrayOutputStream;
import java.io.PrintStream;

// A protected method of a class of the world called on an object of its subclass: no reflective method names it
// (getMethod lists public members), interp calls it as the subclass's superclass method (CallV's worldSuper).
public class Protected extends PrintStream {
    Protected() { super(new ByteArrayOutputStream()); }

    void check() {
        setError();
        System.out.println("error set: " + checkError());
        clearError();
        System.out.println("error cleared: " + !checkError());
    }

    public static void main(String[] args) {
        new Protected().check();
    }
}
