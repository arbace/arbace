// What a constant expression may read: no const double's value, no volatile's, a const int's of a later definition; a pointer parameter's default.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vrcw4 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
const double cd = 2.0; template<class T, int N = (int)cd> int u(T) { return 1; } template<class T> int u(...) { return 2; } void run() { P4(u<int>(0), 0, 0, 0); }
}
namespace vba7 {
struct S { static const int k = (int)2.5; static constexpr double d = 3.5; static const int j = (int)d; static const float f; }; const float S::f = 4.5f; const int q = (int)S::d + S::j; void run() { int a[S::j]; P4((int)sizeof a / 4, il<S::k, q>::s, (int)S::f, 0); }
}
namespace vba8 {
const long double ld = 2.5L; template <class T, int N = ld < 3> int u(T) { return 1; } template <class T> int u(...) { return 2; } const int cx = 7; const volatile int cv = 3; template <class T, int N = cv> int v(T) { return 1; } template <class T> int v(...) { return 2; } extern const int ci; template <class T, int N = ci> int x(T) { return 1; } template <class T> int x(...) { return 2; } const int ci = 4; template <class T, int N = ci> int y(T) { return 1; } template <class T> int y(...) { return 2; } void run() { P4(u<int>(0), v<int>(0), x<int>(0), y<int>(0)); }
}
namespace vbb1 {
const double cd = 2.5; constexpr double ce = 2.5; const float cf = 1.5f; template <class T, int N = (int)(cd * 2)> int u(T) { return 1; } template <class T> int u(...) { return 2; } template <class T, int N = (int)(ce * 2)> int v(T) { return N; } template <class T> int v(...) { return 2; } template <class T, bool B = (cf > 1)> int w(T) { return 1; } template <class T> int w(...) { return 2; } template <int N> concept C = N == 5; void run() { P4(u<int>(0), v<int>(0), w<int>(0), 0); }
}
int main() { vrcw4::run(); vba7::run(); vba8::run(); vbb1::run(); }
