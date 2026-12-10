/*
 * Arbace (overlay/jdk, doc/go/JAVA-BASE.md, "As built: JB1"): jrt's own java.lang.runtime.SwitchBootstraps for the Go
 * build. jdk26u's (https://github.com/openjdk/jdk26u at baf63fb,
 * src/java.base/share/classes/java/lang/runtime/SwitchBootstraps.java) generates, for each call site, a hidden class
 * whose typeSwitch method tests the labels (java.lang.classfile, defineHiddenClass). j2g compiles switches on patterns,
 * strings and enums statically (J2G-SPEC section 7.8), so this class is reached only when a program calls a bootstrap
 * itself; the Go build has no hidden classes. Here the target is one handle (jdk.internal.jrt.Invokers.handle) whose
 * body interprets the code jdk26u's generateTypeSwitchSkeleton would emit, label for label:
 * Objects.checkIndex(restart, labels.length + 1), -1 for a null target, then the first label from restart that matches
 * (a Class: isNotValidPair's refusals, unconditionalExactnessCheck's unconditional match, a primitive class by the
 * wrapper's instanceof or ExactConversionsSupport's exactness test of the target's numeric value, else isInstance; a
 * String or a Long, Float, Double or Boolean: equals; an Integer: the target's int value, a Number's intValue or a
 * Character's char; an EnumDesc: ResolvedEnumLabels' test, the label resolved by the call site's lookup once, on the
 * first enum of its class it is tested against, and compared by identity, a label that does not resolve matching
 * nothing), else labels.length. enumSwitch keeps jdk26u's two paths: with only constant labels, -1 for null
 * before the index check and the constant's name compared at restart 0 (mappedEnumSwitch), the type switch otherwise.
 * The argument checks and their messages are jdk26u's text. java.lang.Enum.EnumDesc is jrt's overlay
 * java/lang/Enum$EnumDesc.java since DECISION 641-1 (a) (jrt's Enum is hand-written; until then such a label was refused
 * as an illegal type). Not here: the preview labels (Long, Float, Double, Boolean,
 * PreviewFeatures.isEnabled()) are refused as on a JVM without --enable-preview: the Go build runs no preview features.
 * jdk26u's text: Copyright (c) 2017, 2025, Oracle and/or its affiliates, GPL 2 with the Classpath Exception
 * (LICENSE.md); the rest Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang.runtime;

import java.lang.Enum.EnumDesc;
import java.lang.invoke.CallSite;
import java.lang.invoke.ConstantCallSite;
import java.lang.invoke.MethodHandle;
import java.lang.invoke.MethodHandles;
import java.lang.invoke.MethodType;
import java.util.Objects;

import jdk.internal.constant.ConstantUtils;
import jdk.internal.jrt.Invokers;
import sun.invoke.util.Wrapper;

/**
 * Bootstrap methods for linking {@code invokedynamic} call sites that implement
 * the selection functionality of the {@code switch} statement.  The bootstraps
 * take additional static arguments corresponding to the {@code case} labels
 * of the {@code switch}, implicitly numbered sequentially from {@code [0..N)}.
 *
 * @since 21
 */
public final class SwitchBootstraps {

    private SwitchBootstraps() {}

    /** The Go build runs no preview features (jdk26u: PreviewFeatures.isEnabled()). */
    private static final boolean previewEnabled = false;

    private static final MethodType MT_TYPE_SWITCH = MethodType.methodType(int.class, Object.class, int.class);

    // ResolvedEnumLabels' mark of a label that did not resolve (jdk26u's SENTINEL)
    private static final Object SENTINEL = new Object();

