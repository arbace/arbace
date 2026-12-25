// cpp-native-ordinary-1225: the checker refused these: decltype of a member of a const object has not the object's const ([dcl.type.decltype]/1.3),
// and a const array's elements are const (ab604: a structured binding's too)
extern "C" int printf(const char *, ...); namespace std { template <class T> T &&mv(T &t) { return static_cast<T &&>(t); } }
int k(const int *) { return 1; } int k(int *) { return 2; } int f(int &) { return 1; } int f(const int &) { return 2; } int fn(int) { return 7; }
struct C { int g() { return 1; } int g() const { return 2; } int g() volatile { return 3; } }; template <class A, class B> constexpr bool same = __is_same(A, B);
struct P { int arr[2]; int two[2][2]; const int c[2]; }; struct Q { int n; int &r; const int c; int b : 3; int a[2]; static int s; int f() const { static_assert(same<decltype(n), int> && same<decltype(this->n), int> && same<decltype(this->r), int &>); return n; } }; int Q::s = 4;
template <class T> int g(const T &t) { static_assert(same<decltype(t.n), int> && same<decltype(t.r), int &> && same<decltype((t.a)), const int (&)[2]>); decltype(t.n) z = 1; z++; return z; } struct U { Q q; int m; };
int main() {
  P p0{{1, 2}, {}, {4, 5}}; const auto &[arr, two, c] = p0; static_assert(same<decltype(arr), const int[2]> && same<decltype(two), const int[2][2]> && same<decltype(c), const int[2]>);
  int i = 1; const Q q{1, i, 2, 3, {1, 2}}; const U u{q, 5}; const Q *p = &q; static_assert(same<decltype(q.n), int> && same<decltype(q.r), int &> && same<decltype(q.c), const int> && same<decltype(q.b), int> && same<decltype((q.s)), int &>);
  static_assert(same<decltype(u.q.n), int> && same<decltype(p->n), int> && same<decltype(p->r), int &> && same<decltype((p->n)), const int &> && same<decltype((q.r)), int &> && same<decltype(u.q), Q> && same<decltype((u.q)), const Q &>);
  static_assert(same<decltype(std::mv(q).n), int> && same<decltype((std::mv(q).a)), const int (&&)[2]>); decltype(auto) d = q.n; d++; decltype(auto) e = (q.n); printf("%d %d %d %d %d\n", g(q), q.f(), d, f(e), k(arr) + k(two[1]));
}
