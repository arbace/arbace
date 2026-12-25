// cpp-member-var-tmpl-1225: a member variable template's specialization sees what is complete where it is used, not where the template stands.
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
struct base { template <class T, class A> static constexpr bool cc = requires { T(dv<A>()); }; template <class T, class A> static constexpr bool cc<T *, A> = requires { new T(dv<A>()); };
  template <class T> static constexpr int n = requires { sizeof(T); } ? 1 : 0; template <class T> static const int k = sizeof(T); static constexpr int own = n<int>; };
template <class X> struct tr : base { template <class T, class A> requires cc<T, A> static constexpr void construct(X &, T *p, A &&a) { p->a = a; } };
struct big { long a; big(long x) : a{x} {} }; struct al { };
int main() { big b(1); al a; tr<al>::construct(a, &b, 9L); static_assert(!base::cc<big, al>);
  printf("%d %d %d %d %d %ld\n", base::cc<big, long>, base::cc<big *, long>, base::n<big>, base::k<big>, base::own, b.a); }
