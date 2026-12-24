// cpp-list-elision-1224: the name of a class or an enumeration local to a closure's body, and of the second of one name in a function (Itanium
// §5.1.6: Z <operator()> E, the discriminator). `struct Z` of two closures, or of two blocks, had one name and the linker kept one's functions;
// two instances of a template by them, one symbol twice.
extern "C" int printf(const char *, ...);
namespace closures {
struct Z { int g() { return 9; } static int s; }; int Z::s = 5;
auto a = [] { struct Z { int g() { return 1; } }; return Z().g(); }; auto b = [] { struct Z { int g() { return 2; } }; return Z().g(); };
int c = [] { struct Z { int g() { return 3; } }; return Z().g(); }();
struct M { int x = [] { struct Q { int g() { return 4; } }; return Q().g(); }(); int y = [] { struct Q { int g() { return 5; } }; return Q().g(); }(); struct Q { int g() { return 6; } }; };
inline void run() { M m; auto d = [] { struct Q { int g() { return 7; } }; return Q().g(); }; auto e = [] { struct Q { int g() { return 8; } }; return Q().g(); }; printf("%d %d %d %d %d %d %d %d %d\n", a(), b(), c, m.x, m.y, M::Q().g(), Z().g(), d(), e()); }
}
template <class T> int sz(T) { static int k = 0; return ++k * 100 + sizeof(T); } template <class T> struct Box { static int n; int g() { return ++n; } }; template <class T> int Box<T>::n = 0;
inline int blocks(int w) { int r = 0; { struct Q { int g() { return 1; } }; r += Q().g(); } { struct Q { int g() { return 2; } }; r += Q().g() * 10; } if (w) { struct Q { char c[3]; int g() { return 3; } }; r += Q().g() * 100 + sz(Q()) * 1000; } { struct Q { char c[3]; }; r += sz(Q()) * 7; } return r; }
auto g1 = [](auto x) { struct Z { decltype(x) v; int g() { return v + 1; } static int s() { return sizeof(Z); } }; return Z{x}.g() * 100 + Z::s(); }; auto g2 = [](auto x) { struct Z { decltype(x) v; int g() { return v + 2; } static int s() { return sizeof(Z) + 50; } }; return Z{x}.g() * 100 + Z::s(); };
auto s1 = [] { static int k = 10; return ++k; }; auto s2 = [] { static int k = 20; return ++k; };
auto t1 = [] { struct T { int i; }; return sz(T()) + Box<T>().g(); }; auto t2 = [] { struct T { int i; }; return sz(T()) * 10 + Box<T>().g(); };
auto e1 = [] { enum E { A = 1 }; return sz(A); }; auto e2 = [] { enum E { A = 2 }; return sz(A) + A; };
auto n1 = [] { return [] { struct Z { int g() { return 1; } }; return Z().g(); }() * 10 + [] { struct Z { int g() { return 2; } }; return Z().g(); }(); };
auto v1 = [] { struct V { virtual int g() { return 1; } virtual ~V() {} }; struct W : V { int g() override { return 5; } }; V *p = new W; int r = p->g(); delete p; return r; }; auto v2 = [] { struct V { virtual int g() { return 2; } virtual ~V() {} }; struct W : V { int g() override { return 6; } }; V *p = new W; int r = p->g(); delete p; return r; };
struct F { template <class T> auto k(T t) { return [t] { struct Z { int g() { return sizeof(T); } }; return Z().g(); }(); } int u() { return [this] { struct Z { int g() { return 9; } }; return Z().g() + m; }(); } int m = 1; };
class Pv { int p = 4; friend int fr(Pv); }; int fr(Pv q) { struct L { static int k(Pv q) { return q.p; } }; return L::k(q); }
inline int many() { int r = 0; { struct Q { int g() { return 0; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 1; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 2; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 3; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 4; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 5; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 6; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 7; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 8; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 9; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 10; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 11; } }; r = r * 3 % 1000 + Q().g(); } { struct Q { int g() { return 12; } }; r = r * 3 % 1000 + Q().g(); } return r; }
int main() { closures::run(); printf("%d\n", many()); printf("%d\n", blocks(1)); printf("%d\n", blocks(0)); printf("%d %d %d %d\n", g1(1), g1('a'), g2(1), g2('a')); s1(); printf("%d %d\n", s1(), s2()); printf("%d\n", t1()); printf("%d\n", t2()); printf("%d\n", e1()); printf("%d\n", e2()); printf("%d\n", n1()); printf("%d %d\n", v1(), v2()); printf("%d %d %d %d\n", F().k(1), F().k('c'), F().u(), fr(Pv())); }
