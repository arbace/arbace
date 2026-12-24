// cpp-diff-3-1223: a trailing return type's decltype that expands the function's parameter pack, `-> decltype(cn(p, fw<As>(as)...))`,
// std::mem_fn's: the specialization is viable where the call is well-formed, in a requirement and in a call.
extern "C" int printf(const char *, ...);
template <class T> T &&fw(T &a) { return (T &&)a; } template <class... T> int cn(T &&...) { return sizeof...(T); }
template <class... As> auto f1(As &&...as) -> decltype(cn(1, fw<As>(as)...)) { return cn(1, fw<As>(as)...); }
struct S1 { int p = 1; template <class... As> auto f2(As &&...as) -> decltype(cn(1, fw<As>(as)...)) { return cn(1, fw<As>(as)...);
} template <class... As> auto f3(As &&...as) const -> decltype(cn(p, fw<As>(as)...)) { return cn(p, fw<As>(as)...); }
template <class... As> auto f4(As &&...as) -> decltype(cn(as...)) { return cn(as...); }
template <class A> auto f5(A &&a) -> decltype(cn(p, fw<A>(a))) { return cn(p, fw<A>(a)); }
template <class... A> auto f6(A... a) -> decltype(cn(p, a...)) { return cn(p, a...); } };
template <class X> struct S2 { int p = 1;
template <class... As> auto f2(As &&...as) -> decltype(cn(1, fw<As>(as)...)) { return cn(1, fw<As>(as)...); }
template <class... As> auto f3(As &&...as) const -> decltype(cn(p, fw<As>(as)...)) { return cn(p, fw<As>(as)...); } };
template <class T> int go(T &s) { return requires { s.f3(1, 2); } + 2 * requires { s.f3(1); } + 4 * requires { s.f2(1); }
+ 8 * requires { s.f3(); }; }
int main() {
  S1 s; S2<int> t; printf("%d %d %d %d %d\n", go(s), go(t), requires { f1(1, 2); }, requires { s.f4(1, 2); }, requires { s.f5(1);
      }); printf("%d\n", f1(1, 2)); printf("%d\n", s.f2(1, 2)); printf("%d\n", s.f4(1, 2)); printf("%d\n", s.f5(1)); printf("%d\n",
      s.f6(1, 2)); printf("%d\n", s.f3(1, 2)); }
