// An alignment by a constant expression, as the code generator lays it out (cpp-alignas-1224): `alignas(sizeof 0)` was refused, sizeof read
// in parentheses only. g++ 15.2's and clang++ 23.1.5's output.
extern "C" int printf(const char *, ...);
int x; struct Q { long l; }; Q qq;
struct A { char a; alignas(sizeof 0) int b; };
struct B { char a; alignas(sizeof x * 4) int b; };
struct C { char a; alignas(sizeof qq.l) char b; char c; };
struct D { char a; __attribute__((aligned(sizeof 0ll))) char b; [[gnu::aligned(0x20)]] char c; };
struct alignas(sizeof 0 * 8) E { char c; };
template <class T, int N> struct F { char a; alignas(N * sizeof 0) alignas(alignof(T) * 2) T b; };
template <class... Ts> struct G { char a; alignas(sizeof(Ts)...) char b; alignas(sizeof...(Ts)) char c; };
#define P(T) printf(#T " %d %d %d\n", (int)sizeof(T), (int)alignof(T), (int)__builtin_offsetof(T, b))
using F1 = F<double, 2>; using F2 = F<char, 8>; using G4 = G<int, char, double, short>;
int main() {
  P(A); P(B); P(C); P(D); P(F1); P(F2); P(G4); printf("%d %d\n", (int)sizeof(E), (int)__builtin_offsetof(D, c));
  A a = {1, 2}; F1 f = {3, 4.5}; alignas(sizeof 0 * 16) char c[2] = {5, 6}; alignas(sizeof x << 5) static char s;
  printf("%d %d %d %g %d %d %d\n", a.a, a.b, f.a, f.b, c[1], (int)((unsigned long)c % 64), (int)((unsigned long)&s % 128));
}
