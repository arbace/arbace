// cpp-span-assign-1224: n > cap of an enumeration is the built-in operator, no (n <=> cap) > 0, whose operator> had been defined here and
// in the C++ runtime's format.cc, print.cc, sstream-inst.cc and text_encoding.cc where clang defines none (op-enum.sig)
#include <compare>
extern "C" int printf(const char *, ...);
enum { cap = 15 }; enum class SC : int { a, b }; enum E { e1, e2 };
struct S { enum { most = 7 }; unsigned long n; };
unsigned long nn = 3;
int f1(unsigned long x) { return x > cap; }
int f2(int x) { return x < cap; }
int f3(SC x) { return x < SC::b; }
int f4(E x) { return x < e2; }
int f5(E x, unsigned long y) { return y <= x; }
int f6(S s) { return s.n >= S::most; }
int main() { printf("%d%d%d%d%d%d\n", f1(nn), f2(3), f3(SC::a), f4(e1), f5(e1, nn), f6(S{nn})); }
