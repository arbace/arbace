/*
 * @test
 * @summary java.base's errors and exceptions (Java SE API): BootstrapMethodError, ClassCircularityError,
 *          ClassFormatError, UnsupportedClassVersionError, NoSuchFieldError, UnknownError,
 *          EnumConstantNotPresentException, MatchException (JLS 14.30.2: a record pattern's accessor that
 *          throws), java.io.CharConversionException, java.lang.reflect.InaccessibleObjectException: their
 *          constructors, messages, causes and superclasses
 */
import java.io.CharConversionException;
import java.io.IOException;
import java.lang.reflect.InaccessibleObjectException;

public class BaseErrors {
    record Box(int v) {
        public int v() {
            throw new IllegalStateException("accessor fails");
        }
    }

    static void show(String what, Throwable t) {
        System.out.println(what + ": " + t + " | message=" + t.getMessage() + " | cause=" + t.getCause()
                           + " | super=" + t.getClass().getSuperclass().getName());
    }

    static int unbox(Object o) {
        return switch (o) {
            case Box(int v) -> v;
            default -> -1;
        };
    }

    public static void main(String[] args) {
        Throwable cause = new RuntimeException("root");
        show("BootstrapMethodError()", new BootstrapMethodError());
        show("BootstrapMethodError(s)", new BootstrapMethodError("bsm"));
        show("BootstrapMethodError(s, t)", new BootstrapMethodError("bsm", cause));
        show("BootstrapMethodError(t)", new BootstrapMethodError(cause));
        show("ClassCircularityError()", new ClassCircularityError());
        show("ClassCircularityError(s)", new ClassCircularityError("A -> B -> A"));
        show("ClassFormatError()", new ClassFormatError());
        show("ClassFormatError(s)", new ClassFormatError("bad magic"));
        show("UnsupportedClassVersionError()", new UnsupportedClassVersionError());
        show("UnsupportedClassVersionError(s)", new UnsupportedClassVersionError("99.0"));
        show("NoSuchFieldError()", new NoSuchFieldError());
        show("NoSuchFieldError(s)", new NoSuchFieldError("count"));
        show("UnknownError()", new UnknownError());
        show("UnknownError(s)", new UnknownError("?"));
        show("MatchException(s, t)", new MatchException("no match", cause));
        show("MatchException(null, null)", new MatchException(null, null));
        show("CharConversionException()", new CharConversionException());
        show("CharConversionException(s)", new CharConversionException("bad byte"));
        show("InaccessibleObjectException()", new InaccessibleObjectException());
        show("InaccessibleObjectException(s)", new InaccessibleObjectException("not open"));

        EnumConstantNotPresentException e = new EnumConstantNotPresentException(Thread.State.class, "NAPPING");
        show("EnumConstantNotPresentException", e);
        System.out.println("enumType=" + e.enumType().getName() + " constantName=" + e.constantName());

        System.out.println("UnsupportedClassVersionError is a ClassFormatError: "
                           + (new UnsupportedClassVersionError() instanceof ClassFormatError));
        System.out.println("ClassFormatError is a LinkageError: " + (new ClassFormatError() instanceof LinkageError));
        System.out.println("NoSuchFieldError is an IncompatibleClassChangeError: "
                           + (new NoSuchFieldError() instanceof IncompatibleClassChangeError));
        System.out.println("UnknownError is a VirtualMachineError: " + (new UnknownError() instanceof VirtualMachineError));
        System.out.println("CharConversionException is an IOException: " + (new CharConversionException() instanceof IOException));

        try {
            throw new CharConversionException("thrown");
        } catch (IOException x) {
            System.out.println("caught as IOException: " + x.getMessage());
        }

        try {
            unbox(new Box(3));
            System.out.println("no MatchException");
        } catch (MatchException m) {
            show("MatchException from a pattern", m);
        }
    }
}
