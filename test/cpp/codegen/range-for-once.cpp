// cpp-requires-1224: [stmt.ranged]/1, a range-for binds its range once, `auto &&__range = init;`, an array's as a class's: `for (int x : f())` of an
// `int (&f())[2]` had called f twice. Calls and element values counted, and the lifetime of a temporary whose member is the range.
#include <initializer_list>
extern "C" int printf(const char *, ...);
int n, d; int a2[2] = {6, 7}, aa[2][3] = {{1, 2, 3}, {4, 5, 6}}; int (&f())[2] { n++; return a2; } int (&ff())[2][3] { n += 10; return aa; } int (*pa())[3] { n += 100; return aa + 1; }
struct S { int a[3]; int m[2][2]; ~S() { d++; } }; S mk(int k) { n += 1000; return S{{k, k + 1, k + 2}, {{k, 1}, {2, 3}}}; } S gs{{9, 8, 7}, {{1, 2}, {3, 4}}}; S &gr() { n += 10000; return gs; } S *gp() { n += 20000; return &gs; }
struct Q { int v; Q(int v) : v(v) {} Q(const Q &q) : v(q.v) { n += 100000; } ~Q() { d += 10; } }; struct Qs { Q q[2]; }; Qs mq() { return Qs{{Q(4), Q(5)}}; } const char (&str())[4] { n++; return "abc"; }
template <class T> int sum(T &&t) { int s = 0; for (auto x : t()) s = s * 10 + x; return s; } int i;
#define P(...) { n = d = i = 0; int s = 0; __VA_ARGS__ printf("%d %d %d\n", s, n, d); }
int main() {
  P(for (int x : f()) s = s * 10 + x;) P(for (int &x : f()) s += x++;) P(for (int x : (f(), f())) s += x;) P(for (auto &r : ff()) for (int x : r) s = s * 10 + x;) P(for (int x : ff()[1]) s = s * 10 + x;)
  P(for (int x : *pa()) s = s * 10 + x;) P(for (int x : mk(3).a) s = s * 10 + x + d;) P(for (auto &r : mk(3).m) for (int x : r) s = s * 10 + x + d;) P(for (int x : gr().a) s = s * 10 + x;) P(for (int x : gp()->a) s += x;)
  P(for (int x : gr().m[1]) s += x;) P(for (int x : aa[i++]) s = s * 10 + x; s = s * 10 + i;) P(for (int x : {1, 2, 3}) s = s * 10 + x;) P(for (auto &q : mq().q) s = s * 10 + q.v + d;) P(for (Q q : mq().q) s = s * 10 + q.v;)
  P(for (char c : str()) s += c;) P(for (char c : "ab") s += c;) P(for (auto [x, y] : gr().m) s += x * y;) P(s = sum(f);) P(for (int k = 2; int x : f()) { if (x == 7) break; s += k * x; continue; }) P(s = [] { int t = 0; for (int x : f()) t += x; return t; }();)
  P(for (int x : i ? f() : gr().m[0]) s += x;) P(int l[2] = {3, 4}; for (int x : l) s += x;) P(for (int x : static_cast<int (&&)[2]>(f())) s += x;)
}
