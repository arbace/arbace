struct P2 { int x, y; }; struct __attribute__((packed)) S { char c; int i; int j; int a[2]; int m[2][3]; P2 pr; P2 ap[2]; char ca[4]; char cm[2][2]; bool b; int *p; const int ci = 1; volatile int vi; }; struct N { char c; int i; int a[2]; P2 pr; }; struct __attribute__((packed)) E2 { int v; }; struct __attribute__((packed)) H { char c; E2 e; E2 ea[2]; };
struct __attribute__((packed)) Bp { char c; int i; }; struct Dp : Bp { }; struct Mb { char c; Bp b __attribute__((packed)); P2 p __attribute__((packed)); }; struct Dn : P2 { int q; }; struct __attribute__((packed)) Md { char c; Dn d; }; struct Al { int i __attribute__((packed, aligned(4))); int j __attribute__((packed, aligned(8))); };
namespace std { typedef decltype(sizeof 0) size_t; template <class E> struct initializer_list { const E *b; size_t n; constexpr const E *begin() const { return b; } constexpr const E *end() const { return b + n; } }; template <class T> struct rr { using type = T; }; template <class T> struct rr<T &> { using type = T; }; template <class T> constexpr typename rr<T>::type &&move(T &&t) noexcept { return static_cast<typename rr<T>::type &&>(t); } template <class T> constexpr const T &max(const T &a, const T &b) { return a < b ? b : a; } template <class T> constexpr void swap(T &a, T &b) { T t = a; a = b; b = t; } }
void il(std::initializer_list<int>); void take(int &); void takec(const int &); template <class T> void fw(T &&t); template <class T> void two(const T &, const T &); template <class T> concept Ref = requires(T &t) { take(t.i); }; template <class T> concept CRef = requires(T &t) { takec(t.i); }; struct Ov { int f(int &); long f(const int &); int g(int &&); long g(const int &); }; struct Cx { Cx(int &); }; struct Cy { Cy(const int &); }; struct Cz { template <class T> Cz(T &&); };
void a1(S &s) { il({s.i, s.j}); }
void a2(S &s) { std::swap(s.i, s.j); }  // { dg-error "cannot bind packed field" }
void a3(S &s) { int x = std::max(s.i, s.j); }
void a4(S &s) { std::move(s.i); }  // { dg-error "cannot bind packed field" }
void a5(S &s) { int x = std::move(s).i; }
void a6(S &s) { fw(s.i); }  // { dg-error "cannot bind packed field" }
void a7(S &s) { fw(+s.i); fw(s.c); fw(s.ca); }
void a8(S &s) { two(s.i, 3); }
static_assert(Ref<N>); static_assert(!Ref<const N>); static_assert(CRef<S>); static_assert(CRef<const S>);
void a10(S &s) { Ov o; o.f(s.i); }  // { dg-error "cannot bind packed field" }
void a11(S &s) { Ov o; o.g(s.i); }
void a12(S &s) { static_assert(sizeof(Ov().g(s.i)) == 8); }
void a13(S &s) { Cx c(s.i); }  // { dg-error "cannot bind packed field" }
void a14(S &s) { Cx c = s.i; }  // { dg-error "cannot bind packed field" }
void a15(S &s) { Cy c(s.i); Cy d = s.i; Cy e{s.i}; }
void a16(S &s) { Cz c(s.i); }  // { dg-error "cannot bind packed field" }
void a17(S &s) { for (int &x : s.a) ; }  // { dg-error "cannot bind packed field" }
void a18(S &s) { for (auto &x : s.m[1]) ; }  // { dg-error "cannot bind packed field" }
void a19(S &s) { for (P2 &x : s.ap) ; }  // { dg-error "cannot bind packed field" }
void a20(S &s) { for (char x : s.ca) ; for (auto &x : s.cm) ; }
void a21(H &s) { for (E2 &x : s.ea) x.v = 1; }
void a22(H &s) { E2 &r = s.e; E2 (&q)[2] = s.ea; }
void a23(H &s) { int &r = s.e.v; }  // { dg-error "cannot bind packed field" }
void a24(H &s) { int &r = s.ea[1].v; }  // { dg-error "cannot bind packed field" }
void a25(H &s) { E2 &r = s.ea[1]; const E2 &q = s.ea[0]; auto &t = s.ea[0]; }
void a26(Dp &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a27(Dp &s) { Bp &r = s; char &q = s.c; }
void a28(Mb &s) { Bp &r = s.b; }
void a29(Mb &s) { int &r = s.b.i; }  // { dg-error "cannot bind packed field" }
void a30(Mb &s) { int &r = s.p.x; }  // { dg-error "cannot bind packed field" }
void a31(Mb &s) { char &r = s.b.c; }
void a32(Md &s) { P2 &r = s.d; }
void a33(Md &s) { const P2 &r = s.d; }
void a34(Md &s) { int &r = s.d.x; }
void a35(Md &s) { Dn &r = s.d; }
void a36(Al &s) { int &r = s.i; }  // { dg-error "cannot bind packed field" }
void a37(Al &s) { int &r = s.j; }  // { dg-error "cannot bind packed field" }
void a38(Al &s) { const int &r = s.i; int &&q = static_cast<int &&>(s.j); }
void a41(S &s) { int &r = *(&s.i); int &q = *&*&s.i; }
void a42(S &s) { int &r = s.a[0] = 1; }
void a43(S &s) { P2 &r = s.pr = P2{}; }
void a44(S &s) { P2 &r = s.ap[1]; }  // { dg-error "cannot bind packed field" }
void a45(S &s) { P2 &r = *s.ap; }
void a46(S &s) { P2 &r = *(s.ap + 1); }
void a47(S &s) { int &r = s.ap->x; }
void a48(S &s) { int &r = (s.ap + 1)->x; }
void a49(S &s) { int &r = (*s.ap).x; }
void a50(S &s) { int &r = *s.m[1]; }
void a51(S &s) { int &r = (*s.m)[1]; }
void a52(S &s) { int &r = *(*(s.m + 1) + 1); }
void a53(S &s) { int (&r)[3] = *s.m; }
void a54(S &s, int k) { int &r = s.m[k][k]; }  // { dg-error "cannot bind packed field" }
void a55(S &s, int k) { int &r = (k ? s : s).i; }  // { dg-error "cannot bind packed field" }
void a56(S &s, int k) { int &r = (k, s).i; }  // { dg-error "cannot bind packed field" }
void a57(S &s) { int &r = s.*&S::i; }
void a58(S &s) { int &r = static_cast<S &>(s).i; }  // { dg-error "cannot bind packed field" }
void a59(S &s) { int &r = ((S &)s).i; }  // { dg-error "cannot bind packed field" }
void a62(const Al &s) { const int &r = s.i; const int &q = s.j; }
void a63(const Al &s) { int &r = s.i; }  // { dg-error "binding reference discards qualifiers" }
void a65(S &s) { auto p = &S::i; int &r = s.*p; int &q = (&s)->*p; }
void a66(S &s) { typedef int T[2]; T &r = s.a; }  // { dg-error "cannot bind packed field" }
void a67(S &s) { extern void g(int &); g(s.i); }  // { dg-error "cannot bind packed field" }
void a68(S &s) { void (*f)(int &) = take; f(s.i); }  // { dg-error "cannot bind packed field" }
void a69(S &s) { void (*f)(const int &) = takec; f(s.i); }
void a70(S &s) { [](int &r) {}(s.i); }  // { dg-error "cannot bind packed field" }
void a71(S &s) { [](const int &r) {}(s.i); [](int r) {}(s.i); }
void a72(S &s) { [](auto &r) {}(s.i); }  // { dg-error "cannot bind packed field" }
void a73(S &s) { [](const auto &r) {}(s.i); [](auto r) {}(s.i); [](auto &r) {}(s.c); }
struct Mi { int &r; Mi(S &s) : r(s.i) {} };  // { dg-error "cannot bind packed field" }
struct Mj { const int &r; int &&q; Mj(N &s) : r(s.i), q(static_cast<int &&>(s.i)) {} };
struct Mk { N s; int &r = s.i; };
struct Ml { Al s; int &r = s.i; Ml() {} };  // { dg-error "cannot bind packed field" }
struct Mm : Bp { int &f() { return i; } const int &g() { return i; } char &h() { return c; } };  // { dg-error "cannot bind packed field" }
template <class T> struct Mn : T { int &f() { return this->i; } }; template struct Mn<N>;
template <class T> struct Mo : T { int &f() { return this->i; } }; template struct Mo<Bp>;  // { dg-error "cannot bind packed field" }
template <class T> auto to(T &t) -> decltype(take(t.i)) { take(t.i); } void to(...); void a80(N &n) { to(n); }
template <class T> void tr(T &t) { auto &r = t.i; } void a81(N &n) { tr(n); }
template <class T> void ts(T &t) { auto &r = t.i; } void a82(S &n) { ts(n); }  // { dg-error "cannot bind packed field" }
template <class T> void tt(T &t) { const auto &r = t.i; for (auto x : t.ca) ; auto [a, b] = t.pr; } void a83(S &n) { tt(n); }
template <class T> void tu(T &t) { for (auto x : t.a) ; } void a84(N &n) { tu(n); }
template <class T> void tv(T &t) { for (auto x : t.a) ; } void a85(S &n) { tv(n); }  // { dg-error "cannot bind packed field" }
void a87(S &s) { const int &r{s.i}; const int &q = {s.i}; const int &t(s.i); }
void a88(S &s) { int &r{s.i}; }  // { dg-error "cannot bind packed field" }
void a89(S &s) { int &r = {s.i}; }  // { dg-error "cannot bind packed field" }
void a90(S &s) { int *const &r = s.p; int &q = s.p[1]; int &t = *s.p; }
void a91(S &s) { if (auto &r = s.i; r) ; }  // { dg-error "cannot bind packed field" }
void a92(S &s) { if (const auto &r = s.i; r) ; if (auto &r = s.b) ; }
void a93(S &s) { throw static_cast<const int &>(s.i); }
int &a94(S &s) { return *&s.i; }
const int &a95(S &s, int k) { return k ? s.i : s.j; }
int &a96(S &s, int k) { return k ? s.i : s.j; }  // { dg-error "cannot bind packed field" }
void a97(S &s) { const volatile int &r = s.vi; }  // { dg-error "cannot bind packed field" }
void a98(S &s) { const int &r = s.vi; }  // { dg-error "binding reference discards qualifiers" }
void a99(S &s) { int &r = s.ci; }  // { dg-error "binding reference discards qualifiers" }
void a100(S &s) { int &&r = s.ci; }  // { dg-error "cannot bind rvalue reference to an lvalue" }
void a101(S &s) { int &&r = static_cast<int &&>(s.ci); }  // { dg-error "binding reference discards qualifiers" }
void a102(S &s) { volatile int &r = s.vi; }  // { dg-error "cannot bind packed field" }
void a103(S &s) { int &r = static_cast<int &>(s.vi); }  // { dg-error "binding reference discards qualifiers" }
void a104(S &s) { const int &r = static_cast<const int &>(s.vi); }  // { dg-error "binding reference discards qualifiers" }
void a105(S &s) { const long &r = static_cast<const long &>(s.i); long &&q = static_cast<long &&>(s.i); }
void a106(S &s) { const volatile int &r = static_cast<const volatile int &>(s.i); }  // { dg-error "cannot bind packed field" }
void a107(Mb &s) { const P2 &r = static_cast<const P2 &>(s.p); }
void a108(Md &s) { const P2 &r = static_cast<const P2 &>(s.d); }
void a109(Md &s) { P2 &r = static_cast<P2 &>(s.d); }
void a110(H &s) { E2 &r = static_cast<E2 &>(s.e); }
void a111(Md &s) { auto l = [&r = s.d] {}; }
void a113(S &s) { const int &&r = static_cast<const int &&>(s.i); const int &&q = std::move(s).i; }
void a114(S &s) { decltype(auto) r = (s.i); }  // { dg-error "cannot bind packed field" }
void a115(S &s) { decltype(auto) r = (s.c); decltype(auto) q = s.i; }
void a116(S &s) { using T = int; s.i.~T(); }
void a117(S &s) { __builtin_addressof(s.i); }
void a119(S &s) { int y = (sizeof(take(s.i), 1)); }  // { dg-error "   116 :error :gnu-packed cannot bind packed field to 'int&'" }
void a120(S &s) { decltype(take(s.i)) *p; }
void a121(S &s) { bool b = noexcept(take(s.i)); }  // { dg-error "   118 :error :gnu-packed cannot bind packed field to 'int&'" }
void a122(S &s) { const int (&r)[2] = s.a; const int (&q)[3] = s.m[1]; const P2 (&p)[2] = s.ap; }
void a123(S &s) { const auto &r = s.a; }
void a124(S &s) { takec(*(s.a + 1)); const int &r = *(s.a + 1); }
void a125(S &s) { take(*(s.a + 1)); take(*(s.m[1] + 1)); }
void a126(S &s) { std::max(s.a[0], s.i); two(s.a, s.a); }
void a127(S &s) { const auto &[x, y] = s.a; int z = x + y; }
void a128(S &s) { auto [x, y] = s.a; int z = x + y; }
// cpp-packed-ref-1224: a99929's k2.C (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, gnu++20), marked from our run on the
// cures: the review found our lines g++'s on every line but its findings, which the cures turned (each one the base a8b8a376e8
// misses or adds is a finding's)
