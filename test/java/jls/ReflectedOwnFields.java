/*
 * @test
 * @summary The world's own code reading a world class's non-public fields by reflection (providers-fix-1212): jgss's
 *          GSSContextImpl copy constructor, which jdk.security.jgss's Extender reaches for every context GSSManager
 *          creates (ExtendedGSSContextImpl copies each non-static field GSSContextImpl declares by getDeclaredFields,
 *          Field.get and Field.set; t08196 MSOID and t08197 MechTokenMissing failed on the copy's null gssManager);
 *          GcInfo's builder, which a GC notification's CompositeData reads by getDeclaredField
 *          (GarbageCollectionNotifInfoCompositeData, GcInfoCompositeData); VerificationType's constants, which its toString
 *          names by getDeclaredFields. Against the JDK's run: the classes' declared fields, an initiator context's state
 *          after the copy (the controls: isInitiator, the lifetime, the mechanism and the peer are the constructor's, not
 *          the fields' defaults), and a GC notification's data
 */
import java.lang.management.GarbageCollectorMXBean;
import java.lang.management.ManagementFactory;
import java.lang.reflect.Field;
import java.lang.reflect.Modifier;
import java.util.List;
import java.util.TreeSet;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicReference;
import javax.management.Notification;
import javax.management.NotificationEmitter;
import javax.management.NotificationListener;
import javax.management.openmbean.CompositeData;
import com.sun.management.GarbageCollectionNotificationInfo;
import org.ietf.jgss.GSSContext;
import org.ietf.jgss.GSSManager;
import org.ietf.jgss.GSSName;
import org.ietf.jgss.Oid;

public class ReflectedOwnFields {
    static void fields(String className, boolean instanceOnly) throws Exception {
        TreeSet<String> lines = new TreeSet<>();
        for (Field f : Class.forName(className).getDeclaredFields()) {
            if (instanceOnly && Modifier.isStatic(f.getModifiers())) continue;
            lines.add(f.getName() + " " + Modifier.toString(f.getModifiers()) + " " + f.getType().getName());
        }
        System.out.println(className + ": " + lines.size() + (instanceOnly ? " instance fields" : " fields"));
        for (String l : lines) System.out.println("  " + l);
    }

    public static void main(String[] args) throws Exception {
        fields("sun.security.jgss.GSSContextImpl", true);
        // GcInfo: the two fields GcInfoCompositeData reads (its others are not reflected on)
        for (String n : List.of("builder", "extAttributes")) {
            Field f = Class.forName("com.sun.management.GcInfo").getDeclaredField(n);
            System.out.println("com.sun.management.GcInfo." + n + ": " + Modifier.toString(f.getModifiers()) + " "
                               + f.getType().getName());
        }
        fields("jdk.internal.classfile.impl.verifier.VerificationType", false);

        // an initiator context: GSSManagerImpl wraps it (Extender: ExtendedGSSContextImpl, the copy constructor); a realm
        // named so that Kerberos's name has one (nothing asks the KDC: the context is not initiated)
        System.setProperty("java.security.krb5.realm", "EXAMPLE.COM");
        System.setProperty("java.security.krb5.kdc", "kdc.example.com");
        GSSManager m = GSSManager.getInstance();
        Oid krb5 = new Oid("1.2.840.113554.1.2.2");
        GSSName peer = m.createName("host@server.example", GSSName.NT_HOSTBASED_SERVICE);
        GSSContext ctx = m.createContext(peer, krb5, null, 1234);
        System.out.println("context: " + ctx.getClass().getName());
        System.out.println("isInitiator: " + ctx.isInitiator());
        System.out.println("lifetime: " + ctx.getLifetime());
        System.out.println("mech: " + ctx.getMech());
        System.out.println("peer: " + ctx.getTargName());
        System.out.println("established: " + ctx.isEstablished());
        ctx.requestMutualAuth(false);
        System.out.println("mutual: " + ctx.getMutualAuthState());
        ctx.dispose();

        // a GC notification's data (every collector's: which reports a System.gc() is the VM's):
        // GarbageCollectionNotifInfoCompositeData reads GcInfo's builder by reflection
        CountDownLatch seen = new CountDownLatch(1);
        AtomicReference<String> got = new AtomicReference<>();
        NotificationListener l = (Notification n, Object hb) -> {
            if (!GarbageCollectionNotificationInfo.GARBAGE_COLLECTION_NOTIFICATION.equals(n.getType())) return;
            GarbageCollectionNotificationInfo info =
                GarbageCollectionNotificationInfo.from((CompositeData) n.getUserData());
            if (got.compareAndSet(null, "id>0 " + (info.getGcInfo().getId() > 0)
                                  + ", duration>=0 " + (info.getGcInfo().getDuration() >= 0)
                                  + ", has gc name " + !info.getGcName().isEmpty())) {
                seen.countDown();
            }
        };
        List<GarbageCollectorMXBean> gcs = ManagementFactory.getGarbageCollectorMXBeans();
        int emitters = 0;
        for (GarbageCollectorMXBean b : gcs) {
            if (b instanceof NotificationEmitter e) { e.addNotificationListener(l, null, null); emitters++; }
        }
        System.out.println("gc emitters>0: " + (emitters > 0));
        for (int i = 0; i < 20 && seen.getCount() > 0; i++) {
            byte[][] junk = new byte[64][];
            for (int j = 0; j < junk.length; j++) junk[j] = new byte[1 << 16];
            System.gc();
            seen.await(500, TimeUnit.MILLISECONDS);
        }
        System.out.println("gc notification: " + (seen.getCount() == 0 ? got.get() : "none within 10 s"));
        for (GarbageCollectorMXBean b : gcs) {
            if (b instanceof NotificationEmitter e) e.removeNotificationListener(l);
        }
    }
}
