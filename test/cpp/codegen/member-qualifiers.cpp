// Members defined outside their class template, by the qualifier's form: through macros, with a comparison in parentheses, through a
// default argument, to one of two specializations that differ by a constraint alone; conversion functions and parameter packs of
// other names; an array's bound from its definition ([temp.mem], [temp.spec.partial.member], [dcl.array]/7).
extern "C" int printf(const char *, ...);

#define NS n::
#define TT T
#define BP B<T *>
namespace n { template <class T> struct A { int f(); }; }
template <class T> int NS A<T>::f() { return 1; }
template <class T, class U> struct A { int f(); };
template <class T, class U> int A<TT, U>::f() { return 2; }
template <class T> struct B { int g(); operator int(); };
template <class T> struct B<T *> { int g(); operator int(); operator long(); };
template <class T> int BP::g() { return 3; }
template <class T> int B<T>::g() { return 4; }
template <class T> B<T *>::operator int() { return 5; }
template <class T> B<T *>::operator long() { return 6; }
template <class T> B<T>::operator int() { return 7; }

template <bool V, class T> struct C { int f(); };
template <class T> struct C<true, T> { int f(); };
template <class T> struct C<false, T *> { int f(); };
template <bool V, class T> int C<V, T>::f() { return 1; }
template <class T> int C<!false, T>::f() { return 2; }
template <class T> int C<(1 > 2), T *>::f() { return 3; }

struct Tag {};
template <class T, class G = Tag> struct D { int f(); };
template <class T> struct D<T, Tag> { int f(); struct I { int h(); }; };
template <class T> int D<T>::f() { return 3; }
template <class T> int D<T>::I::h() { return 4; }
template <class T, class G> int D<T, G>::f() { return 1; }

template <class T> concept Big = sizeof(T) > 2;
template <class T> struct E { int f(); };
template <Big T> struct E<T> { int f(); };
template <class T> requires Big<T> && (sizeof(T) > 4) struct E<T> { int f(); };
template <Big U> int E<U>::f() { return 2; }
template <class U> requires Big<U> && (sizeof(U) > 4) int E<U>::f() { return 3; }
template <class U> int E<U>::f() { return 1; }

template <class T, class... U> struct F;
template <class R, class... X> struct F<R(X...)> { static R call(R (*g)(X...), X...); };
template <class Ret, class... Args> Ret F<Ret(Args...)>::call(Ret (*g)(Args...), Args... a) { return g(a...); }
int add(int a, int b) { return a + b; }

template <class T> struct G { static int a[]; static const char s[]; };
template <class T> struct G<T *> { static int a[]; };
template <class T> int G<T>::a[] = {1, 2, 3};
template <class T> const char G<T>::s[] = "four";
template <class T> int G<T *>::a[] = {4, 5};

int main() {
  printf("%d %d\n", n::A<int>().f(), A<int, int>().f());
  printf("%d %d %d %ld %d\n", B<int *>().g(), B<int>().g(), (int)B<int *>(), (long)B<int *>(), (int)B<int>());
  printf("%d %d %d\n", C<false, int>().f(), C<true, int>().f(), C<false, int *>().f());
  printf("%d %d %d\n", D<int>().f(), D<int>::I().h(), D<int, char>().f());
  printf("%d %d %d\n", E<char>().f(), E<int>().f(), E<long>().f());
  printf("%d\n", F<int(int, int)>::call(add, 3, 4));
  printf("%d %d %d %d\n", (int)sizeof G<int>::a, (int)sizeof G<int>::s, (int)sizeof G<int *>::a, G<int *>::a[1]);
}
