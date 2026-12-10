/*
 * Arbace (overlay/jdk, DECISION 641-1 (a), the user 2026-12-10; doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: JV8's heavy
 * part"): java.lang.Enum.EnumDesc, whose java.lang.Enum is jrt's hand-written Go (go/arbace/jrt/enum.ae), as a top-level
 * class named by the nested class's binary name (Enum$EnumDesc, legal Java), as java/lang/System$Logger.java is (queue 562,
 * JMS4): bin/jrt-convert compiles a $-named overlay apart from java.base's other sources. Its closure is in the world
 * already (java.lang.constant's DynamicConstantDesc, ConstantDescs and ClassDesc, F26's classfile-sources): with it,
 * DynamicConstantDesc's enum canonicalization, j2g's Enum.describeConstable (J2g_EnumDescribeConstable), b2j's and the
 * loader's ConstantBootstraps.invoke of EnumDesc.of (javac's enum labels of a pattern switch) and SwitchBootstraps'
 * EnumDesc labels find the class. The class is jdk26u's (src/java.base/share/classes/java/lang/Enum.java at
 * https://github.com/openjdk/jdk26u baf63fb, lines 321-370), unchanged but its declaration's place: a top-level class, so
 * Class.getDeclaringClass() and getSimpleName() say so (null, "Enum$EnumDesc") where the JDK's nested class says Enum and
 * "EnumDesc". Copyright (c) 2003, 2023, Oracle and/or its affiliates, under the GNU General Public License version 2 with
 * the Classpath Exception (LICENSE.md).
 */
package java.lang;

import java.lang.constant.ClassDesc;
import java.lang.constant.ConstantDescs;
import java.lang.constant.DynamicConstantDesc;
import java.lang.invoke.MethodHandles;

import static java.util.Objects.requireNonNull;

/**
 * A <a href="{@docRoot}/java.base/java/lang/constant/package-summary.html#nominal">nominal descriptor</a> for an
 * {@code enum} constant.
 *
 * @param <E> the type of the enum constant
 *
 * @since 12
 */
public final class Enum$EnumDesc<E extends Enum<E>>
        extends DynamicConstantDesc<E> {

    /**
     * Constructs a nominal descriptor for the specified {@code enum} class and name.
     *
     * @param constantClass a {@link ClassDesc} describing the {@code enum} class
     * @param constantName the unqualified name of the enum constant
     * @throws NullPointerException if any argument is null
     * @jvms 4.2.2 Unqualified Names
     */
    private Enum$EnumDesc(ClassDesc constantClass, String constantName) {
        super(ConstantDescs.BSM_ENUM_CONSTANT, requireNonNull(constantName), requireNonNull(constantClass));
    }

    /**
     * Returns a nominal descriptor for the specified {@code enum} class and name
     *
     * @param <E> the type of the enum constant
     * @param enumClass a {@link ClassDesc} describing the {@code enum} class
     * @param constantName the unqualified name of the enum constant
     * @return the nominal descriptor
     * @throws NullPointerException if any argument is null
     * @jvms 4.2.2 Unqualified Names
     * @since 12
     */
    public static<E extends Enum<E>> Enum$EnumDesc<E> of(ClassDesc enumClass,
                                                         String constantName) {
        return new Enum$EnumDesc<>(enumClass, constantName);
    }

    @Override
    @SuppressWarnings("unchecked")
    public E resolveConstantDesc(MethodHandles.Lookup lookup)
            throws ReflectiveOperationException {
        return Enum.valueOf((Class<E>) constantType().resolveConstantDesc(lookup), constantName());
    }

    @Override
    public String toString() {
        return String.format("EnumDesc[%s.%s]", constantType().displayName(), constantName());
    }
}
