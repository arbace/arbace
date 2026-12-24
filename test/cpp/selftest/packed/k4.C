struct P2 { int x, y; }; struct __attribute__((packed)) S { char c; int i; int j; int a[2]; int m[2][3]; P2 pr; P2 ap[2]; char ca[4]; char cm[2][2]; bool b; int *p; const int ci = 1; volatile int vi; }; struct N { char c; int i; int a[2]; P2 pr; }; struct __attribute__((packed)) E2 { int v; }; struct __attribute__((packed)) H { char c; E2 e; E2 ea[2]; };
struct __attribute__((packed)) Bp { char c; int i; }; struct Dp : Bp { }; struct Mb { char c; Bp b __attribute__((packed)); P2 p __attribute__((packed)); }; struct Dn : P2 { int q; }; struct __attribute__((packed)) Md { char c; Dn d; }; struct Al { int i __attribute__((packed, aligned(4))); int j __attribute__((packed, aligned(8))); };
namespace std { typedef decltype(sizeof 0) size_t; template <class E> struct initializer_list { const E *b; size_t n; constexpr const E *begin() const { return b; } constexpr const E *end() const { return b + n; } }; template <class T> struct rr { using type = T; }; template <class T> struct rr<T &> { using type = T; }; template <class T> constexpr typename rr<T>::type &&move(T &&t) noexcept { return static_cast<typename rr<T>::type &&>(t); } template <class T> constexpr const T &max(const T &a, const T &b) { return a < b ? b : a; } template <class T> constexpr void swap(T &a, T &b) { T t = a; a = b; b = t; } }
void il(std::initializer_list<int>); void take(int &); void takec(const int &); template <class T> void fw(T &&t); template <class T> void two(const T &, const T &); template <class T> concept Ref = requires(T &t) { take(t.i); }; template <class T> concept CRef = requires(T &t) { takec(t.i); }; struct Ov { int f(int &); long f(const int &); int g(int &&); long g(const int &); }; struct Cx { Cx(int &); }; struct Cy { Cy(const int &); }; struct Cz { template <class T> Cz(T &&); };
namespace std { template <class T> constexpr T &&forward(typename rr<T>::type &t) noexcept { return static_cast<T &&>(t); } template <class T> const T &as_const(T &t) noexcept { return t; } template <class T> T *addressof(T &t) noexcept { return __builtin_addressof(t); } template <class T> void sink(T &&); }
void a1(S &s) { int &&r = std::move(s.i); }  // { dg-error "cannot bind packed field" }
void a2(S &s) { int x = std::move(s.i); }  // { dg-error "cannot bind packed field" }
void a3(S &s) { fw(std::move(s.i)); }  // { dg-error "cannot bind packed field" }
void a4(S &s) { fw(std::forward<int>(s.i)); }  // { dg-error "cannot bind packed field" }
void a5(S &s) { std::forward<int &>(s.i); }  // { dg-error "cannot bind packed field" }
void a6(S &s) { std::as_const(s.i); }  // { dg-error "cannot bind packed field" }
void a7(S &s) { std::addressof(s.i); }  // { dg-error "cannot bind packed field" }
void a8(S &s) { std::sink(s.i); }  // { dg-error "cannot bind packed field" }
void a9(S &s) { std::sink(s.c); std::move(s.c); }
void a10(S &s) { P2 p = std::move(s.pr); }  // { dg-error "cannot bind packed field" }
void a11(S &s) { std::move(s.p); }  // { dg-error "cannot bind packed field" }
void a12(N &s) { std::move(s.i); std::move(s.pr); int &&r = std::move(s).i; }
// (a99929's b1: no packed field, main's own static_cast of a const object's member, which g++ refuses; left out)
// (a99929's b2: no packed field, main's own static_cast of a volatile, which g++ refuses; left out)
void b3(S &s) { decltype(take(s.c)) *p; }  // { dg-error "no matching function for call" }
void b4(const S &s) { int &&r = static_cast<int &&>(s.i); }  // { dg-error "binding reference discards qualifiers" }
void b5(const S &s) { int &r = static_cast<int &>(s.i); }  // { dg-error "binding reference discards qualifiers" }
void b6(const Al &s) { int &&r = static_cast<int &&>(s.i); int z = r; }  // { dg-error "binding reference discards qualifiers" }
// cpp-packed-ref-1224: a99929's k4.C (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, gnu++20), marked from our run on the
// cures: the review found our lines g++'s on every line but its findings, which the cures turned (each one the base a8b8a376e8
// misses or adds is a finding's)
