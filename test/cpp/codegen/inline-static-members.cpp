// cpp-loud-1224: inline static data members without an initializer are defined and default-initialized ([class.static.data]/4)
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace ie4 {
struct Q { int a; Q() : a(6) {} ~Q() { printf("~%d\n", a); } }; struct N { int k; }; struct S { static inline int c, m; static inline Q q; static inline N n; static inline N ar[3]; static inline const char *p; }; template <class T> struct U { static inline T t; static inline int k; }; struct V { int k; static const V a; static V b; }; inline constexpr V V::a{3}; inline V V::b{S::c + 8}; void run() { P(V::a.k, V::b.k, 0, 0); S::c++; S::m += 2; P(S::c, S::m, S::q.a, S::n.k); P(S::ar[2].k, S::p == nullptr, U<int>::t, U<Q>::t.a); P(++U<char>::k, U<int>::k, 0, 0); }
}
int main() { ie4::run(); }
