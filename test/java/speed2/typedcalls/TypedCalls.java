/*
 * java-speed2-1129's unit test of the interpreter's typed world calls (doc/classes/JAVA-CONFORMANCE-SURVEY.md,
 * "As built: java-speed2-1129"): calls of methods of the world (jrt's hand-written classes and the JDK classes
 * j2g translates) whose arguments and results are of every primitive type, void and references, with zero to
 * three arguments and more, through a final class, an interface and a static method, their results read as a
 * long slot's, a double slot's and an object (boxed), and the exceptions they throw. Its output is the JDK's
 * (TypedCalls.expected: java typedcalls/TypedCalls.java on jdk26u, from test/java/speed2).
 */
package typedcalls;

import java.util.ArrayList;
import java.util.List;

public class TypedCalls {
    static int n;

    static void p(String what, Object v) {
        n++;
        System.out.println(what + " = " + v);
    }

    static void ex(String what, Runnable r) {
        n++;
        try {
            r.run();
            System.out.println(what + ": no exception");
        } catch (RuntimeException e) {
            // a NullPointerException's message is the JDK's helpful one, which Arbace does not make
            System.out.println(what + ": " + e.getClass().getName()
                               + (e instanceof NullPointerException ? "" : ": " + e.getMessage()));
        }
    }

    public static void main(String[] args) {
        String s = "héllo, wörld 😀!";
        StringBuffer sb = new StringBuffer("abc");
        CharSequence cs = s;
        List<Integer> list = new ArrayList<>();

        // boolean: arguments and results
        boolean z1 = s.isEmpty();
        p("isEmpty", z1);
        boolean z2 = Character.isDigit('7');
        p("isDigit(char)", z2);
        p("String.valueOf(boolean)", String.valueOf(true));
        p("Boolean.compare(ZZ)", Boolean.compare(true, false));
        p("startsWith(String,int)", s.startsWith("llo", 2));
        Object zo = Character.isLetter('x');
        p("isLetter boxed", zo);

        // byte
        byte b = (byte) -3;
        int bi = Byte.toUnsignedInt(b);
        p("Byte.toUnsignedInt(B)", bi);
        byte b2 = Byte.parseByte("-100");
        p("Byte.parseByte", b2);
        p("Byte.compare(BB)", Byte.compare(b, b2));

        // char
        char c = s.charAt(1);
        p("charAt", (int) c);
        char cu = Character.toUpperCase(c);
        p("toUpperCase(C)C", cu);
        p("getNumericValue(C)", Character.getNumericValue('9'));
        p("String.valueOf(char)", String.valueOf('中'));
        p("indexOf(int,int)", s.indexOf('l', 3));
        Object co = s.charAt(0);
        p("charAt boxed", co);

        // short
        short sh = (short) 0x1234;
        short sr = Short.reverseBytes(sh);
        p("Short.reverseBytes(S)S", sr);
        p("Short.toUnsignedInt(S)", Short.toUnsignedInt((short) -2));

        // int
        int len = s.length();
        p("length", len);
        int cp = s.codePointAt(13);
        p("codePointAt", cp);
        p("charCount", Character.charCount(cp));
        p("Integer.bitCount", Integer.bitCount(0xF0F0));
        p("Math.max(II)", Math.max(-7, 1000000));
        p("Integer.rotateLeft(II)", Integer.rotateLeft(0x80000001, 3));
        long lw = s.length();
        p("length widened to long", lw);
        double dw = s.codePointAt(13);
        p("codePointAt widened to double", dw);
        Object io = s.codePointAt(13);
        p("codePointAt boxed", io);
        p("cs.charAt (interface)", (int) cs.charAt(2));
        p("cs.length (interface)", cs.length());

        // long
        long lv = 0x123456789ABCDEF0L;
        p("Long.numberOfTrailingZeros(J)", Long.numberOfTrailingZeros(lv));
        long lm = Math.max(lv, -1L);
        p("Math.max(JJ)", lm);
        p("Long.reverse(J)J", Long.reverse(lv));
        p("Long.compare(JJ)", Long.compare(1L, 2L));

        // float
        float f = 1.5f;
        p("Float.floatToIntBits(F)", Float.floatToIntBits(f));
        float fa = Math.abs(-f);
        p("Math.abs(F)F", fa);
        p("Float.intBitsToFloat(I)F", Float.intBitsToFloat(0x40490fdb));
        p("Math.fma(FFF)", Math.fma(1.5f, 2.0f, 0.25f));
        Object fo = Math.abs(-2.5f);
        p("Math.abs(F) boxed", fo);

        // double
        double d = Math.sqrt(2.0);
        p("Math.sqrt(D)D", d);
        p("Math.pow(DD)", Math.pow(2.0, 0.5));
        p("Math.fma(DDD)", Math.fma(0.1, 3.0, 0.7));
        p("Double.doubleToLongBits(D)J", Double.doubleToLongBits(d));
        long rl = Math.round(2.5);
        p("Math.round(D)J", rl);
        int ri = Math.round(2.5f);
        p("Math.round(F)I", ri);
        Object dob = Math.sqrt(9.0);
        p("Math.sqrt boxed", dob);

        // a reference argument where the result is a long or double slot's (a planned call checks it)
        int ix = s.indexOf("llo", 1);
        p("indexOf(String,int) to int", ix);
        boolean sw = s.startsWith("h\u00e9");
        p("startsWith(String) to boolean", sw);
        double pd = Double.parseDouble("2.5e3");
        p("Double.parseDouble(String) to double", pd);
        long pl = Long.parseLong("-9000000000", 10);
        p("Long.parseLong(String,int) to long", pl);
        int cmp = s.compareTo(null == cs ? "" : "h");
        p("compareTo(String) to int", cmp);

        // void, references, more than three arguments
        sb.setLength(2);
        p("setLength(I)V", sb);
        sb.append('x').append(42).append(1.25).append(true).append(7L).append(2.5f);
        p("append chain", sb);
        sb.insert(1, 'Q');
        p("insert(IC)", sb);
        p("substring(II)", s.substring(1, 5));
        p("regionMatches(ZILString;II) (5 args)", s.regionMatches(true, 0, "HÉLLO", 0, 5));
        char[] dst = new char[4];
        s.getChars(1, 5, dst, 0);
        p("getChars(IIC[I)V (4 args)", new String(dst));
        list.add(5);
        list.add(-6);
        p("list.size (interface)", list.size());
        p("list.get(I) (interface)", list.get(1));

        // exceptions
        ex("charAt out of bounds", () -> s.charAt(100));
        ex("Integer.parseInt", () -> Integer.parseInt("x1"));
        ex("Math.toIntExact", () -> Math.toIntExact(1L << 40));
        ex("Math.floorDiv by zero", () -> Math.floorDiv(1, 0));
        ex("null receiver", () -> { String t = null; t.length(); });
        ex("StringBuffer.charAt", () -> sb.charAt(-1));
        ex("Character.toChars", () -> Character.toChars(-5));

        // a loop of calls (the row's shape: codePointAt, charCount, length)
        int k = 0, sum = 0;
        while (k < s.length()) {
            int x = s.codePointAt(k);
            sum += x;
            k += Character.charCount(x);
        }
        p("loop sum", sum);
        System.out.println("TypedCalls: " + n + " checks");
    }
}
