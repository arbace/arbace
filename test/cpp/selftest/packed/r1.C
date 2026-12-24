struct P2 { int x, y; }; struct C1 { char x; }; struct PI { int v; } __attribute__((packed)); struct CC { char a; bool b; }; enum class E8 : unsigned char { a }; enum E4 { e4 }; typedef const int ci; typedef int in; typedef char c8;
struct __attribute__((packed)) S { char c; int i; int j; int a[2]; P2 pr; C1 c1; PI pi; CC cc; E8 e8; E4 e4; int *p; int bf : 5; char ca[3]; bool b; short s; double d; in t; c8 c8v; const int k = 3; int &rr; unsigned char uc; int m[2][2]; S(int &z); int &own(); int own2(); const int &own3() const; };
struct N { char c; int i; int j; int a[2]; P2 pr; };
S &gs = *(S *)nullptr; N gn; int gi;
void take(int &); void takec(const int &); void takel(long &&); void taker(int &&); template <class T> void tk(T &); template <class T> void tkc(const T &); template <class T> void tkr(T &&);
void a1(S &s) { char &r = s.c; }
void a2(S &s) { C1 &r = s.c1; }
void a3(S &s) { PI &r = s.pi; }
void a4(S &s) { CC &r = s.cc; }
void a5(S &s) { E8 &r = s.e8; }
void a6(S &s) { E4 &r = s.e4; }  // { dg-error "cannot bind packed field" }
void a7(S &s) { char (&r)[3] = s.ca; }
void a8(S &s) { bool &r = s.b; }
void a9(S &s) { c8 &r = s.c8v; }
void a10(S &s) { in &r = s.t; }  // { dg-error "cannot bind packed field" }
void a11(S &s) { unsigned char &r = s.uc; }
void a12(S &s) { const int &r = s.k; }
void a13(S &s) { int &r = s.rr; }
void a14(S &s) { int &r = *s.p; }
void a15(S &s) { int *&r = s.p; }  // { dg-error "cannot bind packed field" }
void a16(S &s) { int *const &r = s.p; }
void a17(S &s) { const long &r = s.i; }
void a18(S &s) { long &&r = s.i; }
void a19(S &s) { double &&r = s.i; }
void a20(S &s) { int &&r = s.s; }
void a21(S &s) { int &&r = +s.i; }
void a22(S &s) { auto &&r = s.i + 1; }
void a23(S &s) { int &&r = int(s.i); }
void a24(S &s) { int const &r = s.i; }
void a25(S &s) { auto const &r = s.i; }
void a26(S &s) { ci &r = s.i; }
void a27(S &s) { const auto &r = s.i; }
void a28(S &s) { P2 const &r = s.pr; }
void a29(S &s) { const int (&r)[2] = s.a; }
void a30(S &s) { int const (&r)[2] = s.a; }
void a31(S &s) { int &r = s.pr.x; }  // { dg-error "cannot bind packed field" }
void a32(S &s) { int &r = s.a[0]; }  // { dg-error "cannot bind packed field" }
void a33(S &s) { int &r = s.pi.v; }  // { dg-error "cannot bind packed field" }
void a34(S *s) { int &r = s->i; }  // { dg-error "cannot bind packed field" }
void a35(S *s) { int &r = (*s).i; }  // { dg-error "cannot bind packed field" }
void a36(S s) { auto r = s.i; }
void a37(S &s) { const int &r = s.bf; }
void a38(S &s) { int (&r)[2] = s.m[0]; }  // { dg-error "cannot bind packed field" }
void a39(S &s) { int &r = s.m[0][0]; }  // { dg-error "cannot bind packed field" }
void a40(bool b, S &s, N &n) { int &r = b ? n.i : s.i; }  // { dg-error "cannot bind packed field" }
void a41(bool b, S &s, N &n) { const int &r = b ? n.i : s.i; }
void a42(bool b, S &s) { int r = b ? s.j : s.i; }
void a43(S &s) { int x = static_cast<const int &>(s.i); }
void a44(S &s) { int x = static_cast<int &>(s.i); }  // { dg-error "cannot bind packed field" }
void a45(S &s) { int &&r = static_cast<int &&>(s.i); }
void a46(S &s) { const int &r = static_cast<const int &>(s.i); }
void a47(S &s) { int &r = (int &)s.i; }
void a48(S &s) { int &r = reinterpret_cast<int &>(s.i); }
void a49(S &s) { volatile int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a50(S &s) { const volatile int &r = s.i; }  // { dg-error "cannot bind packed field" }
int a51(S &s) { return s.i; }
const int &a52(S &s) { return s.i; }
int const &a53(S &s) { return s.i; }
auto a54(S &s) -> int & { return s.i; }  // { dg-error "cannot bind packed field" }
auto &a55(S &s) { return s.i; }  // { dg-error "cannot bind packed field" }
decltype(auto) a56(S &s) { return s.i; }
auto a57(S &s) { return (s.i); }
auto &&a58(S &s) { return s.i; }  // { dg-error "cannot bind packed field" }
int &a59(N &n, S &s) { auto l = [&] { return s.i; }; return n.i; }
int &a60(N &n, S &s) { struct L { static int f(S &s) { return s.i; } }; return n.i; }
int &a61(N &n, S &s) { auto l = [&]() -> int & { return s.i; }; return n.i; }  // { dg-error "cannot bind packed field" }
int a62(N &n, S &s) { auto l = [&]() -> int & { return s.i; }; return n.i; }  // { dg-error "cannot bind packed field" }
int &a63(S &s) { return s.p[0]; }
int &a64(S &s) { return s.rr; }
char &a65(S &s) { return s.c; }
void a66(S &s) { for (int x : s.a) ; }  // { dg-error "cannot bind packed field" }
void a67(S &s) { for (char &x : s.ca) ; }
void a68(S &s) { for (const auto &x : s.a) ; }  // { dg-error "cannot bind packed field" }
void a69(N &s) { for (int &x : s.a) ; }
void a70(S &s) { for (auto &x : s.m) ; }  // { dg-error "cannot bind packed field" }
void a71(S &s) { auto l = [r = s.i] {}; }
void a72(S &s) { auto l = [=, &r = s.c] {}; }
void a73(S &s) { int q = 1; auto l = [&q, r = s.i] {}; }
void a74(S &s) { int q = 1; auto l = [&, &r = s.i, q] {}; }  // { dg-error "cannot bind packed field" }
void a75(S &s) { int q = 1; auto l = [r = q & s.i] {}; }
void a76(S &s) { auto [x, y] = s.pr; }
void a77(S &s) { const auto &[x, y] = s.pr; }
void a78(S &s) { auto &&[x, y] = s.pr; }  // { dg-error "cannot bind packed field" }
void a79(S &s) { auto &[x] = s.c1; }
void a80(S &s) { take(s.i); }  // { dg-error "cannot bind packed field" }
void a81(S &s) { takec(s.i); takel(s.i); }
void a82(S &s) { taker(+s.i); taker(s.s); }
void a83(S &s) { tk(s.i); }  // { dg-error "cannot bind packed field" }
void a84(S &s) { tkc(s.i); }
void a85(S &s) { tkr(s.i); }  // { dg-error "cannot bind packed field" }
void a86(S &s) { tk(s.c); tkr(s.c); }
void a87(S &s) { using cr = const int &; cr r = s.i; }
void a88(S &s) { using cr = int &; cr r = s.i; }  // { dg-error "cannot bind packed field" }
void a89(S &s) { auto *r = &s.i; int *&&q = &s.i; }
int S::own2() { int q = i; return i; }
int &S::own() { return i; }  // { dg-error "cannot bind packed field" }
const int &S::own3() const { return i; }
void S_f(S &s) { extern int &zz; int &r = zz; }
// cpp-packed-ref-1224: main's r1.C (the queue's 6ae1a43b83), each line g++ 15.2 refuses marked with its words (from-main-b); clang++ 23
// refuses none, its packed fields bound directly