    /**
     * Bootstrap method for linking an {@code invokedynamic} call site that
     * implements a {@code switch} on a target of a reference type.
     *
     * @param lookup Represents a lookup context with the accessibility
     *               privileges of the caller.
     * @param invocationName unused, {@code null} is permitted
     * @param invocationType The invocation type of the {@code CallSite} with two parameters,
     *                       a reference type, an {@code int}, and {@code int} as a return type.
     * @param labels case labels - {@code String} and {@code Integer} constants
     *               and {@code Class} and {@code EnumDesc} instances, in any combination
     * @return a {@code CallSite} returning the first matching element
     * @throws NullPointerException     if any argument is {@code null}, unless noted otherwise
     * @throws IllegalArgumentException if any element in the labels array is null, or of an illegal type,
     *                                  or if the invocation type is illegal
     */
    public static CallSite typeSwitch(MethodHandles.Lookup lookup,
                                      String invocationName,
                                      MethodType invocationType,
                                      Object... labels) {
        Class<?> selectorType = invocationType.parameterType(0);
        if (invocationType.parameterCount() != 2
            || (!invocationType.returnType().equals(int.class))
            || !invocationType.parameterType(1).equals(int.class))
            throw new IllegalArgumentException("Illegal invocation type " + invocationType);

        for (Object l : labels) { // implicit null-check
            verifyLabel(l, selectorType);
        }

        MethodHandle target = generateTypeSwitch(lookup, selectorType, labels.clone(), null);
        target = target.asType(invocationType);
        return new ConstantCallSite(target);
    }

    private static void verifyLabel(Object label, Class<?> selectorType) {
        if (label == null) {
            throw new IllegalArgumentException("null label found");
        }
        Class<?> labelClass = label.getClass();

        if (labelClass != Class.class &&
            labelClass != String.class &&
            labelClass != Integer.class &&
            labelClass != EnumDesc.class &&

            ((labelClass != Float.class &&
              labelClass != Long.class &&
              labelClass != Double.class &&
              labelClass != Boolean.class) ||
              ((selectorType.equals(boolean.class) || selectorType.equals(Boolean.class)) && labelClass != Boolean.class && labelClass != Class.class) ||
             !previewEnabled)) {
            throw new IllegalArgumentException("label with illegal type found: " + label.getClass());
        }
    }

    /**
     * Bootstrap method for linking an {@code invokedynamic} call site that
     * implements a {@code switch} on a target of an enum type.
     *
     * @param lookup Represents a lookup context with the accessibility
     *               privileges of the caller.
     * @param invocationName unused, {@code null} is permitted
     * @param invocationType The invocation type of the {@code CallSite} with two parameters,
     *                       an enum type, an {@code int}, and {@code int} as a return type.
     * @param labels case labels - {@code String} constants and {@code Class} instances,
     *               in any combination
     * @return a {@code CallSite} returning the first matching element
     * @throws NullPointerException     if any argument is {@code null}, unless noted otherwise
     * @throws IllegalArgumentException if any element in the labels array is null, or not a {@code String}
     *                                  or the enum's {@code Class}, or if the invocation type is illegal
     */
    public static CallSite enumSwitch(MethodHandles.Lookup lookup,
                                      String invocationName,
                                      MethodType invocationType,
                                      Object... labels) {
        if (invocationType.parameterCount() != 2
            || (!invocationType.returnType().equals(int.class))
            || invocationType.parameterType(0).isPrimitive()
            || !invocationType.parameterType(0).isEnum()
            || !invocationType.parameterType(1).equals(int.class))
            throw new IllegalArgumentException("Illegal invocation type " + invocationType);

        labels = labels.clone(); // implicit null check

        Class<?> enumClass = invocationType.parameterType(0);
        boolean constantsOnly = true;
        int len = labels.length;

        for (int i = 0; i < len; i++) {
            Object label = labels[i];
            if (label == null) {
                throw new IllegalArgumentException("null label found");
            }
            Class<?> labelClass = label.getClass();
            if (labelClass == Class.class) {
                if (label != enumClass) {
                    throw new IllegalArgumentException("the Class label: " + label +
                                                       ", expected the provided enum class: " + enumClass);
                }
                constantsOnly = false;
            } else if (labelClass == String.class) {
                // jdk26u: EnumDesc.of's DynamicConstantDesc checks the constant's name
                ConstantUtils.validateMemberName((String) label, true);
            } else {
                throw new IllegalArgumentException("label with illegal type found: " + labelClass +
                                                   ", expected label of type either String or Class");
            }
        }

        MethodHandle target;
        if (labels.length > 0 && constantsOnly) {
            // jdk26u's mappedEnumSwitch: null first, restart 0 by the constant's name, else the type switch
            MethodHandle general = generateTypeSwitch(lookup, enumClass, labels, enumClass);
            Object[] ls = labels;
            target = Invokers.handle(MT_TYPE_SWITCH, a -> {
                Object value = a[0];
                if (value == null) return -1;
                int restart = (Integer) a[1];
                if (restart != 0) return general.invokeWithArguments(value, restart);
                String name = ((Enum<?>) value).name();
                for (int i = 0; i < ls.length; i++) {
                    if (ls[i].equals(name)) return i;
                }
                return ls.length;
            });
        } else {
            target = generateTypeSwitch(lookup, enumClass, labels, enumClass);
        }
        target = target.asType(invocationType);

        return new ConstantCallSite(target);
    }

