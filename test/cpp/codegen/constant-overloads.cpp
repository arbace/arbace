// cpp-diff-6-1224: a constant call in a template argument or an array bound takes its function by overload resolution ([over.match]): the
// first of the right number of parameters had been taken, il<o(5)> 1 for 2
extern "C" int printf(const char *, ...);
template <int N> struct il { static constexpr int v = N; };
constexpr int o(char) { return 1; } constexpr int o(int) { return 2; } constexpr int o(long) { return 3; } constexpr int o(unsigned) { return 4; } constexpr int o(bool) { return 5; }
constexpr int d(int, int = 1) { return 6; } constexpr int d(char) { return 7; }
template <class T> constexpr int t(T) { return 8; } constexpr int t(int) { return 9; }
enum E { A = 3 }; constexpr int e(E) { return 10; } constexpr int e(int) { return 11; }
namespace n { constexpr int q(char) { return 12; } constexpr int q(long) { return 13; } }
const long L = 4; const char C = 5; constexpr short H = 6;
template <char I, long J> struct S { int a[o(I)]; int b[o(J)]; int c[o(I + 1)]; static constexpr int r = il<o(I)>::v * 10 + il<o(J)>::v; };
constexpr int big(int i) { return i * i; } constexpr int big(char) { return 99; }
template <char I> int g(int (*q)[big(I)]) { return sizeof(*q) / 4; }
template <char I> il<big(I)> h() { return {}; }
int main() {
  printf("%d %d\n", g<3>(nullptr), h<3>().v);
  printf("%d %d %d %d %d\n", il<o(5)>::v, il<o(5L)>::v, il<o('a')>::v, il<o(5u)>::v, il<o(true)>::v);
  printf("%d %d %d %d %d\n", il<o(L)>::v, il<o(C)>::v, il<o(H)>::v, il<o((char)3)>::v, il<o(long(3))>::v);
  printf("%d %d %d %d %d\n", il<o(static_cast<long>(3))>::v, il<o((3))>::v, il<o(-3)>::v, il<o(L + 1)>::v, il<o(C + C)>::v);
  printf("%d %d %d %d\n", il<d('a')>::v, il<t(1)>::v, il<e(A)>::v, il<e(1)>::v);
  printf("%d %d\n", il<n::q('a')>::v, il<n::q(2L)>::v);
  int x[o(5)], y[o(5L)], z[o(C)];
  printf("%d %d %d\n", (int)(sizeof x / 4), (int)(sizeof y / 4), (int)(sizeof z / 4));
  S<3, 4> s; printf("%d %d %d %d\n", (int)(sizeof s.a / 4), (int)(sizeof s.b / 4), (int)(sizeof s.c / 4), s.r);
}
