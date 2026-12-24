// A constexpr object is not written by a constant evaluation, nor a mutable member of it read; a digit separator is no literal; k[I] in a type requirement.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace rfg5 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
constexpr int k[] = {1, 2}; constexpr int two(int i) { return i + 1; }
constexpr int w(const int *q) { const_cast<int *>(q)[1] = 9; return 1; } template<class T, int N = w(k)> int t(T) { return 1; } template<class T> int t(...) { return 2; } void run() { constexpr int a = k[1]; int r = t<int>(0); constexpr int b = k[1]; int c[k[1]]; P4(r, a, b, (int)sizeof(c) / 4); }
}
namespace rac02 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); static constexpr int n = sizeof...(N); }; template<class T, class U> constexpr bool same = false; template<class T> constexpr bool same<T, T> = true;
struct S { int a; mutable int m; }; constexpr S s{1, 2}; constexpr int g(const S &x) { x.m = 7; return x.m; } template<class T, int N = g(s)> constexpr int t(T) { return 1; } template<class T> constexpr int t(...) { return 2; } template<class T, int N = s.m> constexpr int u(T) { return 1; } template<class T> constexpr int u(...) { return 2; } void run() { P4(t<int>(0), u<int>(0), il<s.a>::s, s.m); }
}
namespace rcw2 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
struct S { int a; constexpr int g() const { return const_cast<S *>(this)->a++; } }; constexpr S s{1}; template<class T, int N = s.g()> int t(T) { return 1; } template<class T> int t(...) { return 2; } void run() { int r = t<int>(0); int z[s.a]; P4(r, il<s.a>::s, (int)sizeof(z) / 4, 0); }
}
namespace rcl1 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
template<class... X> int sum(X... x) { return (0 + ... + x); } template<int... M> int f() { return sum((1'000 + M + 2'000)...); } void run() { P4(f<1, 2>(), 0, 0, 0); }
}
namespace rfg1 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
constexpr int k[] = {1, 2}; constexpr int two(int i) { return i + 1; }
template<int I> struct W { static constexpr bool ok = requires { typename il<k[I]>; }; static constexpr bool o2 = requires { typename il<two(I)>; }; static constexpr bool o3 = requires { typename il<I>; }; }; void run() { P4(W<0>::ok, W<0>::o2, W<0>::o3, W<5>::ok); }
}
namespace rfg3 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
constexpr int k[] = {1, 2}; constexpr int two(int i) { return i + 1; }
template<int I> bool f() { if constexpr (requires { typename il<k[I]>; }) return true; else return false; } template<int I> int g() requires requires { typename il<k[I]>; } { return 1; } template<int I> int g() { return 2; } void run() { P4(f<0>(), f<9>(), g<1>(), g<9>()); }
}
int main() { rfg5::run(); rac02::run(); rcw2::run(); rcl1::run(); rfg1::run(); rfg3::run(); }
