// Explicit specializations of function templates by their template arguments (cpp-spec-key-1224), [temp.over.link], [temp.expl.spec]: two of one type are
// two functions, `template <> int S::n<int>()` and `S::n<bool>()` (the second had taken the first's place in silence: S().n<int>() 11 for 10), of a member,
// static, const, operator, conversion and constructor template, of a namespace's by a qualified name, of a class template's members; an ordinary function
// of the name stays apart. `template <class T, T V>`'s and an auto parameter's arguments with their types. The output is g++ 15.2's and clang++ 23's.
// one signature, two specializations: each its own
extern "C" int printf(const char *, ...);
struct S {
  template <class T> int n() { return 300; }
  template <int N> static int m() { return 100; }
  template <class T> int c() const { return 301; }
  template <class T> int c() { return 302; }
  template <class T> operator T *() { return 0; }
  template <class T> int operator()(int) { return 303; }
  template <class T, int N = 0> int p(T) { return 304; }
  int q() { return 305; }
  template <class T> int q() { return 306; }
  template <int N> int r();
  int k;
  template <class T> S(T *, int) : k(307) {}
  S() : k(0) {}
};
template <> int S::n<int>() { return 10; }
template <> int S::n<bool>() { return 11; }
template <> int S::m<4>() { return 12; }
template <> int S::m<5>() { return 13; }
template <> int S::c<int>() const { return 14; }
template <> int S::c<bool>() const { return 15; }
template <> int S::c<int>() { return 16; }
template <> int S::c<long>() { return 17; }
static int g1, g2;
template <> S::operator int *() { return &g1; }
template <> S::operator const int *() { return &g2; }
template <> int S::operator()<int>(int) { return 18; }
template <> int S::operator()<bool>(int) { return 19; }
template <> int S::p<int, 1>(int) { return 20; }
template <> int S::p<int, 2>(int) { return 21; }
template <> int S::q<int>() { return 22; }
template <> int S::q<bool>() { return 23; }
template <> int S::r<1>();
template <> int S::r<2>();
template <> int S::r<2>() { return 24; }
template <> int S::r<1>() { return 25; }
template <> S::S(int *, int) : k(26) {}
template <> S::S(bool *, int) : k(27) {}
namespace N { template <class T> int f() { return 400; } template <class T, int M = 0> int h(T) { return 401; } int i(int) { return 402; } template <class T> int i(T) { return 403; } }
template <> int N::f<int>() { return 30; }
template <> int N::f<bool>() { return 31; }
template <> int N::h<int, 1>(int) { return 32; }
template <> int N::h<int, 2>(int) { return 33; }
template <> int N::i(int) { return 34; }
template <class T> struct A { template <class U> int g() { return 500; } template <class U> static int s() { return 501; } int o() { return 502; } };
template <> template <> int A<int>::g<int>() { return 40; }
template <> template <> int A<int>::g<bool>() { return 41; }
template <> template <> int A<bool>::g<int>() { return 42; }
template <> template <class U> int A<char>::g() { return 43; }
template <> template <> int A<int>::s<int>() { return 44; }
template <> template <> int A<int>::s<long>() { return 45; }
template <> int A<int>::o() { return 46; }
template <> int A<bool>::o() { return 47; }
template <class T, T V> int v() { return 600; }
template <> int v<int, 3>() { return 50; }
template <> int v<long, 3>() { return 51; }
template <class T, T V> struct H { static const int v = 601; };
template <> struct H<int, 0> { static const int v = 52; };
template <> struct H<long, 0> { static const int v = 53; };
template <auto V> int a() { return 602; }
template <> int a<3>() { return 54; }
template <> int a<true>() { return 55; }
template <> int a<3u>() { return 56; }
int main() {
  S s; const S t; bool b = 0; long l = 0;
  printf("n %d %d %d\n", s.n<int>(), s.n<bool>(), s.n<char>());
  printf("m %d %d %d\n", S::m<4>(), S::m<5>(), S::m<6>());
  printf("c %d %d %d %d %d %d\n", t.c<int>(), t.c<bool>(), t.c<long>(), s.c<int>(), s.c<long>(), s.c<bool>());
  int *ip = s; const int *cp = s; long *lp = s;
  printf("conv %d %d %d\n", ip == &g1, cp == &g2, lp == 0);
  printf("op %d %d %d\n", s.operator()<int>(1), s.operator()<bool>(1), s.operator()<long>(1));
  printf("p %d %d %d %d\n", s.p(1), s.p<int, 1>(1), s.p<int, 2>(1), s.p<int>(1));
  printf("q %d %d %d %d\n", s.q(), s.q<int>(), s.q<bool>(), s.q<long>());
  printf("r %d %d\n", s.r<1>(), s.r<2>());
  printf("ctor %d %d %d\n", S((int *)0, 1).k, S(&b, 1).k, S(&l, 1).k);
  printf("N %d %d %d %d %d %d %d %d\n", N::f<int>(), N::f<bool>(), N::f<long>(), N::h(1), N::h<int, 1>(1), N::h<int, 2>(1), N::i(1), N::i<>(1));
  printf("A %d %d %d %d %d\n", A<int>().g<int>(), A<int>().g<bool>(), A<bool>().g<int>(), A<char>().g<int>(), A<int>().g<long>());
  printf("A %d %d %d %d %d %d\n", A<int>::s<int>(), A<int>::s<long>(), A<int>::s<bool>(), A<int>().o(), A<bool>().o(), A<long>().o());
  printf("v %d %d %d %d\n", v<int, 3>(), v<long, 3>(), v<int, 4>(), v<char, 3>());
  printf("H %d %d %d\n", H<int, 0>::v, H<long, 0>::v, H<int, 1>::v);
  printf("a %d %d %d %d\n", a<3>(), a<true>(), a<3u>(), a<3l>());
}
