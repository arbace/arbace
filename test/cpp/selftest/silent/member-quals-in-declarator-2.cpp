// cpp-right-1225: the same: noexcept there, a first parameter that is a pointer to member, members defined outside their class template (a32a's
// and a75a's reading)
extern "C" int printf(const char *, ...);
struct S { int (*a() const noexcept)(int) { return nullptr; } int (*b() const noexcept(false))(int) { return nullptr; } int (*c() noexcept(sizeof(int) == 4))(int) { return nullptr; } int d() noexcept(sizeof(int) == 4) { return 1; } };
int (*f() noexcept)(int);
struct C { int a[2] = {1, 2}; int w(int C::*(*q)(int)) const { return 5; } int w(int C::*(*q)(int)) { return 6; } int (C::*m() const)(int) { return &C::h; } int h(int x) { return a[1] + x; } };
template <class T, class U> struct Z { T x[2]{}; T (&at())[2]; const T (&at() const)[2]; int (*g() const)(int); U (Z<T, U>::*p() const)(int); U q(int i) { return i + x[0]; } };
template <class T, class U> T (&Z<T, U>::at())[2] { x[0] = 1; return x; } template <class T, class U> const T (&Z<T, U>::at() const)[2] { return x; }
int id(int i) { return i; } template <class T, class U> int (*Z<T, U>::g() const)(int) { return id; } template <class T, class U> U (Z<T, U>::*Z<T, U>::p() const)(int) { return &Z<T, U>::q; }
int main() {
  S s; printf("%d%d%d%d%d\n", noexcept(s.a()), noexcept(s.b()), noexcept(s.c()), noexcept(s.d()), noexcept(f()));
  C c; const C k; printf("%d %d %d\n", k.w(0), c.w(0), (c.*k.m())(3));
  const Z<int, long> z; Z<int, long> y; printf("%d %d %d\n", y.at()[0], z.at()[0], z.g()(4)); printf("%ld\n", (y.*z.p())(6));
}
