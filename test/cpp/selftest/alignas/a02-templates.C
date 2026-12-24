// cpp-alignas-1224: a01 in templates, packs, on local variables, a class; array bounds, bit-fields and arguments of the same operand.
// std: gnu++23
// judged: all
template <class T, class... Ts> struct A1 { char a; alignas(T) int b; }; A1<double> a1 = {1, 2}; static_assert(alignof(A1<double>) == 8);
template <class T> struct A2 { char a; alignas(T::v) int b; }; struct V { static constexpr int v = 16; }; A2<V> a2 = {1, 2}; static_assert(alignof(A2<V>) == 16);
template <class... Ts> struct A3 { char a; alignas(sizeof...(Ts)) int b; }; A3<int, int, int, int> a3 = {1, 2}; static_assert(alignof(A3<int, int, int, int>) == 4);
template <class... Ts> struct A4 { char a; alignas(Ts...) int b; }; A4<char, long double> a4 = {1, 2}; static_assert(alignof(A4<char, long double>) == 16);
template <class T> struct A5 { char a; alignas(sizeof T()) int b; }; A5<double> a5 = {1, 2}; static_assert(alignof(A5<double>) == 8);
template <int N> struct A6 { char a; alignas(N * sizeof 0) int b; }; A6<4> a6 = {1, 2}; static_assert(alignof(A6<4>) == 16);
template <class T> struct A7 { char a; alignas(alignof(T) * 2) int b; }; A7<double> a7 = {1, 2}; static_assert(alignof(A7<double>) == 16);
template <class T> struct A8 { T t; char a; alignas(sizeof 0 * 2) T b; }; A8<char> a8 = {1, 2, 3}; static_assert(alignof(A8<char>) == 8);
template <int... Ns> struct A9 { char a; alignas(Ns...) int b; }; A9<4, 32> a9 = {1, 2}; static_assert(alignof(A9<4, 32>) == 32);
void f() { alignas(sizeof 0ll) char c[3]; static_assert(alignof(c) == 8); alignas(sizeof c + 5) char d; static_assert(alignof(d) == 8); }
struct alignas(sizeof 0 * 4) S { char c; }; static_assert(sizeof(S) == 16);
int arr[sizeof 0]; static_assert(sizeof arr == 16); struct BF { int b : sizeof 0; }; template <int N> struct K { int a[N]; }; static_assert(sizeof(K<sizeof 0>) == 16);
enum En : int { q = sizeof 0ll }; static_assert(q == 8);
