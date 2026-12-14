package repro;

// :append-charsequence (test/jvm/divergences-source.edn): under -XDstringConcat=inline javac appends an operand whose static
// type is a reference other than String with StringBuilder.append(Object); a CharSequence operand printed in a chain of
// appends without a cast makes javac choose append(CharSequence)
public class AppendCharSequence {
    private final StringBuilder excess = new StringBuilder();

    String builder(String tail) {
        return excess + tail;
    }

    String charSequence(CharSequence cs, int n) {
        return "<" + cs + ":" + n + ">";
    }

    String buffer(StringBuffer sb) {
        return "[" + sb + "]";
    }
}
