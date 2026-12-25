// cpp-list-elision-1224: the number of a class local to a function among those of its name (Itanium §5.1.6): one unnamed that a typedef names, which had
// none in a second block, one declared before it is defined, which had counted twice; and the number of an unnamed one, among which a function's
// typedef'd ones count (Ut1_). Who asks for a private member in a closure's local class.
extern "C" int printf(const char *, ...);
inline int a1() { typedef struct { int g() { return 3; } } Tn; return Tn().g(); }
inline int a2() { typedef struct { int g() { return 3; } } Tn; int r = Tn().g(); { typedef struct { int g() { return 4; } } Tn; return r + Tn().g(); } }
inline int a3() { typedef struct { int g() { return 3; } } Ta; typedef struct { int g() { return 4; } } Tb; typedef struct { int g() { return 5; } } Tc; return Ta().g() + Tb().g() + Tc().g(); }
inline int a4() { struct Q { int g() { return 3; } }; typedef struct { int g() { return 4; } } Tb; { struct Q { int g() { return 3; } }; return Tb().g() + Q().g(); } }
inline int a5() { struct { int g() { return 3; } } x; typedef struct { int g() { return 4; } } Tb; struct { int g() { return 5; } } y; return x.g() + Tb().g() + y.g(); }
inline int a6() { typedef enum { E1 } En; typedef struct { int g() { return 4; } } Tb; return Tb().g() + E1; }
inline int a7() { union { int i; }; i = 0; typedef struct { int g() { return 4; } } Tb; return Tb().g() + i; }
inline int a8() { { typedef struct { int g() { return 4; } } Tb; i: return Tb().g(); } }
inline int b2() { typedef struct { int g() { return 3; } } Tn; int r = Tn().g(); { typedef struct { int g() { return 4; } } Tm; return r + Tm().g(); } } int ub = b2();
struct M { typedef struct { int g() { return 1; } } Ta; int k() { typedef struct { int g() { return 2; } } Tb; return Ta().g() + Tb().g(); } }; int um = M().k();
inline int a9() { struct F; struct F { int g() { return 6; } }; int r = F().g(); { struct F { int g() { return 7; } }; r = r * 10 + F().g(); } { enum E { A = 1 }; r = r * 10 + A; } enum E { B = 2 }; return r * 10 + B; }
void tn() { printf("%d %d %d %d %d %d %d %d %d %d\n", a1(), a3(), a4(), a5(), a6(), a7(), a8(), a9(), ub, um); }
inline int u5f() { struct { int g() { return 3; } } x; typedef struct { int g() { return 4; } } Tb; struct { int g() { return 5; } } y; return x.g() + Tb().g() + y.g(); } int u5 = u5f();
inline int u6f() { typedef struct { int g() { return 4; } } Tb; struct { int g() { return 5; } } y; { struct { int g() { return 6; } } z; return Tb().g() + y.g() * z.g(); } } int u6 = u6f();
inline int u7f() { enum { A = 1 }; struct { int g() { return 5; } } y; typedef enum { C } D; union { int j; }; j = 0; struct { int g() { return 6; } } z; return y.g() * z.g(); } int u7 = u7f();
struct Mu { struct { int g() { return 1; } } a; typedef struct { int g() { return 2; } } T; struct { int g() { return 3; } } b; }; int u8 = Mu().a.g() + Mu().b.g() + Mu::T().g();
template <class T> concept CM = requires(T t) { t.m; };
class P { int m = 3; friend int fr(P); template <class T> friend int ft(T); public: int in() { return [this] { struct L { static int k(P q) { return q.m; } }; return L::k(*this); }(); }
  template <class T> int t() { return [] { struct L { static int k() { return requires(T t) { t.m; }; } }; return L::k(); }(); } int x = 1; };
int fr(P p) { return [](P q) { struct L { static int k(P q) { return q.m; } }; return L::k(q); }(p); }
template <class T> int ft(T) { return [] { struct L { static int k() { return requires(T t) { t.m; }; } }; return L::k(); }(); }
template <class T> int no(T) { return [] { struct L { static int k() { return requires(T t) { t.m; }; } }; return L::k(); }(); }
template <class T> int n2(T) { return [] { return (int)requires(T t) { t.m; }; }(); } template <class T> int n3(T) { return [] { return [] { struct L { struct N { static int k() { return requires(T t) { t.m; }; } }; }; return L::N::k(); }(); }(); }
auto g = [](auto a) { struct L { static int k() { return requires(decltype(a) t) { t.m; }; } }; return L::k(); };
void acl() { P p; printf("%d %d %d %d\n", p.in(), p.t<P>(), p.x, fr(p)); printf("%d %d %d %d %d\n", ft(p), no(p), n2(p), n3(p), g(p)); }
int main() { tn(); acl(); printf("%d %d %d %d\n", u5, u6, u7, u8); }
