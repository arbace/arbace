// cpp-native-ordinary-1225: decltype of a structured binding's name is its referenced type, [dcl.struct.bind]/7 and /8 with
// [dcl.type.decltype]/1.1: the checker had taken the type of the object it names, and refused `int &r`'s, a const array's element's,
// a tuple-like class's and decltype(auto)'s, all right programs.
extern "C" int printf(const char *, ...);
namespace std { template <class T> struct tuple_size; template <unsigned long I, class T> struct tuple_element; }
struct Q { int i; template <unsigned long I> int get() const { return I + i; } };
template <> struct std::tuple_size<Q> { static constexpr unsigned long value = 2; };
template <unsigned long I> struct std::tuple_element<I, Q> { using type = int; };
struct P { int a; const double b; int &r; };
struct M { int &&r; int *p; };
template <class A, class B> struct same { static constexpr bool v = false; };
template <class A> struct same<A, A> { static constexpr bool v = true; };
template <class T> int f(T t) { auto &[a, b, r] = t; static_assert(same<decltype(a), int>::v); static_assert(same<decltype(r), int &>::v); static_assert(same<decltype(b), const double>::v); return a + r; }
int main() {
  int x = 1, q[2] = {1, 2};
  P p{1, 2.5, x};
  auto [a, b, r] = p; const auto &[ca, cb, cr] = p;
  static_assert(same<decltype(a), int>::v); static_assert(same<decltype(b), const double>::v); static_assert(same<decltype(r), int &>::v); static_assert(same<decltype((a)), int &>::v);
  static_assert(same<decltype(ca), const int>::v); static_assert(same<decltype(cr), int &>::v);
  decltype(auto) dr = r; decltype(auto) da = a; static_assert(same<decltype(dr), int &>::v); static_assert(same<decltype(da), int>::v);
  dr = 5; da = 9;
  auto l = [&] { static_assert(same<decltype(r), int &>::v); static_assert(same<decltype(a), int>::v); return a; };
  const auto &[e0, e1] = q; static_assert(same<decltype(e0), const int>::v);
  M m{static_cast<int &&>(x), &x}; auto &[mr, mp] = m; static_assert(same<decltype(mr), int &&>::v); static_assert(same<decltype((mr)), int &>::v); static_assert(same<decltype(*mp), int &>::v);
  Q t{3}; auto [t0, t1] = t; static_assert(same<decltype(t0), int>::v); static_assert(same<decltype((t0)), int &>::v);
  printf("%d %d %d %d %d %d\n", x, a, l(), f(p), t0, t1);
}
