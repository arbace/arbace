// cpp-diff-2-1223: the built-in <=>, [expr.spaceship]: enumerations, a derived class's pointer and its base's, void pointers, and what
// narrowing, bool and unrelated operands refuse.
#include <compare>
extern "C" int printf(const char *, ...);
namespace operands {
struct Z { int z; }; struct A { int x; }; struct D : Z, A { int y; }; enum E : unsigned char { e0, e1 = 200 };
enum class S : int { a = -5, b = 5 }; enum F { f0, f1 };
struct R { E e; S s; int *p; auto operator<=>(const R &) const = default; };
template <class T, class U> constexpr bool can = requires(T t, U u) { t <=> u; };
template <class T, class U> int c(T a, U b) { auto r = a <=> b; return r < 0 ? -1 : r > 0 ? 1 : r == 0 ? 0 : 2; }
void run() {
  D d[2]; A *a = &d[0]; D *p = &d[0]; int k[3]; const int *ck = k; void *v = k;
  printf("%d %d %d %d\n", c(e0, e1), c(e1, e0), c(S::a, S::b), c(S::b, S::b)); printf("%d %d %d\n", c(p, a), c(a, p), c(&d[1], a));
  printf("%d %d %d\n", c(k + 1, ck), c(v, ck), c(ck, v));
  printf("%d %d %d %d %d\n", c(1, 2L), c(1.5, 2), c(true, false), c(-1, 1), c(__builtin_nan(""), 1.0));
  printf("%d%d%d%d%d%d%d%d%d%d%d\n", can<int, unsigned>, can<bool, int>, can<bool, bool>, can<E, F>, can<E, E>, can<S, S>, can<S,
      int>, can<E, double>, can<F, int>, can<int *, double *>, can<int, double>);
  printf("%d%d%d%d\n", can<void (*)(), void (*)()>, can<int *, decltype(nullptr)>, can<unsigned char, int>, can<long, unsigned>);
  R x{e0, S::a, k}, y{e0, S::a, k + 1}, z{e1, S::b, k}; printf("%d %d %d %d\n", x < y, x < z, y < z, x == x);
}
}
namespace enumerations {
enum F { f0, f1 }; enum G { g0, g1 = 70000 }; enum H { h0 = -1, h1 }; enum U { u0, u1 = 3000000000u }; enum E : unsigned { e0 };
template <class T, class U> constexpr bool can = requires(T t, U u) { t <=> u; };
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
void run() { F f = f0; G g = g0; H h = h0; U u = u0; E e = e0;
  printf("%d %d %d %d %d\n", f - 1 < 0, g - 1 < 0, h - 1 < 0, u - 1 < 0, e - 1 < 0);
  printf("%d%d%d%d%d\n", same<decltype(+f), int>, same<decltype(+g), int>, same<decltype(+h), int>, same<decltype(+u), unsigned>,
      same<decltype(+e), unsigned>);
  printf("%d%d%d%d%d\n", can<F, int>, can<G, int>, can<H, int>, can<U, int>, can<E, int>);
  printf("%d%d%d%d%d\n", can<int, F>, can<int, G>, can<long, F>, can<F, long>, can<F, unsigned>);
  printf("%d%d%d%d%d%d\n", can<unsigned char, unsigned>, can<bool, bool>, can<char, unsigned>, can<H, unsigned>, can<short,
      unsigned long>, can<unsigned short, unsigned long>); printf("%d %d %d\n", (f <=> 1) < 0, (2 <=> f) > 0, (h <=> -1) == 0); }
}
namespace constants { // a signed operand that is a constant expression narrows by its value
const int ci = 5; constexpr int cz = 1; enum Neg { n0 = -1, n1 = 2 };
template <int N> int h(unsigned x) { auto r = x <=> N; return r < 0 ? -1 : r > 0; }
int o(std::strong_ordering x) { return x < 0 ? -1 : x > 0; }
template <class T> constexpr bool minus = requires(T u) { u <=> -1; };
template <class T> constexpr bool plus = requires(T u) { u <=> +1; };
template <class T> constexpr bool variable = requires(T u, int i) { u <=> i; };
void run() {
  unsigned u = 4; unsigned long ul = 6; const int li = 3; constexpr int lc = 4; static const short ls = 5; const long ll = 7;
  printf("%d %d %d %d %d\n", o(u <=> (1 + 1)), o(u <=> li), o(u <=> lc), o(u <=> +5), o(u <=> ls));
  printf("%d %d %d %d %d\n", o(ul <=> ll), o(6 <=> ul), o(ci <=> u), o(u <=> cz), h<9>(u));
  printf("%d %d %d\n", o(u <=> (int)sizeof(int)), o(u <=> (li > 2 ? 2 : -2)), o(u <=> 'a'));
  printf("%d%d%d%d\n", minus<unsigned>, plus<unsigned>, variable<unsigned>, variable<int>);
}
}
int main() { operands::run(); enumerations::run(); constants::run(); }
