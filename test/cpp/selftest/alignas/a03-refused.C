// cpp-alignas-1224: the same operands giving no alignment; g++ 15.2 and clang++ 23.1.5 refuse each line that says so.
// std: gnu++23
int x; const int k = 8; constexpr int j = 4; extern const int u; int f(); constexpr int g(int i) { return i * 2; }
struct A { alignas(sizeof 0 - 1) int b; }; // { dg-error "" }
struct B { alignas(sizeof x * -2) int b; }; // { dg-error "" }
struct C { alignas(0x18) int b; }; // { dg-error "" }
struct D { alignas(x) int b; }; // { dg-error "" }
struct F { alignas(sizeof 0 * 2) int b; };
struct G { alignas(u) int b; }; // { dg-error "" }
struct H { alignas(f()) int b; }; // { dg-error "" }
struct I { alignas(sizeof x + x) int b; }; // { dg-error "" }
struct J { alignas(8.0) int b; }; // { dg-error "" }
alignas(x) int v; // { dg-error "" }
struct K { int b __attribute__((aligned(x))); }; // { dg-error "" }
struct alignas(x) L { int b; }; // { dg-error "" }
void h(int q) { alignas(q) int l; } // { dg-error "" }
void i(int q) { alignas(sizeof q) int m; }
struct M { alignas(k) int b; }; struct N { alignas(j) int b; }; struct O { alignas(g(8)) int b; };