    /**
     * The type switch of labels as a handle (Object, int)int: generateTypeSwitchSkeleton's code, interpreted.
     * enumClass: a String label is an enum constant of it (enumSwitch's labels, jdk26u's EnumDescs), else null.
     * An EnumDesc label is resolved by lookup, once per call site (resolved: jdk26u's ResolvedEnumLabels' array).
     */
    private static MethodHandle generateTypeSwitch(MethodHandles.Lookup lookup, Class<?> selectorType, Object[] labels,
                                                   Class<?> enumClass) {
        Object[] resolved = new Object[labels.length];
        return Invokers.handle(MT_TYPE_SWITCH, a -> {
            Object sel = a[0];
            int restart = (Integer) a[1];
            Objects.checkIndex(restart, labels.length + 1);
            if (sel == null) return -1;
            for (int idx = restart; idx < labels.length; idx++) {
                if (labels[idx] instanceof EnumDesc<?> enumLabel
                        ? enumMatches(lookup, resolved, idx, enumLabel, sel)
                        : matches(selectorType, labels[idx], sel, enumClass)) return idx;
            }
            return labels.length;
        });
    }

    /** jdk26u's ResolvedEnumLabels.test: the label's constant, resolved once, the same object as the value. */
    private static boolean enumMatches(MethodHandles.Lookup lookup, Object[] resolved, int labelIndex,
                                       EnumDesc<?> label, Object value) {
        Object result = resolved[labelIndex];

        if (result == null) {
            try {
                if (!(value instanceof Enum<?> enumValue)) {
                    return false;
                }

                Class<?> clazz = label.constantType().resolveConstantDesc(lookup);

                if (enumValue.getDeclaringClass() != clazz) {
                    return false;
                }

                result = label.resolveConstantDesc(lookup);
            } catch (IllegalArgumentException | ReflectiveOperationException ex) {
                result = SENTINEL;
            }

            resolved[labelIndex] = result;
        }

        return result == value;
    }

    private static boolean matches(Class<?> selectorType, Object caseLabel, Object sel, Class<?> enumClass) {
        if (caseLabel instanceof Class<?> classLabel) {
            if (isNotValidPair(selectorType, caseLabel)) {
                return false;
            } else if (unconditionalExactnessCheck(selectorType, classLabel)) {
                return true;
            } else if (classLabel.isPrimitive()) {
                if (!selectorType.isPrimitive() && !Wrapper.isWrapperNumericOrBooleanType(selectorType)) {
                    return Wrapper.forBasicType(classLabel).wrapperType().isInstance(sel);
                } else if (!unconditionalExactnessCheck(Wrapper.asPrimitiveType(selectorType), classLabel)) {
                    Class<?> from = Wrapper.asPrimitiveType(selectorType);
                    Object n;
                    if (sel instanceof Number num) {
                        if (from == long.class) n = num.longValue();
                        else if (from == float.class) n = num.floatValue();
                        else if (from == double.class) n = num.doubleValue();
                        else n = num.intValue();
                    } else if (from == long.class || from == float.class || from == double.class) {
                        return false;
                    } else if (sel instanceof Character c) {
                        n = (int) c.charValue();
                    } else {
                        return false;
                    }
                    return exact(from, classLabel, n);
                }
                return true;
            } else {
                return classLabel.isInstance(sel);
            }
        } else if (caseLabel instanceof String stringLabel) {
            if (enumClass != null) {
                // ResolvedEnumLabels: the constant of the label's enum class named so, the same object
                return sel instanceof Enum<?> e && e.getDeclaringClass() == enumClass && e.name().equals(stringLabel);
            }
            return stringLabel.equals(sel);
        } else if (caseLabel instanceof Integer integerLabel) {
            int v;
            if (sel instanceof Number num) v = num.intValue();
            else if (sel instanceof Character c) v = c.charValue();
            else return false;
            return v == integerLabel;
        } else if (caseLabel instanceof Long || caseLabel instanceof Float
                   || caseLabel instanceof Double || caseLabel instanceof Boolean) {
            return caseLabel.equals(sel);
        } else {
            throw new InternalError("Unsupported label type: " + caseLabel.getClass());
        }
    }

