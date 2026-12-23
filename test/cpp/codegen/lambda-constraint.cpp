// cpp-shared-ptr-1223: the constraints of a generic lambda, before and after its declarator: both had been dropped without a word;
// and a constrained placeholder, `[](Small auto)`, whose call operator had dropped out ("no operator()").
extern "C" int printf(const char *, ...);
template <class T> concept Small = sizeof(T) < 4;
template <class T, class U> concept Le = sizeof(T) <= sizeof(U);
template <class F, class A> concept Calls = requires(F f, A a) { f(a); };
template <class... F> struct over : F... { using F::operator()...; }; template <class... F> over(F...) -> over<F...>;
int f1(Small auto) { return 1; } int f1(...) { return 2; } int f3(const Small auto &) { return 1; } int f4(Le<int> auto, Small auto) { return 1; } int f4(...) { return 2; }
int main() {
  auto a = []<class T>(T) requires(sizeof(T) < 4) { return 1; }; auto b = []<class T> requires(sizeof(T) < 4) (T) { return 1; };
  auto d = [](auto x) requires Small<decltype(x)> { return 1; }; auto e = []<Small T>(T) { return 1; };
  printf("%d%d %d%d %d%d %d%d\n", (int)Calls<decltype(a), char>, (int)Calls<decltype(a), int>, (int)Calls<decltype(b), char>, (int)Calls<decltype(b), int>, (int)Calls<decltype(d), char>, (int)Calls<decltype(d), int>, (int)Calls<decltype(e), char>, (int)Calls<decltype(e), int>);
  over o{[]<class T>(T) requires(sizeof(T) < 4) { return 1; }, []<class T>(T) requires(sizeof(T) >= 4) { return 2; }}; printf("%d%d\n", o('a'), o(1));
  over q{[]<class T> requires(sizeof(T) < 4) (T) { return 1; }, [](auto) { return 2; }}; printf("%d%d\n", q('a'), q(1));
  auto u = [](Small auto) { return 1; }; auto v = [](Small auto x) { return 1; }; auto w = [](const Small auto &) { return 1; }; auto x = [](Le<int> auto) { return 1; };
#define R(l) (int)Calls<decltype(l), char>, (int)Calls<decltype(l), long>
  printf("%d%d %d%d %d%d %d%d\n", R(u), R(v), R(w), R(x)); printf("%d%d%d%d%d%d%d%d\n", f1('a'), f1(1), f3('a'), f4(1, 'a'), f4(1, 1), u('a'), v('a'), x(1));
}
