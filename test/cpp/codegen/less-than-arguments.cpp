// A < after a name that is no template is the operator in a template argument.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vrh1 {
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int N> constexpr int g() { return il<N < 5>::s; } void run() { P(g<3>()); }
}
namespace vrh4 {
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> constexpr int g() { return il<N < 5 ...>::s; } void run() { P((g<3, 4>())); }
}
namespace vrh5 {
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> constexpr int g() { return il<N < 5 ? 1 : 2 ...>::s; } void run() { P((g<3, 4>())); }
}
namespace vrh6 {
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int M, int N> constexpr int g() { return il<M < N, N <= M, M < 3>::s; } void run() { P((g<3, 4>())); }
}
namespace vra3 {
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> constexpr int f(il<N...>) { return il<N < 5 ...>::s; } void run() { P(f(il<3, 5, 7>())); }
}
namespace vbm1 {
namespace ns { constexpr int k = 3; struct Q { static constexpr int z = 9; }; } constexpr int gk = 2; struct X { static constexpr int v = 4; template <int N> static constexpr int w = N; }; template <class T, int N> int f() { return il<T::v < 5, N < 3, ns::k < N, ns::Q::z < 5, gk < N, T::template w<N> < 9>::s; } template <bool B> struct en { typedef int type; }; template <> struct en<false> {}; template <int N> typename en<N < 5>::type h(int) { return 1; } template <int N> int h(...) { return 2; } template <int N, class = typename en<N < 5>::type> int i(int) { return 1; } template <int N> int i(...) { return 2; } template <int N> struct R : il<N < 5, (N > 2)> { static constexpr int q = R<N < 1 ? 0 : N - 1>::q + 1; il<N < 3> m; int g() { return m.s; } }; template <> struct R<0> { static constexpr int q = 0; }; void run() { P4((f<X, 4>()), h<4>(0), h<5>(0), i<4>(0)); P4(i<5>(0), R<4>::s, R<4>::q, R<2>().g()); const int l = 2; P4(il<l < 5>::s, (en<l < 3>::type)7, il<l < 1, 3>::s, 0); int a = 1, b = 5; P4(a < b, a < l, il<l < 3 && 2 < l>::s, 0); }
}
namespace vbm2 {
template <int N> int h() { return il<N < 5>::s; } struct X { static constexpr int v = 4; template <int N> static constexpr int w = N; }; template <class T, int N> int f() { return il<T::template w<N> < 9>::s; } void run() { P4((f<X, 4>()), h<4>(), 0, 0); }
}
namespace vbm3 {
namespace ns { constexpr int k = 3; struct Q { static constexpr int z = 9; }; } template <class T, int N> int f() { return il<T::z < 5, N < 3>::s; }  template <int N> int g() { return il<ns::k < N, ns::Q::z < 5>::s; } void run() { P4((f<ns::Q, 2>()), g<4>(), 0, 0); }
}
namespace vbm4 {
template <int N> struct R : il<N < 5, (N > 2)> { static constexpr int q = R<N < 1 ? 0 : N - 1>::q + 1; il<N < 3> m; int g() { return m.s; } }; template <> struct R<0> { static constexpr int q = 0; }; void run() { P4(R<4>::s, R<4>::q, R<2>().g(), 0); }
}
namespace vbm5 {
template <bool B> struct en { typedef int type; }; template <> struct en<false> {}; void run() { const int l = 2; P4(il<l < 5>::s, (en<l < 3>::type)7, il<l < 1, 3>::s, 0); int a = 1, b = 5; P4(a < b, a < l, il<l < 3 && 2 < l>::s, 0); }
}
int main() { vrh1::run(); vrh4::run(); vrh5::run(); vrh6::run(); vra3::run(); vbm1::run(); vbm2::run(); vbm3::run(); vbm4::run(); vbm5::run(); }
