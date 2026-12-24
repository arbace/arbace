namespace std { template <class T> struct rr { using type = T; }; template <class T> struct rr<T &> { using type = T; };
template <class T> constexpr typename rr<T>::type &&move(T &&t) noexcept { return static_cast<typename rr<T>::type &&>(t); }
template <class T> constexpr T &&forward(typename rr<T>::type &t) noexcept { return static_cast<T &&>(t); }
template <class T> constexpr const T &as_const(T &t) noexcept { return t; }
template <class T> constexpr T *addressof(T &r) noexcept { return __builtin_addressof(r); } }
typedef int al1 __attribute__((aligned(1)));
struct NT { int v; NT(int x) : v(x) {} NT(const NT &o) : v(o.v + 100) {} };
struct A { char c; NT n __attribute__((packed, aligned(4))); int i __attribute__((packed, aligned(4))); al1 ali __attribute__((packed)); int a[2] __attribute__((packed, aligned(4))); };
int g1(A &s) { return std::move(s.i); }  // { dg-error "cannot bind packed field" }
int g2(A &s) { return std::forward<int>(s.i); }  // { dg-error "cannot bind packed field" }
int g3(A &s) { return std::as_const(s.i); }  // { dg-error "cannot bind packed field" }
int *g4(A &s) { return std::addressof(s.i); }  // { dg-error "cannot bind packed field" }
int g5(A &a) { const NT &r = a.n; return r.v; }  // { dg-error "cannot bind packed field" }
int g6(const NT &); int g7(A &a) { return g6(a.n); }  // { dg-error "cannot bind packed field" }
int g8(A &s) { int &r = s.ali; return r; }
int g10(A &s) { const int &r = s.i; return r; }
struct C { char c; int i __attribute__((packed, aligned(4))); int a[2] __attribute__((packed, aligned(4))); };
constexpr int c5() { C s{1, 2, {3, 4}}; int &&r = static_cast<int &&>(s.i); s.i = 10; return r; }
constexpr int c18() { C s{1, 2, {3, 4}}; const int &r = static_cast<const int &>(s.i); s.i = 10; return r; }
constexpr int c2() { C s{1, 2, {3, 4}}; const int (&r)[2] = s.a; s.a[1] = 10; return r[1]; }
static_assert(c5() == 2 && c18() == 2 && c2() == 4, "");
// cpp-packed-ref-1224: a99929's findings 4, 6 and 7 at 9f94d99b6c (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin):
// std::move and its kin bind their parameter to the field, a packed member of a class copied by a constructor of its own binds no
// temporary, a typedef of alignment 1 makes no packed field, and a glvalue cast's temporary lives as long as the reference bound to it
