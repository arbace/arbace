// A pack given in part, `h<int, int>(0)`, may go on, [temp.arg.explicit]/9: a parameter that names it is still deduced, and fails for an
// argument of another form; the code generator had taken `Tp<int, int> *` for it (cpp-guides-1225, a58e's b1).
extern "C" int printf(const char *, ...);
template <class... T> struct Tp { static constexpr int n = sizeof...(T); }; template <class T, class... U> struct Q { };
template <class... T> int h(Tp<T...> *) { return 1 + sizeof...(T); } template <class... T> int h(...) { return 0; }
template <class A, class... T> int k(Q<A, T...> *, A) { return 1 + sizeof...(T); } template <class A, class... T> int k(...) { return 0; }
template <class T> int m(Tp<T> *) { return 1; } template <class T> int m(...) { return 0; }
template <class... T> int p(int (*)(T...)) { return 1 + sizeof...(T); } template <class... T> int p(...) { return 0; }
template <class... T> int q(T *...) { return 1 + sizeof...(T); } template <class... T> int q(...) { return 0; }
template <int... N> struct S { }; template <int... N> int s(S<N...> *) { return 1 + sizeof...(N); } template <int... N> int s(...) { return 0; }
int f2(int, char) { return 0; } struct Dv : Tp<int, char, long> { };
int main() { Tp<int, int> t; Tp<int, int, char> u; Q<int, char, long> v; S<1, 2, 3> w; Dv d;
  printf("%d%d%d%d%d\n", h<int, int>(0), h<int, int>(&t), h<int, int>(&u), h<int>(nullptr), h<>(0));
  printf("%d%d%d %d%d\n", k<int, char>(0, 1), k<int, char>(&v, 1), k<int>(&v, 1), m<int>(0), h<int, char>(&d));
  printf("%d%d%d%d %d%d%d\n", p<int>(0), p<int>(f2), p<int, char>(f2), p<char>(f2), q<int>(0), s<1, 2>(0), s<1>(&w)); }
