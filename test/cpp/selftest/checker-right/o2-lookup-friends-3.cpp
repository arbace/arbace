// hidden friends asked in a substitution, and by a range-based for
extern "C" int printf(const char *, ...);
template <class T> struct It { T *p; };
// hidden friends of the argument's class, for its iterator
struct S { int v;
  friend bool operator==(It<S> a, It<S> b) { return a.p == b.p; } friend bool operator!=(It<S> a, It<S> b) { return a.p != b.p; } friend int operator*(It<S> a) { return a.p->v; } friend It<S> &operator++(It<S> &a) { ++a.p; return a; }
  friend int operator<<(It<S> a, int k) { return a.p->v * k; } friend void swap(It<S> &a, It<S> &b) { S *t = a.p; a.p = b.p; b.p = t; } };
template <class T> struct Box { T a[3]; };
struct X { int v; friend X *begin(Box<X> &b) { return b.a; } friend X *end(Box<X> &b) { return b.a + 3; } friend int size(const Box<X> &) { return 3; } };
template <class T> struct Rg { T *b, *e; }; struct Y { int v; template <class T> friend T *begin(Rg<T> r) { return r.b; } template <class T> friend T *end(Rg<T> r) { return r.e; } template <class T> friend int len(Rg<T> r, int) { return r.e - r.b; } };
// questions asked in a substitution
template <class T> auto has(int) -> decltype(size(*(T *)0), 1); template <class T> char has(...); template <class T> concept C = requires(T t) { t == t; swap(t, t); t << 1; };
template <class T> concept R = requires(T &t) { begin(t); end(t); }; template <class T> constexpr int pick(T) { return 0; } template <C T> constexpr int pick(T) { return 1; }
template <class T> int sum(T &r) { int s = 0; for (auto &x : r) s += x.v; return s; }
template <class T> int both(It<T> a, It<T> b) { swap(a, b); return (a << 2) + (a == b); }
struct Late; int use(It<Late> *); struct Late { friend int late(It<Late> *) { return 7; } }; int use(It<Late> *p) { return late(p); }
static_assert(sizeof(has<Box<X>>(0)) == sizeof(int)); static_assert(sizeof(has<Box<S>>(0)) == 1); static_assert(C<It<S>>); static_assert(!C<It<X>>); static_assert(R<Box<X>>); static_assert(!R<Box<S>>); static_assert(R<Rg<Y>>); static_assert(!R<Rg<X>>); static_assert(pick(It<S>{}) == 1 && pick(It<Y>{}) == 0);
int main() { S s[3] = {{1}, {2}, {3}}; It<S> a{s}, b{s + 3}; int n = 0; for (It<S> i = a; i != b; ++i) n = n * 10 + *i; b.p = s + 1; swap(a, b); Box<X> x{{{4}, {5}, {6}}}; int m = 0; for (X &q : x) m = m * 10 + q.v; Y y[2] = {{7}, {8}}; Rg<Y> r{y, y + 2}; for (Y &q : r) m = m * 10 + q.v; printf("%d %d %d %d %d %d %d %d\n", n, a << 5, b << 5, m, sum(x) + sum(r), both(a, b), use(nullptr), len(r, 0)); }
