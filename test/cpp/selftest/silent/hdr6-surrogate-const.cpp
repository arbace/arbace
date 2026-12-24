// cpp-headers-6-1224 (a58e's reading, finding 2): a surrogate call function's implicit object parameter takes the object's own
// qualifiers ([over.call.object]/2 with [over.match.funcs]/4): a const object's surrogates are its const conversion functions' alone
// (a58e's w-d5: `cc(1)` and `by(c)` 200, F2's, by g++ 15.2 and clang++; a requirement on a const object of a class whose one
// conversion is not const unsatisfied), a volatile one's its volatile ones'. Before, the object's const dropped first: 2 2 2 1.
extern "C" int printf(const char *, ...);
int t1(int x) { return x + 1; } int t2(double) { return 200; }
using F1 = int (*)(int); using F2 = int (*)(double);
struct C { operator F1() { return t1; } operator F2() const { return t2; } };
struct D { operator F1() { return t1; } };
struct V { operator F1() const volatile { return t1; } operator F2() const { return t2; } };
int by(const C &c) { return c(1); }
template <class T> concept Ca = requires(const T &t) { t(1); };
template <class T> concept Cm = requires(T &t) { t(1); };
int main() {
  const C cc; C c; volatile V vv; const V cv;
  printf("%d %d %d %d\n", cc(1), c(1), by(c), (int)Ca<D>);
  printf("%d requires non-const\n", (int)Cm<D>);
  printf("%d %d volatile\n", vv(1), cv(1));
}
