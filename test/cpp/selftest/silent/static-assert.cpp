// cpp-static-assert-1224: right assertions, in every place one may stand (g++ 15.2's and clang++ 23's output)
extern "C" int printf(const char *, ...);
static_assert(true); static_assert(sizeof(int) == 4, "int");
struct Fwd; template <class T> concept Complete = requires { sizeof(T); };
static_assert(!Complete<Fwd>); struct Fwd { int k; };
constexpr int f(int n) { return n ? n + f(n - 1) : 0; } static_assert(f(4) == 10);
struct C { static_assert(sizeof(long) == 8); int v; static constexpr int k = 3; static_assert(k == 3); };
struct B { constexpr explicit operator bool() const { return true; } }; static_assert(B{});
template <class T> struct P { static_assert(sizeof(T) == 4, "four"); T t; };
template <class T> void never() { static_assert(false, "never"); static_assert(sizeof(T) == 99); static_assert(sizeof(int) == 5); }
template <class T> struct Never { static_assert(false); static_assert(sizeof(int) == 5); };
template <class T> int g(T t) { static_assert(sizeof(T) == 4); static_assert(__is_same(T, int)); return t; }
template <class T> int h(T t) { if constexpr (sizeof(T) == 4) return 1; else { static_assert(false, "no"); return 2; } }
Never<int> *np; P<char> *pc;
int main() { constexpr int n = 3; const int m = 4; static_assert(n + m == 7); auto l = [=] { static_assert(n == 3); return 1; }; auto l2 = [&] { static_assert(m == 4); return 1; };
 P<int> p{5}; printf("%d %d %d %d %d\n", g(2), h(3), p.t, (int)sizeof l, (int)sizeof l2); static_assert(sizeof(l) == 1);
 struct Lo { static_assert(n == 3); int a[n]; }; static_assert(sizeof(Lo) == 12); static_assert(noexcept(1 + 1)); }
