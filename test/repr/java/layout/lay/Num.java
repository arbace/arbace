// float and double constants where Java would not convert a bare integer: printed anew they keep their casts.
package lay;

class Num {
  static String s(float f) { return "f" + f; }
  static String s(int f) { return "i" + f; }
  static String s(long f) { return "l" + f; }
  static String s(double f) { return "d" + f; }
  static String s(Object f) { return "o" + f; }
  static final float NF = -1f; static float g = -1, h = 16777217, k = 9007199791611905L;
  static final double ND = -2.0;
  static float r() { return -1; }
  static float r2(boolean b, float x) { return b ? -1 : x; }
  static String all(int i, long l, boolean b) {
    String t = "";
    t += -1f + " " + (-1f) + " " + (float) 16777217 + " " + (double) 9007199254740993L + " " + -2.0;
    t += " " + s(-1f) + s(-2.0) + s((float) 16777217) + s((double) 9007199254740993L) + s((Object) (-1f)) + s((double) 5) + s((float) 5) + s(5f);
    t += " " + (i / -2f) + " " + (-2f * i) + " " + (i / -2.0) + " " + (l + (float) 16777217) + " " + (l / (double) 9007199254740993L) + " " + (i + -2f);
    t += " " + (int) (float) 16777217 + " " + (long) (float) 9007199791611905L + " " + (long) (double) 9007199254740993L + " " + (int) -2.5f;
    t += " " + (b ? -1f : i) + " " + (b ? -1.0 : i) + " " + (b ? (float) 16777217 : l) + " " + (b ? -1f : -2f);
    var v = -1f; var w = (float) 16777217; var x = (double) 9007199254740993L; var y = -2.0;
    t += " " + v + w + x + y + r() + r2(b, i);
    Object o = -1f; Object p = (float) 16777217; Object q = -2.0; Float bf = -1f; Double bd = -2.0; Number z = (double) 9007199254740993L;
    t += " " + o + p + q + bf + bd + z;
    float[] a = {-1, -1f, 16777217, (float) 16777217}; double[] d = {-1, -1.0, 9007199254740993L};
    t += " " + a[0] + a[1] + a[2] + a[3] + d[0] + d[1] + d[2];
    float e = i; e += -1; e *= -1f; e -= 16777217; double m = l; m /= -3; m /= -3.0; i *= -1.5f; i += -1f; l += -2.0; i /= -2f; l -= (float) 16777217;
    t += " " + e + m + i + l + (e == -1) + (e == -1f) + (i == -1f) + (l < (float) 16777217) + (l == (float) 9007199791611905L);
    boolean c = i == (float) 16777217, c2 = 16777217 == (float) 16777217 && i < 3;
    java.util.function.Supplier<Object> f = () -> -1f, f2 = () -> -2.0, f3 = () -> (float) 16777217;
    t += " " + c + c2 + f.get() + f2.get() + f3.get() + Float.valueOf(-1f) + Float.valueOf(-1) + Math.max(i, -1f) + Math.abs(-2.0) + Math.round(-2f) + Math.round(-2.0);
    Object sw = switch (i) { case 1 -> -1f; default -> 2; };
    return t + " " + sw + (char) 65f + (byte) -1f + (short) -2.0 + -(-1f) + -(-2.0) + (-1f % 2) + Float.compare(-1f, -1);
  }
  public static void main(String[] a) { System.out.println(all(1, 16777217L, true)); System.out.println(all(7, -3L, false)); }
}
