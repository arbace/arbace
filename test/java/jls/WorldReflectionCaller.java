/*
 * @test
 * @summary The caller of a reflective call is the code that makes it (compiled-caller-1212): the world's own reflection
 *          on its own private fields passes, as the JDK's Reflection.getCallerClass names the world's class (GSSContextImpl's
 *          copy constructor, which jdk.security.jgss's Extender reaches for every context GSSManager creates: Field.get
 *          and Field.set of each non-static field it declares; compiled, jrt's caller walk had passed over it into the
 *          program's class, t08196, t08197, t10706); the program's own reflective access is still the program's class's:
 *          a private field of the world's class, a private field and a private constructor of another top-level class
 *          refused with IllegalAccessException, directly, through Method.invoke of Field.get and through Class.newInstance
 *          (the negative controls), a nestmate's and its own private fields read
 */
import java.lang.reflect.Field;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import org.ietf.jgss.GSSContext;
import org.ietf.jgss.GSSManager;
import org.ietf.jgss.GSSName;
import org.ietf.jgss.Oid;

public class WorldReflectionCaller {
    private static int own = 3;

    static class Nested {
        private int y = 7;
    }

    interface Access {
        Object run() throws Exception;
    }

    static void attempt(String what, Access a) {
        try {
            System.out.println(what + ": " + a.run());
        } catch (InvocationTargetException e) {
            System.out.println(what + ": InvocationTargetException caused by " + e.getCause().getClass().getName());
        } catch (Exception e) {
            System.out.println(what + ": " + e.getClass().getName());
        }
    }

    @SuppressWarnings("deprecation")
    public static void main(String[] args) throws Exception {
        // the world's own: an initiator context, which Extender copies (GSSContextImpl(GSSContextImpl)); a realm named
        // so that Kerberos's name has one (nothing asks the KDC: the context is not initiated)
        System.setProperty("java.security.krb5.realm", "EXAMPLE.COM");
        System.setProperty("java.security.krb5.kdc", "kdc.example.com");
        GSSManager m = GSSManager.getInstance();
        Oid krb5 = new Oid("1.2.840.113554.1.2.2");
        GSSName peer = m.createName("host@server.example", GSSName.NT_HOSTBASED_SERVICE);
        GSSContext ctx = m.createContext(peer, krb5, null, 1234);
        System.out.println("context: " + ctx.getClass().getName());
        System.out.println("isInitiator: " + ctx.isInitiator() + ", lifetime: " + ctx.getLifetime() + ", mech: "
                           + ctx.getMech() + ", peer: " + ctx.getTargName());

        // the program's: a private field of the world's class (the copy constructor's), refused
        Field state = Class.forName("sun.security.jgss.GSSContextImpl").getDeclaredField("currentState");
        attempt("world private field", () -> state.get(ctx));
        ctx.dispose();

        // another top-level class's private members, refused: directly, through Method.invoke of Field.get, through
        // Class.newInstance
        Secret s = Secret.make();
        Field x = Secret.class.getDeclaredField("x");
        attempt("other class's private field", () -> x.get(s));
        Method get = Field.class.getMethod("get", Object.class);
        attempt("Field.get by Method.invoke", () -> get.invoke(x, s));
        attempt("private constructor by Class.newInstance", () -> Secret.class.newInstance());
        attempt("private method", () -> Secret.class.getDeclaredMethod("hidden").invoke(s));

        // a nestmate's and its own, allowed
        attempt("nestmate's private field", () -> Nested.class.getDeclaredField("y").get(new Nested()));
        attempt("own private static field", () -> WorldReflectionCaller.class.getDeclaredField("own").get(null));
        // made accessible, allowed
        attempt("other class's private field, accessible", () -> { x.setAccessible(true); return x.get(s); });
    }
}

class Secret {
    private int x = 42;

    private Secret() {
    }

    static Secret make() {
        return new Secret();
    }

    private String hidden() {
        return "hidden";
    }
}
