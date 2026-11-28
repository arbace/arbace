/*
 * Copyright (c) 2003, 2024, Oracle and/or its affiliates. All rights reserved.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * This code is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 only, as
 * published by the Free Software Foundation.  Oracle designates this
 * particular file as subject to the "Classpath" exception as provided
 * by Oracle in the LICENSE file that accompanied this code.
 *
 * This code is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * version 2 for more details (a copy is included in the LICENSE file that
 * accompanied this code).
 *
 * You should have received a copy of the GNU General Public License version
 * 2 along with this work; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 * Please contact Oracle, 500 Oracle Parkway, Redwood Shores, CA 94065 USA
 * or visit www.oracle.com if you need additional information or have any
 * questions.
 */

/*
 * Arbace (overlay/jdk, doc/classes/JAVA-DEFERRED-TRIAGE.md, F13, "As built: F13 (write-ahead)"; JCS161 (a)): jrt's
 * java.lang.management.ManagementFactory, jdk26u's (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.management/share/classes/java/lang/management/ManagementFactory.java) without JMX (JCS95 (a)), but since
 * JMX-1 (JCS263, "As built: JMX-1 (write-ahead)") the platform MBean server (getPlatformMBeanServer: jdk26u's, over
 * the table below, each bean registered by jdk26u's addMXBean under its own ObjectName) and newPlatformMXBeanProxy
 * (jdk26u's, over JMX.newMXBeanProxy); not the getPlatformMXBean(s) that take an MBeanServerConnection
 * (newPlatformMXBeanProxy and the getPlatformMXBean(s) taking one), no PlatformMBeanProvider found by
 * ServiceLoader. The platform components are a table of jrt's own, in jdk26u's precedence (jdk.management's
 * provider before java.management's): the threads' bean (jdk.management's HotSpotThreadImpl, which is also a
 * com.sun.management.ThreadMXBean), the runtime's (sun.management.RuntimeImpl) and the operating system's
 * (jdk.management's OperatingSystemImpl, also the com.sun.management and Unix interfaces); since n-java-f13
 * ("As built: n-java-f13") the class loading and memory beans (sun.management's ClassLoadingImpl, MemoryImpl) and the
 * memory pools, managers and collectors (MemoryPoolImpl, MemoryManagerImpl, jdk.management's GarbageCollectorExtImpl,
 * also the com.sun.management interface: jdk26u's VM's beans, made by jrt's sun.management.JrtManagement), each
 * registered in the platform MBean server under its name; since java-small-1128 the buffer pools' beans (jdk26u's
 * BUFFER_POOL component, sun.management.ManagementFactoryHelper's getBufferPoolMXBeans: pools of no native memory, the
 * Go build's direct and mapped buffers heap buffers, JCS152 (a)); the HotSpot diagnostic bean is F13's later slice:
 * asking for it throws UnsupportedOperationException, naming the slice. The compilation bean is
 * absent (n-java-mx, 2026-11-18): the Go build has no JIT compiler, so getCompilationMXBean answers null and
 * getPlatformMXBeans an empty list, as jdk26u's do on a VM without a compilation system (-Xint: no
 * sun.management.compiler, ManagementFactoryHelper's getCompilationMXBean null). The constants and the getters' contracts are jdk26u's. Copyright (c) Oracle and/or its affiliates, under
 * the GNU General Public License version 2 with the Classpath Exception, as the notice above says (LICENSE.md).
 */
package java.lang.management;

