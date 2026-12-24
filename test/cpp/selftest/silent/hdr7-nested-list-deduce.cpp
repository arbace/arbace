// cpp-headers-7-1224: a nested braced list of a class with a constructor and a destructor deduced as T(&&)[N][M] and
// const T(&)[N][M] ([temp.deduct.call]/1, each inner list an array's), the array temporary's elements destroyed last to first at
// the full-expression's end: cpp-headers-6-1224's (j) with such a class, a row of what was right already (a58e's reading's
// third loud refusal no more one at 9a2d8ea7c3): both compilers' output (main's runs, 2026-12-24).
extern "C" int printf(const char *, ...);
int n; struct S { int k; S(int k) : k(k) {} S(const S &o) : k(o.k) {} ~S() { n = n * 10 + k; } };
typedef decltype(sizeof 0) size_t;
template <class T, size_t N, size_t M> int h(T (&&a)[N][M]) { return N * 10 + M + a[1][0].k * 100; }
template <class T, size_t N, size_t M> int g(const T (&a)[N][M]) { return N * 10 + M + a[0][1].k * 100; }
template <class T, size_t N, size_t M> int w(T (&&a)[N][M]) { return N * 10 + M + a[1][2] * 100; }
int main() {
  printf("%d nested\n", h({{S(1), S(2)}, {S(3), S(4)}})); printf("%d after\n", n); n = 0;
  printf("%d const\n", g({{S(5), S(6), S(7)}, {S(8), S(9), S(1)}})); printf("%d after\n", n); n = 0;
  printf("%d ints\n", w({{1, 2, 3}, {4, 5, 6}}));
}
