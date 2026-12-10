package repro;

// the control of AppendCharSequence: operands of type String, Object and primitives, and hand-written appends whose
// overload is the most specific one (append(CharSequence), append(char[])): no cast is needed and none is to be printed
public class AppendCharSequenceControl {
    String strings(String a, Object o, int i, char c) {
        return a + o + i + c;
    }

    String written(CharSequence cs, char[] chars) {
        StringBuilder sb = new StringBuilder();
        sb.append(cs).append(chars);
        return sb.toString();
    }
}
