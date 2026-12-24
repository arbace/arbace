struct P2 { int x, y; }; struct PI { int v; } __attribute__((packed)); struct A1 { char x[4]; }; struct Bs { int b1; char b2; }; struct Mt { int v; int get() const { return v; } void set(int x) { v = x; } int &ref() { return v; } }; struct Op { int v; Op &operator=(int x) { v = x; return *this; } Op operator+(const Op &o) const { return Op{v + o.v}; } friend bool operator==(const Op &, const Op &) = default; explicit operator bool() const { return v; } operator int() const { return v; } };
struct NT { int v; NT(); NT(const NT &); ~NT(); }; struct NC { int v; NC(int); }; struct Mv { int v; Mv(Mv &&); }; union Un { int i; float f; }; typedef int al1 __attribute__((aligned(1))); typedef int i8a __attribute__((aligned(8)));
struct __attribute__((packed)) S { char c; int i; int j; int a[2]; P2 pr; PI pi; Mt mt; Op op; Un un; int (*fp)(int); int S::*mp; A1 a1; al1 ali; long double ld; wchar_t wc; char16_t c16; char8_t c8; Bs bs; const char *str; P2 apr[2]; volatile int vi; const int ci = 1; mutable int mu; decltype(nullptr) *np; _Complex double cd; static int st; int ab[2][3]; struct { int an; }; union { int u1; short u2; }; enum E { e1 } en; float f; bool b; };
struct Fn { char c; NT nt __attribute__((packed)); }; struct Fn2 { char c; NC nc __attribute__((packed)); Mv mv __attribute__((packed)); P2 p __attribute__((packed)); int arr[2] __attribute__((packed)); char ch __attribute__((packed)); int bf : 7 __attribute__((packed)); int al __attribute__((packed, aligned(4))); int al8 __attribute__((packed, aligned(8))); int a2 __attribute__((aligned(4), packed)); };
struct __attribute__((packed)) PNT { char c; NT nt; int i; }; struct __attribute__((packed)) PNC { char c; NC nc; int i; }; struct __attribute__((packed)) PV { char c; int i; virtual void f(); }; struct __attribute__((packed)) PD : P2 { char c; int i; }; struct __attribute__((packed)) PDS : S { int di; }; struct NPD : PD { int ni; };
#pragma pack(push, 1)
struct PP { char c; int i; P2 p; int a[2]; }; struct __attribute__((packed)) PPP { char c; int i; };
#pragma pack(pop)
struct [[gnu::packed]] GP { char c; int i; }; struct GM { char c; [[gnu::packed]] int i; int j [[gnu::packed]]; }; struct __attribute__((__packed__)) GQ { char c; int i; }; struct alignas(4) __attribute__((packed)) AP { int i; int j; }; struct __attribute__((packed)) AM { alignas(4) int i; alignas(8) int j; char c; int k; };
void take(int &); void takec(const int &); void taker(int &&); void ov(int &) ; void ov(const int &); void ov2(int &); void ov2(long); template <class T> void tk(T &); template <class T> void tkc(const T &); template <class T> void tkr(T &&); void ell(...); template <class... T> void pk(T &&...); template <class... T> void pkc(const T &...); template <class T> T val(T); template <class T, int N> void ta(T (&)[N]); template <class T, int N> void tac(const T (&)[N]); void tp(int *); void ts(P2 &); void tcs(const P2 &); void tsv(P2); void tnt(const NT &); void tntv(NT);
void a1(S &s) { s.mt.set(3); }
int a2(S &s) { return s.mt.get(); }
int a3(S &s) { return s.mt.ref(); }
void a4(S &s) { s.op = 3; }
void a5(S &s) { Op o = s.op + s.op; }
bool a6(S &s) { return s.op == s.op; }
bool a7(S &s) { return s.op ? 1 : 0; }
int a8(S &s) { return s.op; }
void a9(S &s) { s.op = s.op; }
void a10(S &s, Op &o) { o = s.op; }
void a11(S &s, Op &o) { s.op = o; }
void a12(S &s) { Op o = s.op; Op p(s.op); Op q{s.op}; Op r = {s.op}; }
void a13(S &s) { auto [x, y] = s.pr; }
void a14(S &s) { auto &[x, y] = s.pr; }  // { dg-error "cannot bind packed field" }
void a15(S &s) { const auto &[x, y] = s.pr; }
void a16(S &s) { auto [x, y] = s.a; }
void a17(S &s) { auto &[x, y] = s.a; }  // { dg-error "cannot bind packed field" }
void a18(S &s) { const auto &[x, y] = s.a; }
void a19(GP &s) { auto &[x, y] = s; }
void a20(GP &s) { auto &[x, y] = s; int &r = y; }  // { dg-error "cannot bind packed field" }
void a21(GP &s) { auto &[x, y] = s; const int &r = y; char &q = x; }
void a22(GP &s) { auto [x, y] = s; int &r = y; }  // { dg-error "cannot bind packed field" }
void a23(GP &s) { auto &&[x, y] = s; y = 3; int q = y; }
void a24(S &s) { auto l = [&] { s.i = 3; return s.i; }; l(); }
void a25(GP s) { auto l = [&] { int &r = s.i; }; }  // { dg-error "cannot bind packed field" }
void a26(GP s) { auto l = [s] { const int &r = s.i; }; }
void a27(GP s) { auto l = [=]() mutable { int &r = s.i; }; }  // { dg-error "cannot bind packed field" }
void a28(GP &s) { auto l = [&r = s.i] {}; }  // { dg-error "cannot bind packed field" }
void a29(GP &s) { auto l = [&r = s.c] {}; auto m = [r = s.i] {}; }
void a30(GP &s) { auto l = [&r = static_cast<const int &>(s.i)] {}; }
void a31(S &s) { auto l = [&r = s.pi] {}; }
void a32(S &s) { tk(s.pi); tkr(s.pi); tkc(s.pi); PI &p = s.pi; }
void a33(S &s) { tk(s.a1); tkr(s.a1); ta(s.a1.x); }
void a34(S &s) { ta(s.a); }  // { dg-error "cannot bind packed field" }
void a35(S &s) { tac(s.a); }
void a36(S &s) { ell(s.i, s.pr, s.a); }
void a37(S &s) { pk(s.c); }
void a38(S &s) { pk(s.i); }  // { dg-error "cannot bind packed field" }
void a39(S &s) { pkc(s.i, s.c, s.pr); }
void a40(S &s) { int x = val(s.i); int y = val<int>(s.i); }
void a41(S &s) { ov(s.i); }  // { dg-error "cannot bind packed field" }
void a42(S &s) { ov2(s.i); }  // { dg-error "cannot bind packed field" }
void a43(S &s) { ov(s.ci); ov2(s.ci); }
void a44(S &s) { ts(s.pr); }  // { dg-error "   54 :error :gnu-packed cannot bind packed field to 'P2&'" }
void a45(S &s) { tcs(s.pr); tsv(s.pr); }
void a46(S &s) { tp(s.a); tp(&s.i); tp(&s.a[1]); int *p = s.a; int (*q)[2] = &s.a; }
void a47(S &s) { int &r = *s.a; }
void a48(S &s) { int &r = *(s.a + 1); }
void a49(S &s) { int &r = 1[s.a]; }  // { dg-error "cannot bind packed field" }
void a50(S &s) { int &r = (&s.a[0])[1]; }
void a51(S &s) { int &r = s.un.i; }  // { dg-error "cannot bind packed field" }
void a52(S &s) { Un &r = s.un; }  // { dg-error "cannot bind packed field" }
void a53(S &s) { int (*&r)(int) = s.fp; }  // { dg-error "cannot bind packed field" }
void a54(S &s) { int (*const &r)(int) = s.fp; int (&f)(int) = *s.fp; }
void a55(S &s) { int S::*&r = s.mp; }  // { dg-error "cannot bind packed field" }
void a56(S &s) { int &r = s.ali; }
void a57(S &s) { al1 &r = s.ali; }
void a58(S &s) { al1 &r = s.i; }  // { dg-error "cannot bind packed field" }
void a59(S &s) { long double &r = s.ld; }  // { dg-error "cannot bind packed field" }
void a60(S &s) { wchar_t &r = s.wc; }  // { dg-error "cannot bind packed field" }
void a61(S &s) { char16_t &r = s.c16; }  // { dg-error "cannot bind packed field" }
void a62(S &s) { char8_t &r = s.c8; }
void a63(S &s) { Bs &r = s.bs; }  // { dg-error "cannot bind packed field" }
void a64(S &s) { char &r = s.bs.b2; }  // { dg-error "cannot bind packed field" }
void a65(S &s) { const char *&r = s.str; }  // { dg-error "cannot bind packed field" }
void a66(S &s) { const char &r = *s.str; const char &q = s.str[2]; }
void a67(S &s) { int &r = s.apr[1].y; }  // { dg-error "cannot bind packed field" }
void a68(S &s) { volatile int &r = s.vi; }  // { dg-error "cannot bind packed field" }
void a69(S &s) { const volatile int &r = s.vi; }  // { dg-error "cannot bind packed field" }
void a70(S &s) { const int &r = s.vi; }  // { dg-error "binding reference discards qualifiers" }
void a71(S &s) { int &r = s.ci; }  // { dg-error "binding reference discards qualifiers" }
void a72(const S &s) { int &r = s.mu; }  // { dg-error "cannot bind packed field" }
void a73(const S &s) { const int &r = s.mu; }
void a74(S &s) { int &r = s.st; }
void a75(S &s) { int &r = S::st; }
void a76(S &s) { int &r = s.ab[1][2]; }  // { dg-error "cannot bind packed field" }
void a77(S &s) { int (&r)[3] = s.ab[1]; }  // { dg-error "cannot bind packed field" }
void a78(S &s) { int &r = s.an; }  // { dg-error "cannot bind packed field" }
void a79(S &s) { int &r = s.u1; }  // { dg-error "cannot bind packed field" }
void a80(S &s) { short &r = s.u2; }  // { dg-error "cannot bind packed field" }
void a81(S &s) { S::E &r = s.en; }  // { dg-error "cannot bind packed field" }
void a82(S &s) { float &r = s.f; }  // { dg-error "cannot bind packed field" }
void a83(S &s) { bool &r = s.b; }
void a84(S &s) { const S::E &r = s.en; const float &q = s.f; const long double &l = s.ld; }
void a85(Fn &s) { NT &r = s.nt; }  // { dg-error "cannot bind packed field" }
void a86(Fn &s) { const NT &r = s.nt; }  // { dg-error "cannot bind packed field" }
void a87(Fn &s) { tnt(s.nt); }  // { dg-error "cannot bind packed field" }
void a88(Fn &s) { tntv(s.nt); }  // { dg-error "cannot bind packed field" }
void a89(Fn2 &s) { NC &r = s.nc; }  // { dg-error "cannot bind packed field" }
void a90(Fn2 &s) { const NC &r = s.nc; }
void a91(Fn2 &s) { Mv &r = s.mv; }  // { dg-error "cannot bind packed field" }
void a92(Fn2 &s) { const Mv &r = s.mv; }  // { dg-error "call to deleted function" }
void a93(Fn2 &s) { P2 &r = s.p; }  // { dg-error "cannot bind packed field" }
void a94(Fn2 &s) { int (&r)[2] = s.arr; }  // { dg-error "cannot bind packed field" }
void a95(Fn2 &s) { char &r = s.ch; }
void a96(Fn2 &s) { const int &r = s.bf; }
void a97(Fn2 &s) { int &r = s.bf; }  // { dg-error "cannot bind bit-field" }
void a98(Fn2 &s) { int &r = s.al; }  // { dg-error "cannot bind packed field" }
void a99(Fn2 &s) { int &r = s.al8; }  // { dg-error "cannot bind packed field" }
void a100(Fn2 &s) { int &r = s.a2; }  // { dg-error "cannot bind packed field" }
void a101(PNT &s) { NT &r = s.nt; }
void a102(PNT &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a103(PNC &s) { NC &r = s.nc; }
void a104(PNC &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a105(PV &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a106(PD &s) { int &r = s.x; }
void a107(PD &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a108(PD &s) { P2 &r = s; }
void a109(PDS &s) { int &r = s.di; }  // { dg-error "cannot bind packed field" }
void a110(PDS &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a111(PDS &s) { S &r = s; }
void a112(NPD &s) { int &r = s.ni; }
void a113(NPD &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a114(NPD &s) { int &r = s.x; }
void a115(PP &s) { int &r = s.i; P2 &p = s.p; int (&a)[2] = s.a; for (int &x : s.a) x = 1; }
void a116(PPP &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a117(GP &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a118(GM &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a119(GM &s) { int &r = s.j; }  // { dg-error "cannot bind packed field" }
void a120(GQ &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a121(AP &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a122(AM &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a123(AM &s) { int &r = s.j; }  // { dg-error "cannot bind packed field" }
void a124(AM &s) { int &r = s.k; }  // { dg-error "cannot bind packed field" }
void a125(S &s) { int &&r = (int &&)s.i; }
void a126(S &s) { int &&r = s.i; }  // { dg-error "cannot bind rvalue reference to an lvalue" }
void a127(GP &s) { int &&r = static_cast<GP &&>(s).i; }
void a128(GP &s) { const int &r = static_cast<GP &&>(s).i; }
void a129(GP &s) { taker(static_cast<GP &&>(s).i); taker(GP().i); }
void a130(GP &s) { auto &&r = static_cast<GP &&>(s).i; }
void a131(GP &s) { auto &&r = GP().i; }
void a132(GP &s) { tkr(GP().i); tkr(static_cast<GP &&>(s).i); }
void a133(GP &s) { volatile int &&r = GP().i; }
void a134(GP &s) { const int &&r = GP().i; }
void a135(S &s) { s.i++; ++s.i; s.i += 2; s.i = s.j = 3; int &r = s.i = 4; }
void a136(S &s) { int &r = --s.i; }  // { dg-error "cannot bind packed field" }
void a137(S &s) { const int &r = ++s.i; const int &q = s.i++; }
void a138(S &s) { int x = s.i, &r = x; }
void a139(S &s) { new (&s.i) int(3); }  // { dg-error "no matching function for call to operator new" }
void a140(S &s) { delete s.str; throw s.i; }
void a141(S &s) { throw s.pr; }
void a142(S &s) { switch (s.i) { case 1: ; } while (s.i) ; if (s.j) ; }
void a143(S &s) { static const int &r = s.i; thread_local const int &q = s.i; }
void a144(S &s) { P2 p = s.pr; P2 q{s.pr}; P2 r(s.pr); P2 arr[] = {s.pr, s.pr}; p = s.pr; s.pr = p; }
void a145(S &s) { __builtin_memcpy(&s.i, &s.j, 4); __atomic_load_n(&s.i, 0); }
void a146(S &s) { asm("" : "=r"(s.i)); asm("" : "+m"(s.i)); }
void a147(S &s) { typeof(s.i) x = 1; typeof((s.i)) y = 1; decltype((s.i)) z = s.i; }  // { dg-error "cannot bind packed field" }
void a148(S &s) { const int *const &r = &s.i; }
void a149(S &s) { int &r = true ? s.i : s.j; }  // { dg-error "cannot bind packed field" }
void a150(S &s, int k) { const int &r = k ? s.i : k; }
void a151(S &s, int k) { const int &r = k ? s.i : 3; int &&q = k ? s.i : 3; }
void a152(S &s) { int &r = (s.i); }  // { dg-error "cannot bind packed field" }
void a153(S &s) { int &r = ((s)).i; }  // { dg-error "cannot bind packed field" }
void a154(S *s) { int &r = (*(s + 1)).i; }  // { dg-error "cannot bind packed field" }
void a155(S (&s)[2]) { int &r = s[1].i; }  // { dg-error "cannot bind packed field" }
void a156(S (&s)[2]) { S &r = s[1]; for (S &q : s) q.i = 1; char &c = s[0].c; }
// cpp-packed-ref-1224: a99929's k1.C (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, gnu++20), marked from our run on the
// cures: the review found our lines g++'s on every line but its findings, which the cures turned (each one the base a8b8a376e8
// misses or adds is a finding's)
