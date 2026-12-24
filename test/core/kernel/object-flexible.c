/* A struct with a flexible array member by value (cpp-abi-flex-1224): gcc's C has it in registers, as rustc has [T; 0]; g++ and clang
   have it in memory. One with an array of size 0 is in registers for each. Arbace's own, EPL-1.0. */
struct T { int n; int d[]; };
struct S { double n; double d[]; };
struct N { struct T t; };
struct Z { int n; int d[0]; };
struct T flex_t(int i) { struct T t = { i }; return t; }
struct S flex_s(int i) { struct S s = { i + 0.5 }; return s; }
struct Z flex_z(int i) { struct Z z = { i }; return z; }
int flex_f(int a, struct T t, double x, struct S s, int b, struct N n, struct Z z, long c) {
  return a + 2 * t.n + 3 * (int)x + 5 * (int)s.n + 7 * b + 11 * n.t.n + 13 * z.n + 17 * (int)c;
}
