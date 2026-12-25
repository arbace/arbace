// cpp-static-init-1225: what stays with the whole class, [class.mem.general]/7: a default member initializer, a default argument, a function's body; and
// a class template's static member, instantiated when it is used ([temp.inst]/3), but one of placeholder type, with the class.
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
template <class T, int N, class = void> struct D { static constexpr int v = 0; };
template <class T, int N> struct D<T, N, decltype((void)dv<T &>().m)> { static constexpr int v = 1; };
struct A { int k = D<A, 1>::v; int f(int q = D<A, 2>::v) { return q + D<A, 4>::v; } int m; };
template <class T> struct H { static constexpr int x = D<H, 1>::v; static constexpr auto y = D<H, 2>::v; static inline int z = D<H, 3>::v; T m; };
int log(int k) { printf("i%d ", k); return k; }
struct S { static inline int a = log(1); struct B { static inline int b = log(2); int m; }; static inline int c = log(3) + a; int m; };
int d = log(4);
struct V { static int f() { return V{5}.m + sizeof(V); } static inline int x = f(); int m; };
int main() {
  A a{};
  printf("%d %d\n", a.k, a.f());
  printf("%d %d %d\n", H<int>::x, H<int>::y, H<int>::z);
  printf("%d %d %d %d %d\n", S::a, S::B::b, S::c, d, V::x);
}
