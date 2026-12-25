// The template-heads of a definition outside its class, written by a macro: <valarray>'s operators.
extern "C" int printf(const char *, ...);

template <class T> struct V {
  T a;
  V &operator+=(const V &);
  V &operator+=(const T &);
  V operator-() const;
  operator int() const;
  V();
  V(T);
  ~V();
  static T s;
  struct In;
  template <class D> V &operator-=(const D &);
  template <class U> struct M { int g(); };
  int k(int);
};
#define OP(_Op) \
  template <class _Tp> inline V<_Tp> &V<_Tp>::operator _Op##=(const V<_Tp> &v) { a _Op##= v.a; return *this; } \
  template <class _Tp> inline V<_Tp> &V<_Tp>::operator _Op##=(const _Tp &v) { a _Op##= v; return *this; }
#define UN(_Op) template <class _Tp> inline V<_Tp> V<_Tp>::operator _Op() const { return V(_Op a); }
#define CONV(R) template <class _Tp> V<_Tp>::operator R() const { return (R)a * 2; }
#define CTORS template <class _Tp> V<_Tp>::V() : a(7) {} template <class _Tp> V<_Tp>::V(_Tp x) : a(x) {}
#define DTOR template <class _Tp> V<_Tp>::~V() { n++; }
#define STAT(x) template <class _Tp> _Tp V<_Tp>::s = x;
#define NEST template <class _Tp> struct V<_Tp>::In { _Tp q; int k() { return sizeof(_Tp) + q; } };
#define TMEM(_Op) template <class _Tp> template <class _D> inline V<_Tp> &V<_Tp>::operator _Op##=(const _D &d) { a _Op##= d.a * 10; return *this; }
#define DEEP template <class _Tp> template <class _U> int V<_Tp>::M<_U>::g() { return sizeof(_Tp) * 10 + sizeof(_U); }
#define TT template <class T>
#define SPEC template <>
int n;
OP(+)
UN(-)
CONV(int)
CTORS
DTOR
STAT(41)
NEST
TMEM(-)
DEEP

// the head alone, or a part of it
template <class T, int N = 1> struct W { int f(); int g(); int h(T); };
template <class T> struct W<T *, 3> { int f(); };
#define HEAD2 template <class A, int B>
#define PARS class A, int B
HEAD2 int W<A, B>::f() { return 100 + B; }
template <PARS> int W<A, B>::g() { return 200 + B; }
template <class A, int B> int W<A, B>::h(A) { return 300 + B; }
TT int W<T *, 3>::f() { return 400; }
SPEC int W<char, 5>::f() { return 500; }
SPEC int W<char, 5>::h(char) { return 600; }
TT int fr(T) { return 1; }
SPEC int fr(int) { return 2; }
SPEC int fr<long>(long) { return 3; }

// two of one name that their constraints tell apart
template <class T> concept Big = sizeof(T) > 2;
#define BIG template <Big T>
template <class T> struct C { int f(); };
BIG struct C<T> { int f(); };
TT int C<T>::f() { return 1; }
BIG int C<T>::f() { return 2; }

int main() {
  {
    V<int> a, b(2);
    a += b;
    a += 5;
    V<int> c = -a;
    c -= b;
    printf("%d %d %d %d\n", a.a, c.a, (int)c, V<int>::s);
    V<char>::In i;
    i.q = 3;
    printf("%d %d\n", i.k(), V<int>::M<short>().g());
  }
  printf("%d\n", n);
  printf("%d %d %d\n", W<int>().f(), W<int, 2>().g(), W<int>().h(1));
  printf("%d %d %d %d\n", W<int *, 3>().f(), W<char, 5>().f(), W<char, 5>().h('a'), W<char, 5>().g());
  printf("%d %d %d\n", fr('a'), fr(1), fr(1L));
  printf("%d %d\n", C<char>().f(), C<int>().f());
}
