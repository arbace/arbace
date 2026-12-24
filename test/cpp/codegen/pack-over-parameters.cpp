// An expansion written where the template has parameters before its pack; a member template's parameters expanded from an outer pack.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vrbe06 {
template<class A, class... T> struct tp {}; template<class A, class B> struct pr {}; template<class A, class... T> int k(tp<A, pr<A, T>...>) { return sizeof(A) * 10 + sizeof...(T); } int k(...) { return -1; } template<class T> struct u { static constexpr int v = 0; }; template<class A, class... T> struct u<tp<pr<A, T>...>> { static constexpr int v = sizeof(A) * 10 + sizeof...(T); }; void run() { P4(k(tp<int, pr<int, char>, pr<int, int>>()), k(tp<int, pr<long, char>>()), (u<tp<pr<int, char>, pr<int, int>>>::v), (u<tp<pr<int, char>, pr<char, int>>>::v)); }
}
namespace vbl1 {
template <class A, class... T> struct tp {}; template <class A, class B> struct pr {}; template <class A, class... T> int k(tp<pr<A, T>...>) { return sizeof(A) * 10 + sizeof...(T); } int k(...) { return -1; } template <class... T> int l(tp<T...>) { return sizeof...(T); } template <class T> struct u { static constexpr int v = 0; }; template <class... T> struct u<tp<T...>> { static constexpr int v = sizeof...(T); }; template <class A, class... T> struct u<tp<A *, T *...>> { static constexpr int v = 10 + sizeof(A) + sizeof...(T); }; template <int A, int... N> struct vl {}; template <class T> struct w { static constexpr int v = -1; }; template <int... N> struct w<vl<N...>> { static constexpr int v = (N + ... + 0); }; void run() { P4(k(tp<pr<int, char>, pr<int, int>>()), k(tp<pr<int, char>, pr<char, int>>()), l(tp<int>()), l(tp<int, char, long>())); P4((u<tp<int, char>>::v), (u<tp<int *, char *>>::v), (u<tp<int *>>::v), (w<vl<1, 2, 3>>::v)); }
}
namespace vdc1 {
template <class... T> struct O { template <T... V> struct I { static constexpr int n = sizeof...(V); static constexpr int s = (0 + ... + (int)V); il<(int)V...> l; }; template <class U, T... V> struct J { static constexpr int s = sizeof(U) + (0 + ... + (int)V); }; }; void run() { P4((O<int, char>::I<3, 97>::n), (O<int, char>::I<3, 97>::s), (O<int, int>::I<4, 5>().l.s), (O<int, int>::J<long, 1, 2>::s)); P4((O<>::I<>::n), (O<short>::I<5>::s), 0, 0); }
}
namespace vda2 {
template <class... T> struct O { template <T... V> struct I; }; template <class... T> template <T... V> struct O<T...>::I { static constexpr int s = (0 + ... + (int)V); }; void run() { P4((O<int, char>::I<3, 97>::s), 0, 0, 0); }
}
int main() { vrbe06::run(); vbl1::run(); vdc1::run(); vda2::run(); }
