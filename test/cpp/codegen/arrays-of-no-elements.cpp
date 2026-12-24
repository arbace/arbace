// An array of no elements in a deduction, a pointer parameter's default, bounds that are expressions, calls among them.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vrcw5 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); }; 
template<int I, class T = int[1 - I]> int u(int) { return 1; } template<int I> int u(...) { return 2; } void run() { P4(u<0>(0), u<1>(0), u<2>(0), 0); }
}
namespace vrcw6 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
constexpr int big(int n) { return n * 1000; } template<int I, int (*)[big(I)] = nullptr> int t(int) { return 1; } template<int I> int t(...) { return 2; } template<int I, int (*)[I] = nullptr> int v(int) { return 1; } template<int I> int v(...) { return 2; } void run() { P4(t<1>(0), t<-1>(0), v<1>(0), v<-1>(0)); }
}
namespace vbb2 {
template <class T, int N, int (*)[N] = nullptr> int a(T) { return 1; } template <class T, int N> int a(...) { return 2; } template <class T, int N, int (&)[N] = *(int (*)[N])nullptr> int b(T) { return 1; } template <class T, int N> int b(...) { return 2; } template <class T, int N, int K = sizeof(int[N])> int c(T) { return K; } template <class T, int N> int c(...) { return 2; } template <class T, int N, class = int (*)[N - 1]> int d(T) { return 1; } template <class T, int N> int d(...) { return 2; } void run() { P4(a<int, 1>(0), a<int, 0>(0), a<int, -1>(0), 0); P4(c<int, 1>(0), c<int, 0>(0), c<int, -1>(0), 0); P4(d<int, 2>(0), d<int, 1>(0), d<int, 0>(0), 0); }
}
namespace vbb3 {
template <class T, int N, class = int[N]> struct S { static constexpr int v = sizeof(T[N]); }; template <class T, int N> int e(int, S<T, N> * = nullptr) { return 1; } template <class T, int N> int e(...) { return 2; } template <class T, int N, class = S<T, N>> int f(int) { return 1; } template <class T, int N> int f(...) { return 2; } template <class T, int N> struct Q { int z[N]; }; template <class T, int N, class = decltype(sizeof(Q<T, N>))> int g(int) { return 1; } template <class T, int N> int g(...) { return 2; } template <class T, int N> concept C = requires { typename Q<T, N>; sizeof(T[N]); }; template <class T, int N> requires (sizeof(T[N]) > 0) int h(int) { return 1; } template <class T, int N> int h(...) { return 2; } void run() { P4(S<int, 0>::v, e<int, 0>(0), e<int, 1>(0), f<int, 1>(0)); P4(f<int, 0>(0), g<int, 0>(0), C<int, 0>, C<int, 1>); P4(h<int, 0>(0), h<int, 1>(0), 0, 0); }
}
namespace vbd3 {
int g; struct S { int x; }; template <class T, int *Q = nullptr> int a(T) { return Q == nullptr; } template <class T, int *Q = &g> int b(T) { return ++*Q; } template <int *Q = &g> struct K { static constexpr bool v = Q != nullptr; }; template <int *Q = nullptr> struct L { static constexpr bool v = Q != nullptr; }; template <class T, const char *C = nullptr, void (*F)() = nullptr> int c(T) { return !C && !F; } template <class T, class U = S, int U::*M = nullptr> int d(T) { return M == nullptr; } void run() { int b1 = b(1), b2 = b<int, &g>(2); P4(a(1), b1, b2, g); P4(K<>::v, K<nullptr>::v, L<>::v, L<&g>::v); P4(c(1), d(1), __is_same(K<>, K<&g>), __is_same(L<>, L<nullptr>)); }
}
namespace vbf1 {
constexpr int big(int n) { return n * 3; } template <int I> int f(int (&)[I + 1]) { return I; } template <int I> int g(int (*)[big(I) + I]) { return I + 10; } template <int I, class T> int h(T (&)[sizeof(T) * I], T (*)[I] = nullptr) { return I + 20; } void run() { int a[3], b[8]; P4(f<2>(a), g<2>(&b), h<2>(b), 0); }
}
namespace vbf2 {
constexpr int big(int n) { return n * 3; } template <int I, class T> int h(T (&)[sizeof(T) * I]) { return 1; } template <int I, class T> int h(...) { return 2; } template <class T, int I> int k(il<I>, T (&)[big(I)]) { return 1; } template <class T, int I> int k(il<I>, ...) { return 2; } template <int I> int k(il<I>, ...) { return 3; } void run() { int b[8], c[7], d[6]; P4((h<2, int>(b)), (h<2, int>(c)), k(il<2>(), d), k(il<2>(), c)); P4(k(il<1>(), d), 0, 0, 0); }
}
namespace vbe1 {
constexpr int big(int n) { return n * 3; } template<int I, int (*)[big(I)] = nullptr> int t(int) { return 1; } void run() { P4(t<1>(0), 0, 0, 0); }
}
int main() { vrcw5::run(); vrcw6::run(); vbb2::run(); vbb3::run(); vbd3::run(); vbf1::run(); vbf2::run(); vbe1::run(); }
