// A statement before a static call is not the call's qualifier: b = c; yield f(k); is not yield (b = c).f(k);, B's f.
package lay;
class Qual {
  static class B { static long f(int k) { return 1; } static int s = 3; } static class C extends B { }
  static B b; static C c; static int n;
  static long f(int k) { return 2; }
  static C mk() { n++; return c; }
  static long a(int k) { return switch (k) { case 1 -> { b = c; yield f(k); } case 2 -> (b = c).f(k); case 3 -> (c = mk()).f(k); case 4 -> mk().f(k); case 5 -> { mk(); yield f(k); } case 6 -> { mk(); yield n; } case 7 -> mk().s; case 8 -> { n = 4; yield f(k); } case 9 -> { mk(); yield B.s; } default -> { new C(); yield B.f(k); } }; }
  static long h(int k) { return 1 + switch (k) { case 1 -> { b = c; yield f(k); } case 2 -> (b = c).f(k); case 3 -> mk().s; default -> { mk(); yield s(k); } }; }
  static long s(int k) { return k; }
  static long d(int k) { if (k > 1) { b = c; return f(k); } mk(); return f(k); }
  static long e(int k) { return k > 1 ? (b = c).f(k) : mk().f(1); }
  static java.util.function.IntToLongFunction g() { return k -> { b = c; return f(k); }; }
}
