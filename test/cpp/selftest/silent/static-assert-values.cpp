// cpp-static-assert-1224: right assertions, by what they evaluate
extern "C" int printf(const char *, ...);
template <class T> concept Complete = requires { sizeof(T); };
struct Fwd; struct Nev; struct L;
static_assert(!Complete<Fwd>); static_assert(!Complete<Nev>); struct Fwd { int k; }; struct Full { int k; }; static_assert(Complete<Full>);
int f() { static_assert(!Complete<L>); return 1; } struct L { char c; }; 
struct Self { int a; void g() { static_assert(sizeof(Self) == 8); } int b; };
constexpr int later(); constexpr int later() { return 7; } static_assert(later() == 7);
template <int N> struct Fib { static constexpr int v = Fib<N - 1>::v + Fib<N - 2>::v; }; template <> struct Fib<0> { static constexpr int v = 0; }; template <> struct Fib<1> { static constexpr int v = 1; };
static_assert(Fib<20>::v == 6765);
constexpr const char *s = "abc"; static_assert(s[1] == 'b'); static_assert("xy"[1] == 'y');
constexpr int loop() { int n = 0; for (int i = 0; i < 1000; ++i) n += i; return n; } static_assert(loop() == 499500);
struct V { int d[4]{}; constexpr int &operator[](int i) { return d[i]; } constexpr int sum() const { int r = 0; for (int x : d) r += x; return r; } };
constexpr V mk() { V v; v[1] = 4; v[3] = 5; return v; } static_assert(mk().sum() == 9);
static_assert(1.5 + 1.5 == 3.0); static_assert(!(0.1f == 0.1)); enum class E : char { a = 3 }; static_assert(static_cast<int>(E::a) == 3); static_assert(sizeof(E) == 1);
static_assert(__is_base_of(V, V)); static_assert(!__is_constructible(V, int, int, int, int, int)); static_assert(alignof(double) == 8);
constexpr int V::*pm = nullptr; static_assert(pm == nullptr); static_assert(&f != nullptr);
template <class... T> constexpr int cnt = sizeof...(T); static_assert(cnt<int, char, V> == 3);
auto lam = [](int x) { return x * 2; }; static_assert(lam(4) == 8); static_assert([] { return true; }());
int main() { extern int q; static_assert(sizeof q == 4); using T = decltype(q); static_assert(__is_same(T, int)); int a[5]; static_assert(sizeof a / sizeof *a == 5); (void)a;
 const int &r = 3; static_assert(sizeof r == 4); for (int i = 0; i < 1; i++) { static_assert(sizeof i == 4); } printf("%d %d\n", f(), lam(2)); }
