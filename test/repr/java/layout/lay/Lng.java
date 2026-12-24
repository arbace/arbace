package lay;
// Long literals in a ?: and in a box: bare, each is an int to Java, another overload, another box, another arithmetic.
class Lng {
  static String s(int a) { return "i"; } static String s(float a) { return "f"; } static String s(long... a) { return "v"; } static String s(Object a) { return "o" + a.getClass(); }
  static String t(int a) { return "i"; } static String t(long a) { return "l"; }
  static String u(Integer a) { return "I"; } static String u(Long a) { return "L"; } static String u(Object a) { return "O"; }
  static <T> T id(T x) { return x; }
  static Object o(boolean b) { return b ? null : 2L; }
  static Object o2(boolean b) { return b ? 2L : "x"; }
  static Object o3(boolean b) { return b ? 2 : "x"; }
  static Object o4(boolean b, int k) { return b ? null : k > 1 ? 3L : null; }
  static Long o5(boolean b, int k) { return switch (k) { case 1 -> b ? null : 2L; case 2 -> 5L; case 3 -> b ? 3L : null; default -> null; }; }
  static Object o6(int k) { return switch (k) { case 1 -> "a"; case 2 -> 5L; case 3 -> 5; default -> null; }; }
  static Object o7(boolean b) { return b ? (short) 2 : "x"; }
  static Object o8(boolean b) { return b ? 'c' : "x"; }
  static Number o9(boolean b) { return b ? null : 7L; }
  static String all(boolean b, boolean c, int i, long l) {
    String r = s(b ? 1 : 2L) + s(b ? 1 : 2) + s(b ? 1L : 2L) + t(b ? 1 : 2L) + t(b ? 1 : 2) + t(b ? (c ? 1 : 2L) : 3) + t(b ? (c ? 1 : 2) : 3) + s(1L) + s(1) + t(1L) + t(1);
    r += s(b ? null : 2L) + u(b ? null : 2L) + u(b ? null : 2) + u(1L) + u(1) + s(b ? 1L : "a") + s((Object) 1L) + s((Object) 1);
    r += -(b ? -2147483648 : 1L) + " " + ((b ? 1 : 2L) << 40) + (~(b ? 1 : 2L)) + (~(b ? 1 : 2)) + " " + ((b ? 1 : 2) << 40) + " " + (b ? 2147483647 : 2L) * 2 + " " + ((b ? 2147483647 : 2L) + 1) + " " + ~(b ? 1 : 2L) + " " + (1L << 40) + " " + (1L << i) + " " + (1 << i) + " " + (5L >>> 1) + " " + -(-2147483648L) + " " + (i + 2147483647L) + " " + (b ? 1 : 2L) / 2 * i;
    var v = b ? 1 : 2L; var w = b ? 2147483647 : 1L; var x = 2147483647L; var y = b ? null : 2L; Object z = b ? 1 : 2L; Object q = o(b);
    r += "" + v + (w + 1) + (x + 1) + y + z.getClass() + (q == null ? "" : q.getClass()) + id(5L).getClass() + id(5).getClass() + id(b ? null : 5L) + id(b ? 1 : 5L).getClass();
    long[] a = {1, 2L}; Object[] h = {1, 2L, b ? 1 : 2L, b ? null : 3L, b ? null : 3}; java.util.List<Object> n = java.util.Arrays.asList(1, 2L, b ? null : 3L);
    r += a[0] + h[1].getClass().getName() + h[2].getClass() + h[3] + n + String.format("%s %s", 1L, b ? null : 4L) + java.util.Objects.equals(3L, b ? null : 3L) + java.util.Objects.equals(3, b ? null : 3L);
    java.util.function.Supplier<Object> f = () -> 1L, g = () -> b ? null : 1L; java.util.function.LongSupplier k = () -> b ? 1 : 2; java.util.function.Function<Integer, Object> m = e -> e > 1 ? 2L : e;
    synchronized (r) { r += f.get().getClass() + "" + g.get() + k.getAsLong() + m.apply(3).getClass() + (i > 3 ? 1L : 'c') + (l == 3 ? 1 : l) + (b ? 1 : l) + (b ? i : 7L) + s(b ? 1 : l) + s(b ? i : 7L); }
    l += b ? 1 : 2; l = c ? 5 : 6L; i += b ? 1 : 2L; i <<= 3L; i >>= 2; l *= 1000000 * 1000000; l -= 1000000 * 1000000L; Long j = 5L; j += 1; j = b ? null : 5L;
    return r + l + i + j + Long.valueOf(5).equals(b ? 5 : 5L) + ((Object) 5L).equals(5) + Long.valueOf(5L).hashCode() + Long.toString(5) + Math.max(5, 6L) + Math.max(b ? 1 : 2, 3) + Math.floorMod(i, b ? 3 : 4L);
  }
}
