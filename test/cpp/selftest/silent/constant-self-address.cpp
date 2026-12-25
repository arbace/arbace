// cpp-owed-3-1225: an object that holds its own address, two that point to each other, pointers to members, read by an earlier initializer
extern "C" int printf(const char *, ...);
struct L { const L *self; int n; constexpr L(int n) : self(this), n(n) { } }; struct D { L a, b; const int *q; constexpr D(int n) : a(n), b(n + 1), q(&b.n) { } };
constexpr int cnt(int n) { int s = 0; for (int i = 0; i < n; ++i) s += i; return s; } struct T { int n; const char *s; T *nx; }; constexpr T mt(int n, const char *s, T *nx) { T t{}; t.n = cnt(n); t.s = s + 1; t.nx = nx; return t; }
struct M { int a, b; int f() { return b; } }; struct Mp { int M::*d; int (M::*f)(); }; constexpr Mp mp(int M::*d, int (M::*f)()) { return {d, f}; } template <class X> struct Q { X *x; constexpr Q(X *x) : x(x) { } constexpr X *get() const { return x; } }; template <class X> constexpr Q<X> mq(X *x) { return Q<X>(x); }
extern const L l1; extern const D d1; extern T t1, t2; extern const Mp m1; extern Q<int> q1; extern int h; namespace n { extern const Q<const char> q2; } template <class X> struct St { static const Q<int> q; }; template <class X> const Q<int> St<X>::q = mq(&h);
int early() { M m{3, 9}; printf("%d %d %d %d %d\n", l1.self == &l1, d1.a.self == &d1.a, d1.b.self == &d1.b, d1.q ? *d1.q : -1, l1.n); printf("%d %c %d %d\n", t1.n, t1.s ? *t1.s : '-', t1.nx == &t2, t2.nx == &t1); printf("%d %d\n", m.*m1.d, m1.f ? (m.*m1.f)() : -1); printf("%d %c %d\n", q1.x ? *q1.x : -1, n::q2.x ? *n::q2.x : '-', St<int>::q.x ? *St<int>::q.x : -1); return 1; }
int e = early(); int h = 12;
const L l1(5); const D d1(6); T t1 = mt(5, "ab", &t2), t2 = mt(3, "cd", &t1); const Mp m1 = mp(&M::b, &M::f); Q<int> q1 = mq(&h); namespace n { const Q<const char> q2 = mq("z"); } int main() { }
