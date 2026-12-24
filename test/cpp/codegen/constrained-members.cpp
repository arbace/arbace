extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class T> concept Bg = sizeof(T) > 2;
template <class T> concept Vb = Bg<T> && sizeof(T) > 4;
template <class T> struct J {
  int m() requires (sizeof(T) > 2) { return 1; }
  int m() { return 2; }
  int n() { return 3; }
  int n() requires (sizeof(T) > 2) { return 4; }
  static int s() requires Bg<T> { return 5; }
  static int s() { return 6; }
  int o(int) requires Bg<T> { return 7; }
  int o(int) requires Vb<T> { return 8; }
  int o(int) { return 9; }
  int o(long) { return 10; }
};
template <class T> struct Out {
  int m() requires Bg<T>;
  int m();
  int m() requires Vb<T>;
  operator int() requires Bg<T> { return 20; }
  operator int() { return 21; }
  int operator+(int) requires Bg<T> { return 22; }
  int operator+(int) { return 23; }
};
template <class T> int Out<T>::m() { return 11; }
template <class T> int Out<T>::m() requires Bg<T> { return 12; }
template <class T> int Out<T>::m() requires Vb<T> { return 13; }
template <class T> struct Ct {
  int v;
  Ct(int) requires Bg<T> : v(1) {}
  Ct(int) : v(2) {}
  Ct() requires Bg<T> : v(3) {}
  Ct() : v(4) {}
  Ct(const Ct &) requires Bg<T> : v(5) {}
  Ct(const Ct &) : v(6) {}
};
template <class T> struct Vt { virtual int f() { return 30; } int f() requires Bg<T> { return 31; } };
template <class T> int all() {
  J<T> j; Out<T> o; Ct<T> a(1), b, c(a); Vt<T> v;
  P(j.m()); P(j.n()); P(J<T>::s()); P(j.o(1)); P(j.o(1l)); P(o.m()); P((int)o); P(o + 1); P(a.v); P(b.v); P(c.v); P(v.f());
  printf("\n"); return 0;
}
int main() { all<char>(); all<int>(); all<long>(); }
