struct P2 { int x, y; }; struct __attribute__((packed)) S { char c; int i; int j; int a[2]; P2 pr; int *p; }; struct N { char c; int i; int j; int a[2]; P2 pr; }; struct F1 { char c; int i __attribute__((packed)); int j; int *q; };
struct __attribute__((packed)) D : N { char z; int w; }; struct DN : S { int w; }; struct W { S s; N n; int k; }; struct __attribute__((packed)) W2 { char c; N n; }; union __attribute__((packed)) U { char c; int i; }; struct __attribute__((packed, aligned(4))) Q { int i; int j; };
S gs; N gn; int gi;
void b1(bool b) { if (b) { N s; int &r = s.i; } else { S s; s.i = 1; } }
void b2(bool b) { if (b) { S s; s.i = 1; } else { N s; int &r = s.i; } }
void b3(bool b) { if (b) { S s; int &r = s.i; } else { N s; s.i = 1; } }  // { dg-error "cannot bind packed field" }
void b4(S &s) { { N s; int &r = s.i; } }
void b5(N &s) { auto l = [](S s) { s.i = 1; }; int &r = s.i; }
void b6() { N gs; int &r = gs.i; }
void b7(F1 &f) { int &r = f.i; }  // { dg-error "cannot bind packed field" }
void b8(F1 &f) { int &r = f.j; int *&q = f.q; }
void b9(D &d) { int &r = d.w; }  // { dg-error "cannot bind packed field" }
void b10(D &d) { int &r = d.i; }
void b11(DN &d) { int &r = d.w; }
void b12(DN &d) { int &r = d.i; }  // { dg-error "cannot bind packed field" }
void b13(W &w) { int &r = w.k; S &s = w.s; N &n = w.n; }
void b14(W &w) { int &r = w.s.i; }  // { dg-error "cannot bind packed field" }
void b15(W2 &w) { int &r = w.n.i; }  // { dg-error "cannot bind packed field" }
void b16(W2 &w) { N &r = w.n; }  // { dg-error "cannot bind packed field" }
void b17(U &u) { int &r = u.i; }  // { dg-error "cannot bind packed field" }
void b18(Q &u) { int &r = u.i; }  // { dg-error "cannot bind packed field" }
struct B { int v; }; struct R1 : B { int &r; }; struct R2 { P2 p; int &r; }; struct R3 { int k; int &r; }; struct R4 { const int &r; }; struct R5 { int &r; int &q; }; struct K { int &r; K(int v) : r(gi) {} }; struct K2 { int &r = gi; int v; }; struct R6 { static int st; int &r; int v; };
void b19(S &s) { R1 x{s.i, gi}; }
void b20(S &s) { R2 x{s.i, 2, gi}; }
void b21(S &s) { R3 x{s.i, gi}; }
void b22(S &s) { R4 x{s.i}; }
void b23(S &s) { R5 x{gi, s.i}; }  // { dg-error "cannot bind packed field" }
void b24(S &s) { K x{s.i}; }
void b25(S &s) { K x = {s.i}; }
void b26(S &s) { K2 x{gi, s.i}; }
void b27(S &s) { R3 x{.k = s.i, .r = gi}; }
void b28(S &s) { R3 x = {.k = 1, .r = s.i}; }  // { dg-error "cannot bind packed field" }
void b29(S &s) { R6 x{gi, s.i}; }
void b30(S &s) { R3 x(s.i, gi); }
void b31(S &s) { R4 x[2] = {{s.i}, {s.i}}; }
void b32(S &s) { R5 x[1] = {{gi, s.i}}; }  // { dg-error "cannot bind packed field" }
void b33(S &s) { R5 x = R5{gi, s.i}; }  // { dg-error "cannot bind packed field" }
void b34(S &s) { new R5{gi, s.i}; }  // { dg-error "cannot bind packed field" }
template <class T> void b35(S &s) { T &r = s.i; }
template <class T> void b36(T &s) { int &r = s.i; } void b36i() { b36(gn); }
template <class T> struct TB { T &r; TB(S &s) : r(s.i) {} }; TB<const int> *b37;
template <class T> struct __attribute__((packed)) TP { char c; T v; int w; };
void b38(TP<int> &t) { int &r = t.v; }  // { dg-error "cannot bind packed field" }
void b39(TP<char> &t) { char &r = t.v; }
void b40(TP<char> &t) { int &r = t.w; }  // { dg-error "cannot bind packed field" }
template <class T> void b41(TP<T> &t) { T &r = t.v; } void b41i(TP<char> &t) { b41(t); }
template <class T> void b42(TP<T> &t) { T &r = t.v; } void b42i(TP<int> &t) { b42(t); }  // { dg-error "cannot bind packed field" }
void b43(S &s) { if constexpr (false) { int &r = s.i; } }  // { dg-error "cannot bind packed field" }
template <class T> void b44(T &s) { if constexpr (sizeof(T) == 1) { int &r = s.i; } } void b44i() { b44(gs); }
void b45(int x = gs.i, const int &y = gs.i); void b45i() { b45(); }
void b46(int &x = gn.i, char &y = gs.c); void b46i() { b46(); }
struct H1 { S s; const int &r = s.i; int q = s.i; char &c = s.c; };
struct H3 { N s; int &r = s.i; };
struct H4 { int &r; H4(S &s, N &n) : r(n.i) { gi = s.i; } H4(S &s) : r(s.a[0]) {} H4(S &s, int) : r(*s.p) {} };  // { dg-error "cannot bind packed field" }
struct H5 { const int &r; int v; H5(S &s) : r(s.i), v(s.i) {} };
struct H6 { int i; int &r; H6(S &gs) : i(gs.i), r(i) {} };
struct __attribute__((packed)) H7 { int i; void f() { int &r = i; } };  // { dg-error "cannot bind packed field" }
struct __attribute__((packed)) H8 { int i; void f(int i) { int &r = i; } void g() { int i; int &r = i; } };
struct __attribute__((packed)) H9 { int i; void f() { [this] { int &r = i; }(); } void g() { int &r = this->i; } };  // { dg-error "cannot bind packed field" }
struct __attribute__((packed)) Ha { int i; struct I { int i; void f() { int &r = i; } }; };
int &c1(S &s) { static int z; z = s.i; return z; }
int &c2(S &s) { return s.i = 3; }
int &c3(S &s) { return ++s.i; }  // { dg-error "cannot bind packed field" }
void c4(S &s) { int &r = (gi, s.i); }  // { dg-error "cannot bind packed field" }
void c5(S &s) { int &r = (s.i += 1); }
void c6(S &s) { int &r = s.*(&S::i); }
void c7(S &s) { int x[] = {s.i, s.j}; int y{s.i}; P2 z{s.i, s.j}; }
void c8(S &s) { decltype(s.i) a = 1; decltype((s.i)) b = gi; }
void c9(S &s) { int &r = *&s.i; }
void ca(S &s) { S &t = s; S &&u = S(); const S &v = s; int &&q = S().i; }
template <class T> concept tk = requires(T t, void (*f)(int &)) { f(t.i); }; bool cb = tk<N>;
void cc(S &s) { switch (int &r = gn.i; r) { case 1: ; } if (int &r = gn.i) ; while (const int &r = s.i) ; }
void cd(S &s) { int i = s.i; { int &r = i; } S t = s; auto &u = t; }
void ce(S &s) { const int &&r = s.i + 1; const int &&q = static_cast<const int &&>(gn.i); }
void cf(S &s, int &r = gn.i) { r = s.i; } void cfi(S &s) { cf(s); }
// cpp-packed-ref-1224: main's r2.C (the queue's 6ae1a43b83), each line g++ 15.2 refuses marked with its words (from-main-b); clang++ 23
// refuses none, its packed fields bound directly
