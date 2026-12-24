// Explicit specializations of function templates whose last parameter is a pack (cpp-narrow-targs-1224), [temp.expl.spec] with [temp.arg.explicit]/9: the
// pack takes the arguments that are left, extended by the ones deduced. One argument for a pack had been left out in silence, the primary called
// (`f<3>()` 1), and two had stopped the generator; a static member template's specialization had been refused. The output is g++ 15.2's and clang++ 23's.
extern "C" int printf(const char *, ...);
template <int... N> int f() { return 1; }
template <> int f<1, 2>() { return 2; }
template <> int f<3>() { return 3; }
template <> int f<>() { return 4; }
template <class T, int... N> int g(T) { return 5; }
template <> int g<int, 1, 2>(int) { return 6; }
template <> int g<int, 7>(int) { return 7; }
template <class... T> int h(T...) { return 8; }
template <> int h<int>(int, char) { return 9; }
template <> int h<int, long>(int, long) { return 10; }
template <> int h(char, char) { return 11; }
template <class R, class... T> R k(T *...) { return 12; }
template <> int k<int>(char *) { return 13; }
template <> int k<int, long>(long *) { return 14; }
struct S { template <int... N> static int m() { return 15; } };
template <> int S::m<4>() { return 16; }
struct U { template <int N> static int m() { return 17; } template <int... N> int n() { return 18; } };
template <> int U::m<4>() { return 19; }
template <> int U::n<4>() { return 20; }
int main() {
  char c = 0; long l = 0;
  printf("%d %d %d %d %d\n", f<>(), f<1, 2>(), f<3>(), f<1>(), f<1, 2, 3>());
  printf("%d %d %d %d\n", g<int, 1, 2>(0), g<int, 7>(0), g<int>(0), g(0));
  printf("%d %d %d %d %d\n", h(1, 'c'), h(1, 2l), h('a', 'b'), h(1), h(1, 2));
  printf("%d %d %d %d %d\n", k<int>(&c), k<int>(&l), k<int>(&c, &c), S::m<4>(), S::m<5>());
  U u;
  printf("%d %d %d %d\n", U::m<4>(), U::m<5>(), u.n<4>(), u.n<5>());
}
