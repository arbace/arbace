// cpp-arrays-picks-1224: the bound of an array declared without one, [dcl.array]/7-8: completed by a later declaration, by a definition
// outside its class template, a partial or an explicit specialization's own; a pack's elements and elided braces counted.
extern "C" int printf(const char *, ...);
#define P(...) printf(#__VA_ARGS__ " %d\n", (int)sizeof(__VA_ARGS__))
struct Q { int a, b; };
template <class T, int N> int len(T (&)[N]) { return N; }
namespace redeclared {
extern int e1[]; extern Q e2[]; extern const char e3[]; extern int e4[]; extern int e4[4]; extern int e5[][2]; extern int e6[3]; extern int e6[];
int early() { return e1[2] + e2[1].b + e3[1] + e4[0] + e5[1][0]; }
int n4() { return sizeof(e4) + sizeof(e6); }
int e1[] = {1, 2, 3}; Q e2[] = {{1, 2}, {3, 4}}; const char e3[] = "hello"; int e4[4] = {9}; int e5[][2] = {{1, 2}, {3, 4}}; int e6[] = {1, 2, 3};
namespace in { extern int z[]; } int in::z[] = {1, 2, 3, 4, 5}; using in::z;
template <class T> extern int ev[]; template <class T> int ev[] = {1, 2, 3};
void run() {
  P(e1); P(e2); P(e3); P(e4); P(e5); P(e6); P(z); P(ev<int>); int r = 0; for (int x : e1) r = r * 10 + x;
  printf("%d %d %d %d %d\n", early(), n4(), len(e1), len(e3), r);
}
}
namespace members {
template <class T> struct A { static int a[]; static const char s[]; static int n() { return sizeof(a); } };
template <> int A<char>::a[] = {8, 9};
template <class T> int A<T>::a[] = {1, 2, 3}; template <class T> const char A<T>::s[] = "ab";
template <> int A<long>::a[] = {1, 2, 3, 4, 5}; template <> const char A<long>::s[] = "longer than it";
template <class T> struct A<T *> { static int a[]; }; template <class T> int A<T *>::a[] = {4, 5};
template <class T> struct M { static int a[][2]; }; template <class T> int M<T>::a[][2] = {{1, 2}, {3, 4}, {5}};
struct F { static int a[3]; }; template <class T> struct G { static int a[3]; };
template <> int G<int>::a[3] = {1}; template <class T> int G<T>::a[3] = {7, 8, 9};
void run() {
  P(A<int>::a); P(A<long>::a); P(A<char>::a); P(A<int *>::a); P(A<int>::s); P(A<long>::s); P(M<int>::a);
  int r = 0; for (int x : A<long>::a) r = r * 10 + x; for (auto &x : M<int>::a) r = r * 10 + x[0];
  printf("%d %s %d %d %d %d\n", r, A<long>::s, A<char>::a[1], A<char>::n(), G<int>::a[0], G<long>::a[0]);
}
}
namespace lists {
template <int... N> struct K { static int a[]; static constexpr int c[] = {N...}; }; template <int... N> int K<N...>::a[] = {N..., 0};
template <int... N> int pv[] = {N..., 7, 7};
template <class T> int mv[][3] = {{1}, {2}}; template <class T> int v[] = {1, 2}; template <class T> int v<T *>[] = {1, 2, 3, 4};
template <class... T> Q tq[] = {Q{sizeof(T), 1}..., {9, 9}};
int count; struct C { int v; C(int i) : v(i) { count++; } }; C cs[] = {C(1), 2, {3}}; Q qs[] = {Q{1, 2}, 3, 4, {5}}; int m3[][2] = {1, 2, 3, 4, 5};
void run() {
  P(K<>::a); P(K<4, 5>::a); P(K<4, 5, 6>::c); P(pv<>); P(pv<1, 2>); P(mv<int>); P(v<int>); P(v<int *>); P(tq<char, int>); P(cs); P(qs); P(m3);
  int r = 0; for (int x : K<4, 5>::a) r = r * 10 + x; for (int x : pv<1, 2>) r = r * 10 + x;
  printf("%d %d %d %d %d %d\n", r, mv<int>[1][0], tq<char, int>[2].b, count, qs[2].a, m3[2][0]);
}
}
namespace references {
extern int a[]; int (&ra)[] = a; int a[] = {1, 2, 3}; int k[] = {4, 5}; int (&r)[] = k; const int (&cr)[] = k; int (&&rr)[] = static_cast<int (&&)[2]>(k);
int f(int (&)[]) { return 1; } int f(...) { return 2; } int g(const int (&)[]) { return 1; } int g(int (&)[]) { return 2; }
void run() { int l[2] = {8, 9}; int (&lr)[] = l; printf("%d %d %d %d %d %d %d\n", ra[2], r[1], cr[1], rr[0], lr[1], f(l), g(k)); }
}
int main() { references::run(); redeclared::run(); members::run(); lists::run(); }
