// cpp-headers-6-1224 (a58e's reading, finding 1): an array temporary from a braced list ([dcl.init.list]/3.10 with [class.temporary]/4)
// has its elements destroyed, last to first, where the temporary's lifetime ends: bound to a parameter `T (&&)[N]` or `const T (&)[N]`
// at the end of the full-expression (a58e's x-a2 `copies`: g++ 15.2's and clang++'s 2011), read inside it before that end, lifetime-
// extended by a reference variable at its scope's end, in a conditional operand's arm under its flag, and extended by a static
// reference at exit. Before, never destroyed (11 for 2011): std::to_array({std::string(...), ...}) leaked.
extern "C" int printf(const char *, ...);
typedef decltype(sizeof 0) size_t;
struct Cc { static int n; Cc() { n++; } Cc(const Cc &) { n += 10; } Cc(Cc &&) { n += 100; } ~Cc() { n += 1000; } };
int Cc::n;
template <class T, size_t N> int f(T (&&)[N]) { return N; }
template <class T, size_t N> int g(const T (&)[N]) { return N; }
struct Last { ~Last() { printf("%d at exit\n", Cc::n); } } last;
int main() {
  { Cc c; Cc::n = 0; f({c, Cc()}); printf("%d copies\n", Cc::n); }
  { Cc::n = 0; g({Cc(), Cc(), Cc()}); printf("%d const param\n", Cc::n); }
  { Cc::n = 0; int k = (f({Cc(), Cc()}), Cc::n); printf("%d %d full expression\n", k, Cc::n); }
  { Cc::n = 0; { Cc (&&r)[2] = {Cc(), Cc()}; printf("%d extended in\n", Cc::n); } printf("%d extended out\n", Cc::n); }
  { Cc::n = 0; { const Cc (&r)[1] = {Cc()}; printf("%d const extended in\n", Cc::n); } printf("%d const extended out\n", Cc::n); }
  { Cc::n = 0; bool b = Cc::n == 0; int k = b ? f({Cc(), Cc()}) : 0; int j = !b ? f({Cc()}) : 1; printf("%d %d %d conditional\n", k, j, Cc::n); }
  { Cc::n = 0; static Cc (&&s)[2] = {Cc(), Cc()}; printf("%d static\n", Cc::n); }
  Cc::n = 0;
}