import javax.management.DynamicMBean;
import javax.management.InstanceAlreadyExistsException;
import javax.management.InstanceNotFoundException;
import javax.management.JMX;
import javax.management.MBeanServerConnection;
import javax.management.MBeanRegistrationException;
import javax.management.MBeanServer;
import javax.management.MBeanServerFactory;
import javax.management.MalformedObjectNameException;
import javax.management.NotCompliantMBeanException;
import javax.management.NotificationEmitter;
import javax.management.ObjectName;
import javax.management.StandardEmitterMBean;
import javax.management.StandardMBean;
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public class ManagementFactory {
    // A class with only static fields and methods.
    private ManagementFactory() {};

    public static final String CLASS_LOADING_MXBEAN_NAME =
        "java.lang:type=ClassLoading";

    public static final String COMPILATION_MXBEAN_NAME =
        "java.lang:type=Compilation";

    public static final String MEMORY_MXBEAN_NAME =
        "java.lang:type=Memory";

    public static final String OPERATING_SYSTEM_MXBEAN_NAME =
        "java.lang:type=OperatingSystem";

    public static final String RUNTIME_MXBEAN_NAME =
        "java.lang:type=Runtime";

    public static final String THREAD_MXBEAN_NAME =
        "java.lang:type=Threading";

    public static final String GARBAGE_COLLECTOR_MXBEAN_DOMAIN_TYPE =
        "java.lang:type=GarbageCollector";

    public static final String MEMORY_MANAGER_MXBEAN_DOMAIN_TYPE=
        "java.lang:type=MemoryManager";

    public static final String MEMORY_POOL_MXBEAN_DOMAIN_TYPE=
        "java.lang:type=MemoryPool";

    public static ClassLoadingMXBean getClassLoadingMXBean() {
        return getPlatformMXBean(ClassLoadingMXBean.class);
    }

    public static MemoryMXBean getMemoryMXBean() {
        return getPlatformMXBean(MemoryMXBean.class);
    }

    public static ThreadMXBean getThreadMXBean() {
        return getPlatformMXBean(ThreadMXBean.class);
    }

    public static RuntimeMXBean getRuntimeMXBean() {
        return getPlatformMXBean(RuntimeMXBean.class);
    }

    public static CompilationMXBean getCompilationMXBean() {
        return getPlatformMXBean(CompilationMXBean.class);
    }

    public static OperatingSystemMXBean getOperatingSystemMXBean() {
        return getPlatformMXBean(OperatingSystemMXBean.class);
    }

    public static List<MemoryPoolMXBean> getMemoryPoolMXBeans() {
        return getPlatformMXBeans(MemoryPoolMXBean.class);
    }

    public static List<MemoryManagerMXBean> getMemoryManagerMXBeans() {
        return getPlatformMXBeans(MemoryManagerMXBean.class);
    }

    public static List<GarbageCollectorMXBean> getGarbageCollectorMXBeans() {
        return getPlatformMXBeans(GarbageCollectorMXBean.class);
    }

    // jrt: the platform's management interfaces (jdk26u's DefaultPlatformMBeanProvider's and
    // jdk.management's PlatformMBeanProviderImpl's), and the ones whose bean the Go build makes
    private static final String[] PLATFORM_INTERFACES = {
        "java.lang.management.ClassLoadingMXBean", "java.lang.management.CompilationMXBean",
        "java.lang.management.MemoryMXBean", "java.lang.management.GarbageCollectorMXBean",
        "java.lang.management.MemoryManagerMXBean", "java.lang.management.MemoryPoolMXBean",
        "java.lang.management.OperatingSystemMXBean", "java.lang.management.PlatformLoggingMXBean",
        "java.lang.management.RuntimeMXBean", "java.lang.management.ThreadMXBean",
        "java.lang.management.BufferPoolMXBean", "com.sun.management.GarbageCollectorMXBean",
        "com.sun.management.OperatingSystemMXBean", "com.sun.management.UnixOperatingSystemMXBean",
        "com.sun.management.ThreadMXBean", "com.sun.management.HotSpotDiagnosticMXBean"
    };

    private static boolean isPlatformInterface(Class<?> c) {
        String n = c.getName();
        for (String p : PLATFORM_INTERFACES) {
            if (p.equals(n)) {
                return true;
            }
        }
        return false;
    }

    /**
     * Whether the platform interface's component has no bean in the Go build, as jdk26u's compilation component on a
     * VM without a JIT compiler (n-java-mx): getPlatformMXBean answers null and getPlatformMXBeans an empty list.
     */
    private static boolean absent(Class<?> intf) {
        return intf.getName().equals("java.lang.management.CompilationMXBean");
    }

    /** The singleton bean of a platform interface the Go build makes, else null. */
    private static PlatformManagedObject singleton(Class<?> intf) {
        String n = intf.getName();
        if (n.equals("java.lang.management.ThreadMXBean") || n.equals("com.sun.management.ThreadMXBean")) {
            return threadBean();
        }
        if (n.equals("java.lang.management.PlatformLoggingMXBean")) {
            // JCS281 (b): the platform logging bean (jdk26u's ManagementFactoryHelper.PlatformLoggingImpl)
            return sun.management.ManagementFactoryHelper.getPlatformLoggingMXBean();
        }
        if (n.equals("java.lang.management.RuntimeMXBean")) {
            return sun.management.ManagementFactoryHelper.getRuntimeMXBean();
        }
        if (n.equals("java.lang.management.OperatingSystemMXBean")
                || n.equals("com.sun.management.OperatingSystemMXBean")
                || n.equals("com.sun.management.UnixOperatingSystemMXBean")) {
            return osBean();
        }
        // n-java-f13
        if (n.equals("java.lang.management.ClassLoadingMXBean")) {
            return sun.management.ManagementFactoryHelper.getClassLoadingMXBean();
        }
        if (n.equals("java.lang.management.MemoryMXBean")) {
            return sun.management.ManagementFactoryHelper.getMemoryMXBean();
        }
        return null;
    }

    /**
     * n-java-f13: the beans of a platform interface that may have more than one (jdk26u's components that are not
     * singletons: the pools, the managers, the collectors, java.lang.management's and com.sun.management's alike, as
     * jdk.management's provider gives the same GarbageCollectorExtImpl beans for both), else null.
     */
    private static List<? extends PlatformManagedObject> multiple(Class<?> intf) {
        String n = intf.getName();
        if (n.equals("java.lang.management.MemoryPoolMXBean")) {
            return sun.management.ManagementFactoryHelper.getMemoryPoolMXBeans();
        }
        if (n.equals("java.lang.management.MemoryManagerMXBean")) {
            return sun.management.ManagementFactoryHelper.getMemoryManagerMXBeans();
        }
        if (n.equals("java.lang.management.GarbageCollectorMXBean")
                || n.equals("com.sun.management.GarbageCollectorMXBean")) {
            List<PlatformManagedObject> l = new ArrayList<>();
            for (GarbageCollectorMXBean gc : sun.management.ManagementFactoryHelper.getGarbageCollectorMXBeans()) {
                if (intf.isInstance(gc)) {
                    l.add(gc);
                }
            }
            return l;
        }
        // java-small-1128: jdk26u's BUFFER_POOL component
        if (n.equals("java.lang.management.BufferPoolMXBean")) {
            return sun.management.ManagementFactoryHelper.getBufferPoolMXBeans();
        }
        return null;
    }

    private static com.sun.management.internal.HotSpotThreadImpl threadImpl;

    private static synchronized PlatformManagedObject threadBean() {
        if (threadImpl == null) {
            // jrt: the threads' held monitors and synchronizers recorded from here (F13 slice 3b)
            jdk.internal.jrt.HostManagement.trackLocks0();
            threadImpl = new com.sun.management.internal.HotSpotThreadImpl(
                    sun.management.ManagementFactoryHelper.getVMManagement());
        }
        return threadImpl;
    }

    private static PlatformManagedObject osImpl;

    private static synchronized PlatformManagedObject osBean() {
        if (osImpl == null) {
            osImpl = com.sun.management.internal.JrtPlatformBeans.operatingSystem(
                    sun.management.ManagementFactoryHelper.getVMManagement());
        }
        return osImpl;
    }

    private static MBeanServer platformMBeanServer;

    // jrt (JMX-1): jdk26u's, its platform components the beans the Go build makes (jdk26u registers every
    // PlatformComponent's nameToMBeanMap, the beans' getObjectName()s)
    public static synchronized MBeanServer getPlatformMBeanServer() {
        if (platformMBeanServer == null) {
            platformMBeanServer = MBeanServerFactory.createMBeanServer();
            List<PlatformManagedObject> beans = new ArrayList<>(List.of(
                sun.management.ManagementFactoryHelper.getClassLoadingMXBean(),
                sun.management.ManagementFactoryHelper.getMemoryMXBean(),
                threadBean(), sun.management.ManagementFactoryHelper.getRuntimeMXBean(), osBean(),
                sun.management.ManagementFactoryHelper.getPlatformLoggingMXBean()));
            // n-java-f13: the pools and the managers (the collectors among them), each under its own name
            beans.addAll(sun.management.ManagementFactoryHelper.getMemoryPoolMXBeans());
            beans.addAll(sun.management.ManagementFactoryHelper.getMemoryManagerMXBeans());
            // java-small-1128: the buffer pools, each under its own name
            beans.addAll(sun.management.ManagementFactoryHelper.getBufferPoolMXBeans());
            for (PlatformManagedObject pmo : beans) {
                addMXBean(platformMBeanServer, pmo.getObjectName().getCanonicalName(), pmo);
            }
        }
        return platformMBeanServer;
    }

    // jrt (JMX-1): jdk26u's
    public static <T> T
        newPlatformMXBeanProxy(MBeanServerConnection connection,
                               String mxbeanName,
                               Class<T> mxbeanInterface)
            throws java.io.IOException {

        // Only allow MXBean interfaces from the platform modules loaded by the
        // bootstrap or platform class loader
        final Class<?> cls = mxbeanInterface;
        ClassLoader loader = cls.getClassLoader();
        if (!jdk.internal.misc.VM.isSystemDomainLoader(loader)) {
            throw new IllegalArgumentException(mxbeanName +
                " is not a platform MXBean");
        }

        try {
            final ObjectName objName = new ObjectName(mxbeanName);
            String intfName = mxbeanInterface.getName();
            if (!isInstanceOf(connection, objName, intfName)) {
                throw new IllegalArgumentException(mxbeanName +
                    " is not an instance of " + mxbeanInterface);
            }

            // check if the registered MBean is a notification emitter
            boolean emitter = connection.isInstanceOf(objName, NOTIF_EMITTER);

            // create an MXBean proxy
            return JMX.newMXBeanProxy(connection, objName, mxbeanInterface,
                                      emitter);
        } catch (InstanceNotFoundException|MalformedObjectNameException e) {
            throw new IllegalArgumentException(e);
        }
    }

    private static boolean isInstanceOf(MBeanServerConnection connection,
            ObjectName objName, String intfName)
            throws InstanceNotFoundException, java.io.IOException
    {
        // special case for java.util.logging.LoggingMXBean.
        // java.util.logging.LoggingMXBean is deprecated and
        // replaced with java.lang.management.PlatformLoggingMXBean,
        // so we will consider that any MBean implementing
        // java.lang.management.PlatformLoggingMXBean also implements
        // java.util.logging.LoggingMXBean.
        if ("java.util.logging.LoggingMXBean".equals(intfName)) {
            if (connection.isInstanceOf(objName,
                    PlatformLoggingMXBean.class.getName())) {
                return true;
            }
        }
        return connection.isInstanceOf(objName, intfName);
    }

    private static final String NOTIF_EMITTER =
        "javax.management.NotificationEmitter";

    private static void addMXBean(final MBeanServer mbs, String name, final Object pmo)
    {
        try {
            ObjectName oname = ObjectName.getInstance(name);
            // Make DynamicMBean out of MXBean by wrapping it with a StandardMBean
            final DynamicMBean dmbean;
            if (pmo instanceof DynamicMBean) {
                dmbean = DynamicMBean.class.cast(pmo);
            } else if (pmo instanceof NotificationEmitter) {
                dmbean = new StandardEmitterMBean(pmo, null, true, (NotificationEmitter) pmo);
            } else {
                dmbean = new StandardMBean(pmo, null, true);
            }
            mbs.registerMBean(dmbean, oname);
        } catch (MalformedObjectNameException | InstanceAlreadyExistsException | MBeanRegistrationException | NotCompliantMBeanException e) {
            throw new IllegalArgumentException(e);
        }
    }

    private static UnsupportedOperationException notYet(Class<?> intf) {
        return new UnsupportedOperationException(intf.getName()
            + " is not in the Go build yet (doc/classes/JAVA-DEFERRED-TRIAGE.md, F13's later slices)");
    }

    public static <T extends PlatformManagedObject>
            T getPlatformMXBean(Class<T> mxbeanInterface) {
        if (!isPlatformInterface(mxbeanInterface)) {
            throw new IllegalArgumentException(mxbeanInterface.getName() +
                    " is not a platform management interface");
        }
        if (absent(mxbeanInterface)) {
            return null;
        }
        if (multiple(mxbeanInterface) != null) {
            // jdk26u's: a component that is not a singleton
            throw new IllegalArgumentException(mxbeanInterface.getName() +
                    " can have more than one instance");
        }
        PlatformManagedObject o = singleton(mxbeanInterface);
        if (o == null) {
            throw notYet(mxbeanInterface);
        }
        return mxbeanInterface.cast(o);
    }

    public static <T extends PlatformManagedObject> List<T>
            getPlatformMXBeans(Class<T> mxbeanInterface) {
        if (!isPlatformInterface(mxbeanInterface)) {
            throw new IllegalArgumentException(mxbeanInterface.getName()
                    + " is not a platform management interface");
        }
        List<T> l = new ArrayList<>();
        if (absent(mxbeanInterface)) {
            return l;
        }
        List<? extends PlatformManagedObject> ms = multiple(mxbeanInterface);
        if (ms != null) {
            for (PlatformManagedObject m : ms) {
                l.add(mxbeanInterface.cast(m));
            }
            return l;
        }
        PlatformManagedObject o = singleton(mxbeanInterface);
        if (o == null) {
            throw notYet(mxbeanInterface);
        }
        l.add(mxbeanInterface.cast(o));
        return l;
    }

    // JCS281 (b): jdk26u's getPlatformMXBean(s) over a connection, the platform component of an interface the
    // singleton bean the Go build makes (its object name the component's: jdk26u's PlatformComponent's
    // getObjectNamePattern for a singleton)
    public static <T extends PlatformManagedObject>
            T getPlatformMXBean(MBeanServerConnection connection,
                                Class<T> mxbeanInterface)
        throws java.io.IOException
    {
        if (!isPlatformInterface(mxbeanInterface)) {
            throw new IllegalArgumentException(mxbeanInterface.getName() +
                    " is not a platform management interface");
        }
        if (absent(mxbeanInterface)) {
            // jdk26u's: a proxy of the component's name, which no bean is registered under (IllegalArgumentException)
            return newPlatformMXBeanProxy(connection, COMPILATION_MXBEAN_NAME, mxbeanInterface);
        }
        if (multiple(mxbeanInterface) != null) {
            throw new IllegalArgumentException(mxbeanInterface.getName() +
                    " can have more than one instance");
        }
        PlatformManagedObject o = singleton(mxbeanInterface);
        if (o == null) {
            throw notYet(mxbeanInterface);
        }
        return newPlatformMXBeanProxy(connection, o.getObjectName().getCanonicalName(), mxbeanInterface);
    }

    public static <T extends PlatformManagedObject>
            List<T> getPlatformMXBeans(MBeanServerConnection connection,
                                       Class<T> mxbeanInterface)
        throws java.io.IOException
    {
        if (!isPlatformInterface(mxbeanInterface)) {
            throw new IllegalArgumentException(mxbeanInterface.getName()
                    + " is not a platform management interface");
        }
        List<T> l = new ArrayList<>();
        if (absent(mxbeanInterface)) {
            // jdk26u's: the component's names queried, none registered
            return l;
        }
        List<? extends PlatformManagedObject> ms = multiple(mxbeanInterface);
        if (ms != null) {
            // jdk26u's queries the component's pattern on the connection; here the platform's beans' names
            for (PlatformManagedObject m : ms) {
                l.add(newPlatformMXBeanProxy(connection, m.getObjectName().getCanonicalName(), mxbeanInterface));
            }
            return l;
        }
        PlatformManagedObject o = singleton(mxbeanInterface);
        if (o == null) {
            throw notYet(mxbeanInterface);
        }
        l.add(newPlatformMXBeanProxy(connection, o.getObjectName().getCanonicalName(), mxbeanInterface));
        return l;
    }

    public static Set<Class<? extends PlatformManagedObject>>
           getPlatformManagementInterfaces()
    {
        Set<Class<? extends PlatformManagedObject>> s = new HashSet<>();
        s.add(ThreadMXBean.class);
        s.add(com.sun.management.ThreadMXBean.class);
        s.add(RuntimeMXBean.class);
        s.add(OperatingSystemMXBean.class);
        s.add(com.sun.management.OperatingSystemMXBean.class);
        s.add(com.sun.management.UnixOperatingSystemMXBean.class);
        s.add(PlatformLoggingMXBean.class);
        // n-java-mx: jdk26u's set holds every component's interfaces, the compilation component's though it has no bean
        s.add(CompilationMXBean.class);
        // n-java-f13
        s.add(ClassLoadingMXBean.class);
        s.add(MemoryMXBean.class);
        s.add(MemoryPoolMXBean.class);
        s.add(MemoryManagerMXBean.class);
        s.add(GarbageCollectorMXBean.class);
        s.add(com.sun.management.GarbageCollectorMXBean.class);
        // java-small-1128
        s.add(BufferPoolMXBean.class);
        return Collections.unmodifiableSet(s);
    }
}
