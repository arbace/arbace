// friends-2 (2): `friend F;` of a typedef of int, or of an enumeration, befriends nothing, not the global class F or E. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct F { template<class T> static int g(T t) { return requires { t.p; }; } }; struct E { template<class T> static int g(T t) { return requires { t.p; }; } };
namespace n { typedef int F; enum E { e0 }; class D { int p = 1; friend F; friend E; }; }
int main() { out(F::g(n::D()), E::g(n::D())); }