    /** ExactConversionsSupport's test of the pair (from, to) (jdk26u's TypePairs: byte, short and char as int). */
    private static boolean exact(Class<?> from, Class<?> to, Object n) {
        if (from == byte.class || from == short.class || from == char.class) {
            from = int.class;
        }
        if (from == int.class) {
            int i = (Integer) n;
            if (to == byte.class) return ExactConversionsSupport.isIntToByteExact(i);
            if (to == short.class) return ExactConversionsSupport.isIntToShortExact(i);
            if (to == char.class) return ExactConversionsSupport.isIntToCharExact(i);
            if (to == float.class) return ExactConversionsSupport.isIntToFloatExact(i);
        } else if (from == long.class) {
            long l = (Long) n;
            if (to == byte.class) return ExactConversionsSupport.isLongToByteExact(l);
            if (to == short.class) return ExactConversionsSupport.isLongToShortExact(l);
            if (to == char.class) return ExactConversionsSupport.isLongToCharExact(l);
            if (to == int.class) return ExactConversionsSupport.isLongToIntExact(l);
            if (to == float.class) return ExactConversionsSupport.isLongToFloatExact(l);
            if (to == double.class) return ExactConversionsSupport.isLongToDoubleExact(l);
        } else if (from == float.class) {
            float f = (Float) n;
            if (to == byte.class) return ExactConversionsSupport.isFloatToByteExact(f);
            if (to == short.class) return ExactConversionsSupport.isFloatToShortExact(f);
            if (to == char.class) return ExactConversionsSupport.isFloatToCharExact(f);
            if (to == int.class) return ExactConversionsSupport.isFloatToIntExact(f);
            if (to == long.class) return ExactConversionsSupport.isFloatToLongExact(f);
        } else if (from == double.class) {
            double d = (Double) n;
            if (to == byte.class) return ExactConversionsSupport.isDoubleToByteExact(d);
            if (to == short.class) return ExactConversionsSupport.isDoubleToShortExact(d);
            if (to == char.class) return ExactConversionsSupport.isDoubleToCharExact(d);
            if (to == int.class) return ExactConversionsSupport.isDoubleToIntExact(d);
            if (to == long.class) return ExactConversionsSupport.isDoubleToLongExact(d);
            if (to == float.class) return ExactConversionsSupport.isDoubleToFloatExact(d);
        }
        throw new InternalError("no exactness test from " + from + " to " + to);
    }

    private static boolean isNotValidPair(Class<?> selectorType, Object caseLabel) {
        return (selectorType == boolean.class && caseLabel != boolean.class && caseLabel != Boolean.class) ||
               (selectorType != boolean.class && selectorType.isPrimitive() && (caseLabel == boolean.class || caseLabel == Boolean.class));
    }

    // this method should be in sync with com.sun.tools.javac.code.Types.isUnconditionallyExactTypeBased
    private static boolean unconditionalExactnessCheck(Class<?> selectorType, Class<?> targetType) {
        Wrapper selectorWrapper = Wrapper.forBasicType(selectorType);
        Wrapper targetWrapper   = Wrapper.forBasicType(targetType);
        if (selectorType.isPrimitive() && targetType.equals(selectorWrapper.wrapperType())) {
            return true;
        }
        else if (selectorType.equals(targetType) ||
                (targetType.isPrimitive() && selectorType.isPrimitive() &&
                    (selectorWrapper.isStrictSubRangeOf(targetWrapper) &&
                            !((selectorType.equals(byte.class) && targetType.equals(char.class)) ||
                              (selectorType.equals(int.class)  && targetType.equals(float.class)) ||
                              (selectorType.equals(long.class) && (targetType.equals(double.class) || targetType.equals(float.class))))))) return true;
        return false;
    }
}
