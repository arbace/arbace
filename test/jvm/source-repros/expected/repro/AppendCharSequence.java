package repro;

public class AppendCharSequence {
    private final StringBuilder excess = new StringBuilder();

    String builder(String tail) {
        return new StringBuilder().append((Object)this.excess).append(tail).toString();
    }

    String charSequence(CharSequence cs, int n) {
        return new StringBuilder().append("<").append((Object)cs).append(":").append(n).append(">").toString();
    }

    String buffer(StringBuffer sb) {
        return new StringBuilder().append("[").append((Object)sb).append("]").toString();
    }
}
