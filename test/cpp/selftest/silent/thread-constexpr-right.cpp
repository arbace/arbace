// cpp-deleted-move-1224: constant initializers of thread_local constexpr and constinit variables in each place
extern "C" int printf(const char *, ...);
constexpr int sq(int x) { return x * x; } struct P { int x, y; constexpr P(int a) : x(a), y(sq(a)) {} constexpr int s() const { return x + y; } }; int g = 7;
thread_local constexpr int a = sq(3); thread_local constexpr P p(4); static thread_local constexpr const char *s = "text"; thread_local constexpr int arr[] = {1, sq(2), 9}; constinit thread_local int ci = sq(5); thread_local constexpr int *pg = &g; thread_local constexpr double d = 1 / 4.0; thread_local constexpr const int &r = a + 1 > 0 ? *&g : g;
struct S { static thread_local constexpr int a = sq(6); static inline constinit thread_local int c = sq(7); static thread_local constexpr P q{2}; }; template <class T> struct Tm { static thread_local constexpr T v = T(sizeof(T)); };
template <class T> int ft(T x) { static thread_local constexpr T k = T(8); thread_local constexpr P q(sizeof(T)); static constinit thread_local T c = sq(3); c += x; return k + q.s() + c; }
int main() { static thread_local constexpr int b = sq(11); thread_local constexpr P l(5); static constinit thread_local int c = 12; ci++; c++; S::c++; *pg += 1;
  printf("%d %d %s %d %d %d %g %d\n", a, p.s(), s, arr[1], ci, *pg, d, r); printf("%d %d %d %d\n", S::a, S::c, S::q.s(), Tm<long>::v == 8); printf("%d %d %d\n", b, l.s(), c); printf("%d\n", ft(1)); printf("%d\n", ft(1)); printf("%d\n", [] { static thread_local constexpr int z = sq(9); return z; }()); }
