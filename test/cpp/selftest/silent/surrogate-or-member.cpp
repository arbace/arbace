// cpp-dep-bases-1225: an operator() beside a surrogate call function: g++ 15.2's output. Where an argument converts better to the surrogate's
// parameter and every conversion of the member's is a standard one (A, B, F, G) the call is ambiguous by the standard and to clang++; g++ takes the member
extern "C" int printf(const char *, ...);
typedef int (*FL)(long); typedef int (*FI)(int); typedef int (*FE)(...); typedef int (*FII)(int, int); int fl(long) { return 2; } int fi(int) { return 3; } int fe(...) { return 4; } int fii(int, int) { return 5; }
struct Y { Y(int) {} };
struct A { int operator()(long) { return 10; } operator FI() { return fi; } };
struct B { int operator()(short) { return 13; } operator FI() { return fi; } };
struct C { int operator()(int) { return 14; } operator FL() { return fl; } };
struct D { int operator()(Y) { return 15; } operator FE() { return fe; } };
struct E { int operator()(Y) { return 16; } operator FII() { return fii; } };
struct F { int operator()(int, long) { return 17; } operator FII() { return fii; } };
struct G { int operator()(Y) { return 18; } int operator()(long) { return 19; } operator FI() { return fi; } };
struct H { template <class T> int operator()(T) { return 20; } operator FI() { return fi; } };
struct I { int operator()(Y, int) { return 21; } operator FI() { return fi; } };
int main() { A a; B b; C c; D d; E e; F f; G g; H h; I i; printf("%d %d %d %d %d %d %d %d %d %d\n", a(1), b(1), c(1), d(1), e(1), e(1, 2), f(1, 2), g(1), h(1), i(1)); }
