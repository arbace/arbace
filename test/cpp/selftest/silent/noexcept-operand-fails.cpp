// [temp.deduct.general]/7: a noexcept-specifier is no part of what is substituted: what fails in a candidate that its operand asks, or in the types
// that such a candidate's constraints may name, drops no constructor; and no object is made of the bytes of another class's (cpp-struct-bind-1225).
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept;
template <class T, class U> concept same = __is_same(T, U);
template <class T, class U> concept conv = requires { static_cast<U>(dv<T>()); };
template <class T, unsigned long N> T *beg(T (&a)[N]) { return a; } template <class T, unsigned long N> T *fin(T (&a)[N]) { return a + N; }
struct P { int *b, *e; }; int *beg(P &p) { return p.b; } int *fin(P &p) { return p.e; } P mk(int *a) { return {a, a + 2}; }
template <class R> using it = decltype(beg(dv<R &>())); template <class T> using deref = decltype(*dv<T &>());
template <class X> auto ok(X, int) -> decltype(dv<X &>().gone()); template <class X> int ok(X, long) noexcept { return 1; }
template <class I> struct S { using val = deref<I>; I b, e;
  S(conv<I> auto x, I y) noexcept(noexcept(I(x))) : b(x), e(y) { }
  template <class R> requires (!same<R, S>) && conv<it<R>, I> S(R &&r) noexcept(noexcept(S(beg(r), fin(r)))) : S(beg(r), fin(r)) { } };
template <class R> S(R &&) -> S<it<R>>;
template <class I> struct Q { I b, e; template <class R> Q(R &r) noexcept(noexcept(ok(r, 1))) : b(beg(r)), e(fin(r)) { } };
int main() { int a[3] = {1, 2, 3}; long l[2] = {4, 5}; P p = mk(a); auto s = S(a); auto t = S(p); S<long *> u(l); Q<int *> q(a), v(p);
  printf("%d %d %d %d %d\n", (int)(s.e - s.b), (int)(t.e - t.b), (int)(u.e - u.b), (int)(q.e - q.b), (int)(v.e - v.b)); printf("%d %d %ld %d %d\n", *s.b, *t.b, *u.b, noexcept(Q<int *>(p)), noexcept(S<int *>(a))); }
