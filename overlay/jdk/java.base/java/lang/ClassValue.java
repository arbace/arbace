/*
 * Arbace (overlay/jdk, doc/go/JAVA-BASE.md, "As built: JB1"): jrt's own java.lang.ClassValue for the Go build.
 * jdk26u's (https://github.com/openjdk/jdk26u at baf63fb, src/java.base/share/classes/java/lang/ClassValue.java)
 * keeps its values in a ClassValueMap held by the field Class.classValueMap, which the VM gives every class, with a
 * versioned cache array in front of it; jrt's Class is hand-written Go and has no such field. Here each ClassValue
 * holds its own map from Class to state, under one lock per ClassValue, with a lock-free read of a computed value
 * first. Classes are never unloaded in the Go build, so a value held strongly by its ClassValue lives as long as the
 * JDK's would (the JDK's holds the class weakly only so that the class can be unloaded).
 *
 * The protocol is jdk26u's, as its specification states it (computeValue's and remove's documentation): the state of
 * a (ClassValue, Class) coordinate is a value (an Entry) or a removal token, null at first. get returns an associated
 * value; otherwise it notes the token, calls computeValue outside the lock, and associates the result only when no
 * remove happened in between (the token unchanged), or when the remove that happened was the computing thread's own
 * (a recursive remove from computeValue: a no-op, jdk26u's RemovalToken.thread); a value associated meanwhile by a
 * competing thread wins and is returned; else the computation is retried. An exception from computeValue associates
 * nothing and propagates. remove replaces the state by a new token of the current thread.
 * The specification's text and the protocol: Copyright (c) 2010, 2025, Oracle and/or its affiliates, GPL 2 with the
 * Classpath Exception (LICENSE.md); this implementation Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package java.lang;

import java.util.Objects;
import java.util.concurrent.ConcurrentHashMap;

/**
 * Lazily associate a computed value with (potentially) every type.
 * For example, if a dynamic language needs to construct a message dispatch
 * table for each class encountered at a message send call site,
 * it can use a {@code ClassValue} to cache information needed to
 * perform the message send quickly, for each class encountered.
 *
 * @param <T> the type of the associated value
 * @since 1.7
 */
public abstract class ClassValue<T> {
    /** The states of this ClassValue's coordinates: an Entry or a RemovalToken (no key: the initial null). */
    private final ConcurrentHashMap<Class<?>, Object> states = new ConcurrentHashMap<>();

    /** The lock of every change of states and of every decision on them. */
    private final Object lock = new Object();

    /**
     * Sole constructor.  (For invocation by subclass constructors, typically
     * implicit.)
     */
    protected ClassValue() {
    }

    /**
     * Computes the value to associate to the given {@code Class}.
     *
     * @param type the {@code Class} to associate a value to
     * @return the newly computed value to associate
     * @see #get
     * @see #remove
     */
    protected abstract T computeValue(Class<?> type);

    /**
     * {@return the value associated to the given {@code Class}}
     *
     * @param type the {@code Class} to retrieve the associated value for
     * @throws NullPointerException if the argument is {@code null}
     * @see #remove
     * @see #computeValue
     */
    @SuppressWarnings("unchecked")
    public T get(Class<?> type) {
        Objects.requireNonNull(type);
        Object s = states.get(type);
        if (s instanceof Entry e)
            return (T) e.value;
        for (;;) {
            Object token;
            synchronized (lock) {
                s = states.get(type);
                if (s instanceof Entry e)
                    return (T) e.value;
                token = s;
            }
            T v = computeValue(type);
            synchronized (lock) {
                s = states.get(type);
                if (s instanceof Entry e)
                    return (T) e.value;
                if (s == token || (s instanceof RemovalToken r && r.thread == Thread.currentThread())) {
                    states.put(type, new Entry(v));
                    return v;
                }
            }
            // a remove by another thread happened during the computation: compute again
        }
    }

    /**
     * Removes the associated value for the given {@code Class} and invalidates
     * all out-of-date computations.
     *
     * @param type the type whose class value must be removed
     * @throws NullPointerException if the argument is {@code null}
     */
    public void remove(Class<?> type) {
        Objects.requireNonNull(type);
        synchronized (lock) {
            states.put(type, new RemovalToken(Thread.currentThread()));
        }
    }

    /** An associated value (null among them). */
    private static final class Entry {
        final Object value;
        Entry(Object value) {
            this.value = value;
        }
    }

    /** A removal: computations that started before it are out of date, but those of its own thread. */
    private static final class RemovalToken {
        final Thread thread;
        RemovalToken(Thread thread) {
            this.thread = thread;
        }
    }
}
