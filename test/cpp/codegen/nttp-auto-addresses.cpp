// cpp-diff-3-1223: `auto`, `auto *`, `auto &` and `decltype(auto)` parameters given variables, functions, members, nullptr, arrays and
// the addresses of their elements and of a member of an object; a pointer parameter given an array.
extern "C" int printf(const char *, ...);
template <class T> struct tn { static constexpr int v = 50 + sizeof(T); };
template <> struct tn<int> { static constexpr int v = 1; }; template <> struct tn<char> { static constexpr int v = 2; };
template <> struct tn<short> { static constexpr int v = 3; };
template <> struct tn<unsigned long long> { static constexpr int v = 4; };
template <> struct tn<bool> { static constexpr int v = 5; }; template <> struct tn<unsigned> { static constexpr int v = 6; };
template <> struct tn<long> { static constexpr int v = 7; }; template <> struct tn<unsigned long> { static constexpr int v = 8; };
template <> struct tn<unsigned char> { static constexpr int v = 9; };
template <class T> struct tn<T *> { static constexpr int v = 100 + tn<T>::v; };
template <class T> struct tn<const T> { static constexpr int v = 200 + tn<T>::v; };
template <class T> struct tn<T &> { static constexpr int v = 400 + tn<T>::v; };
namespace one {
int gi = 3; static int si = 4; int arr[3] = {5, 6, 7}; const int ci = 8; int fn(int x) { return x + 1; } struct S { int a, b;
int m(int x) { return x * a; } int c(int x) const { return x + b; } static int s; }; int S::s = 11;
template <auto P> struct D { static int f() { return *P + tn<decltype(P)>::v * 1000; } };
template <auto F> int call(int x) { return F(x); }
template <auto M> int get(S &s) { return s.*M; }
template <auto M> int run(S &s, int x) { return (s.*M)(x); }
template <auto *P> int deref() { return *P + tn<decltype(P)>::v * 1000; }
template <auto &R> int ref() { return ++R + tn<decltype(R)>::v * 1000; }
template <decltype(auto) R> int da() { return (int)R + tn<decltype(R)>::v * 1000; }
template <auto X> constexpr bool isnull = X == nullptr;
void run() { S s{2, 9};
  printf("%d %d %d\n", D<&gi>::f(), D<&si>::f(), D<&S::s>::f()); printf("%d %d\n", D<&ci>::f(), D<arr>::f());
  printf("%d %d\n", call<fn>(4), call<&fn>(5)); printf("%d %d\n", get<&S::a>(s), get<&S::b>(s));
  printf("%d %d\n", run<&S::m>(s, 5), run<&S::c>(s, 5));
  printf("%d %d\n", deref<&gi>(), deref<arr>()); printf("%d\n", ref<gi>()); printf("%d %d\n", da<5>(), da<(gi)>());
  printf("%d %d\n", isnull<nullptr>, isnull<&gi>); }
}
namespace two {
int arr[4] = {4, 5, 6, 7}; struct S { int a; int k[3]; } st = {1, {2, 3, 4}}; const char msg[] = "hey"; struct B { int z = 5; };
struct D2 : B { int y = 6; } d2; B d2b; int fo(int x) { return x; } int fo(long x) { return x + 1; }
template <auto P> struct D { static int f() { return *P; } static constexpr auto p = P; };
template <const char *P> int cs() { return P[1]; } template <int *P> int ip() { return *P; }
template <auto &A> int ra() { return A[1] + sizeof(A); } template <B *P> int bp() { return P->z; }
template <int (*F)(int)> int cf() { return F(3); } template <auto F> int cg() { return F(3); }
template <auto A, auto B> constexpr bool sm = A == B;
template <int *P> struct Q1 { template <auto X> static int f() { return *X + *P; } static int g() { return D<P>::f() + f<P>(); } };
void run() { printf("%d %d %d\n", D<&arr[2]>::f(), 1, D<&st.k[1]>::f()); printf("%d %d %d\n", ip<arr>(), ip<arr>(), 0);
printf("%c %c\n", cs<msg>(), D<msg>::f()); printf("%d %d %d\n", ra<arr>(), ra<msg>(), bp<&d2b>());
printf("%d %d\n", cf<fo>(), cg<static_cast<int (*)(long)>(fo)>());
  printf("%d %d %d\n", sm<&arr[0], arr>, sm<&arr[1], arr>, sm<5, 5l>); printf("%d %d\n", Q1<arr>::g(), Q1<arr>::f<&arr[2]>());
  printf("%d\n", D<&arr[1]>::p == &arr[1]); }
}
int main() { one::run(); two::run(); }
