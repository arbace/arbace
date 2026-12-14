package repro;

public class AppendCharSequenceControl {
    String strings(String a, Object o, int i, char c) {
        return new StringBuilder().append(a).append(o).append(i).append(c).toString();
    }

    String written(CharSequence cs, char[] chars) {
        StringBuilder sb = new StringBuilder();
        sb.append(cs).append(chars);
        return sb.toString();
    }
}
