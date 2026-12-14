/*
 * Arbace (overlay/jdk, doc/go/JAVA-BASE-SURVEY.md "As built: JB5", JBS51 (a)): the value of
 * String.UNICODE_CASEFOLD_ORDER (JDK 26) in jrt, whose String is hand-written Go. jdk26u's
 * String.FoldCaseComparator compares the two strings' code units as their Unicode case folds
 * (CaseFolding.txt's 1:1 and 1:M mappings), as String.compareToFoldCase does, which j2g's support
 * function implements over jrt's FoldCaseCompare and the translated jdk.internal.lang.CaseFolding;
 * this class is that comparator, as CaseInsensitiveComparator is CASE_INSENSITIVE_ORDER's (the
 * class named java.lang.String$FoldCaseComparator, j2g's java-names; not serializable, as
 * jdk26u's). Copyright (c) the Arbace authors; Eclipse Public License 1.0.
 */
package jdk.internal.jrt;

import java.util.Comparator;

/** String.UNICODE_CASEFOLD_ORDER. */
public final class FoldCaseComparator implements Comparator<String> {

    /** The one instance, String.UNICODE_CASEFOLD_ORDER. */
    public static final Comparator<String> INSTANCE = new FoldCaseComparator();

    private FoldCaseComparator() {
    }

    @Override
    public int compare(String s1, String s2) {
        return s1.compareToFoldCase(s2);
    }
}
