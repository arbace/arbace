package j2g.fixtures;

/** Operands that are boxes (JLS 5.6): unboxed, then promoted, before the operator: a Long beside a float is compared as a float
 (java-layout-2-1224). A box that is null throws, wherever Java unboxes it. */
@SuppressWarnings("all")
public class FxBoxedOperands {
  static final Integer I = 16777217; static final Long L = 16777217L, LL = 9007199254740993L; static final Short S = 97; static final Byte B = 97;
  static final Character C = 'a'; static final Float F = 16777216f; static final Double D = 9007199254740992.0; static final Boolean Z = true;
  static final Integer NI = null; static final Long NL = null; static final Float NF = null; static final Byte NB = null; static final Boolean NZ = null;
  static final float f = 16777216f, nan = Float.NaN; static final double d = 9007199254740992.0; static final long l = 16777217L; static final int i = 16777217;
  static String k(Object o) { return o == null ? "null " : o.getClass().getSimpleName().substring(0, 2) + o + " "; }
  static String k(int o) { return "int" + o + " "; }
  static String k(long o) { return "long" + o + " "; }
  static String b(boolean... x) { StringBuilder r = new StringBuilder(); for (boolean y : x) r.append(y ? 1 : 0); return r.toString(); }
  interface V { Object get(); }
  static String npe(V... x) { StringBuilder r = new StringBuilder(); for (V y : x) try { r.append(k(y.get())); } catch (NullPointerException e) { r.append("NPE "); } return r.toString(); }

  public static String tCompareLongFloat() { return b(L == f, L != f, L < f, L <= f, L > f, L >= f, f == L, f != L, f < L, f <= L, f > L, f >= L, L == nan, L != nan); }
  public static String tCompareIntegerFloat() { return b(I == f, I != f, I < f, I <= f, I > f, I >= f, f == I, f != I, f < I, f <= I, f > I, f >= I, I == nan, I != nan); }
  public static String tCompareWithFloatBox() { return b(l == F, i == F, F == l, F == i, l > F, i > F, F < l, F < i, L > F, I > F, F >= L, F >= I, F <= L); }
  public static String tCompareDouble() { return b(LL == d, LL > d, d == LL, d < LL, LL <= D, D >= LL, L == d, I < d, F == 16777216.0, F < D, D > F); }
  public static String tCompareSmall() { return b(C == 97, C == 97L, C == 97f, 97.0 == C, B == 'a', S == 97f, S < C, B <= S, C >= B, B == 97L, C != 97f, S == 97.5f); }
  public static String tCompareBoxes() { Integer a = new Integer(1000), c = new Integer(1000); return b(a == c, a <= c, a >= c, a != c, a == 1000, a + 0 == c); }
  public static String tArithmetic() { return k(L + 1f) + k(I + f) + k(C + 1) + k(B + S) + k(L * I) + k(I / F) + k(LL - d) + k(C + 1L) + k(-L) + k(~I) + k(-C) + k(L % I) + k(B & C) + k(Z ^ false) + k(Z & Z); }
  public static String tUnaryPlus() { return k(+B) + k(+C) + k(+S) + k(+I) + k(+L) + k(+F) + k((Object) (+B)) + k((Object) (+C)); }
  public static String tShift() { Long w = 33L; Byte x = 3; return k(1 << w) + k(-8 >> w) + k(-8 >>> w) + k(I << x) + k(L << w) + k(x << x) + k(C >> 1L) + k(1L << I); }
  public static String tCompound() {
    Integer a = 7; Long c = 7L; Float e = 1.5f; Double g = 0.5; Character h = 'a'; Byte m = 1; Short n = 2; int p = 5; long q = 5; short s = 5; char u = 'b'; float v = 16777216f;
    a += 3; c += a; e += a; g += c; h++; m++; --n; p += c; q *= a; s += c; u += a; v += I; p <<= c; a <<= 2L; p -= e; c >>= a; a ^= 3;
    return k(a) + k(c) + k(e) + k(g) + k(h) + k(m) + k(n) + k(p) + k(q) + k(s) + k((Object) u) + k(v);
  }
  public static String tCompoundElements() {
    Integer[] a = {1, 2}; Long[] c = {3L}; int x = 0; Object r = a[x++] += 5; a[x] <<= 3L; c[0] += a[0]; c[0]--; Integer o = a[1]++;
    return k(a[0]) + k(a[1]) + k(c[0]) + k(r) + k(o) + x;
  }
  public static String tConditional() {
    boolean y = Z; Integer j = 1; Long w = 2L; Character h = 'c'; Byte m = 3; Object o = y ? j : w, p = y ? j : null, q = y ? (Object) j : w, s = y ? h : 1, t = y ? m : h, u = y ? m : 7, v = y ? j : 1.5f, x = y ? null : 0;
    return k(o) + k(p) + k(q) + k(s) + k(t) + k(u) + k(v) + k(x) + k(y ? j : w) + k(y ? j : 2) + k(y ? j : null) + k((y ? I : 0L) == f ? "eq" : "ne") + k((y ? L : I) + 0f);
  }
  public static String tNull() {
    return npe(() -> NL == f, () -> f < NL, () -> NI == i, () -> NI == null, () -> NI + 1, () -> +NB, () -> +NI, () -> -NF, () -> 1 << NL, () -> Z ? NI : 0, () -> Z ? NI : null, () -> Z ? NI : L, () -> NZ ? 1 : 2, () -> !NZ, () -> "" + NI, () -> (long) NI, () -> NI == L.longValue(), () -> (Object) NI);
  }
  public static String tNullOrder() {
    StringBuilder r = new StringBuilder(); Long w = null;
    try { boolean q = w == r.append("right ").length(); } catch (NullPointerException e) { r.append("NPE "); }
    try { boolean q = r.append("left ").length() + 0f == w; } catch (NullPointerException e) { r.append("NPE "); }
    return r.toString();
  }
  public static String tSwitch() {
    StringBuilder r = new StringBuilder(); Integer a = 2; Character h = 'x'; Byte m = 3;
    switch (a) { case 2: r.append("two "); } switch (h) { case 'x': r.append("x "); break; default: r.append("? "); }
    long w = switch (m) { case 3 -> a; default -> 1L; }; Object o = switch (a) { case 2 -> h; default -> 1; }; return r + k(w) + k(o);
  }
}
