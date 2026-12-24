// cpp-shared-ptr-1223: the constraints of a generic lambda, before and after its declarator: both had been dropped without a word;
// and a constrained placeholder, `[](Small auto)`, whose call operator had dropped out ("no operator()").
extern "C" int printf(const char *, ...);
template <class T> concept Small = sizeof(T) < 4;
template <class T, class U> concept Le = sizeof(T) <= sizeof(U);
template <class F, class A> concept Calls = requires(F f, A a) { f(a); };
template <class... F> struct over : F... { using F::operator()...; }; template <class... F> over(F...) -> over<F...>;
int f1(Small auto) { return 1; } int f1(...) { return 2; } int f3(const Small auto &) { return 1; } int f4(Le<int> auto, Small auto) { return 1; } int f4(...) { return 2; }
// The clause after the declarator sees the parameters, a pack among them, in a named template too; a constrained pack holds each argument
// to its concept, `Small auto...` and `<Small... T>`, and is more constrained than a bare one; a concept's arguments nest their brackets.
template <class T> concept Int = __is_same(T, int) || __is_same(T, long) || __is_same(T, char); template <class F, class... A> concept Can = requires(F f, A... a) { f(a...); };
namespace n { template <class A, class B> struct pair { A a; B b; }; template <class T, class P> concept Pr = sizeof(T) == sizeof(P); } template <class... T> concept All = (Small<T> && ...);
template <class... T> int p1(T... x) requires(sizeof...(x) > 1) { return 1; } int p1(...) { return 2; } template <class... T> int p2(T... x) requires(Int<decltype(x)> && ...) { return 1; } int p2(...) { return 2; }
template <class... T> int p3(int k, const T &...x) requires requires { (x + ... + k); } { return 1; } template <class T, class U> int p4(T x, const U &y) requires Le<decltype(x), decltype(y)> || Small<decltype((y))> { return x; }
template <Small... T> int k1(T...) { return 1; } int k1(...) { return 2; } int k2(Small auto... x) { return 1; } int k2(...) { return 2; } template <Le<int>... T> int k3(T...) { return 1; } int k3(...) { return 2; }
int k4(Small auto... x) { return 1; } int k4(auto... x) { return 2; } int k5(All auto... x) { return 1; } int k5(...) { return 2; } int ap(auto f) { return f(1, 2); }
void packs() {
  int c = 5; auto a = [](auto x) requires Small<decltype(x)> { return x; }; auto b = [c](auto x) requires Can<decltype(x), int> { return x(c); };
  auto d = [](auto... x) requires(sizeof...(x) > 1) { return (x + ...); }; auto e = [](auto... x) requires(Int<decltype(x)> && ...) { return 6; }; auto f = [](int b, auto &&...x) requires(sizeof...(x) == 2) { return b; };
  auto g = [](Small auto... x) { return (int)sizeof...(x); }; auto h = []<Small... T>(T... x) { return 1; }; auto i = [](const Le<int> auto &...x) { return 1; }; auto j = [](n::Pr<n::pair<int, int>> auto x) { return 4; };
  printf("%d %d %d %d%d %d\n", a('a'), b([](int k) { return k * 2; }), d(3, 4), e(3, 4L), e(), ap(d)); printf("%d%d %d%d %d%d %d%d\n", (int)Can<decltype(d), int>, (int)Can<decltype(d), int, int>, (int)Can<decltype(e), int, double>, (int)Can<decltype(f), int, int>, (int)Can<decltype(f), int, int, int>, (int)Can<decltype(a), int>, (int)Can<decltype(j), long>, (int)Can<decltype(j), int>);
  printf("%d%d %d%d %d%d\n", (int)Can<decltype(g), char, char>, (int)Can<decltype(g), char, long>, (int)Can<decltype(h), char, char>, (int)Can<decltype(h), char, long>, (int)Can<decltype(i), int, char>, (int)Can<decltype(i), int, long>);
  printf("%d%d %d%d %d %d\n", p1(1, 2), p1(1), p2(1, 2L), p2(1, 2.5), p3(1, 2, 3), p4(3, 4)); printf("%d%d %d%d %d%d %d%d %d%d\n", k1('a', 'b'), k1('a', 2), k2('a', 'b'), k2('a', 2), k3(1, 'a'), k3(1, 2L), k4('a', 'b'), k4('a', 2), k5('a', 'b'), k5('a', 2));
  over o{[](Small auto... x) { return 1; }, [](auto... x) { return 2; }}; printf("%d%d\n", o('a', 'b'), o('a', 2.5));
  // (a call operator template a using-declaration brings in is the derived class's for its object, as a plain one: ambiguous before)
  over p{[](auto) { return 3; }, [](double) { return 4; }, [](auto *) { return 5; }}; over r{[](Int auto) { return 1; }, [](double) { return 4; }}; printf("%d%d%d %d%d\n", p(1), p(1.0), p("x"), r(1), r(1.0));
}
int main() {
  packs();
  auto a = []<class T>(T) requires(sizeof(T) < 4) { return 1; }; auto b = []<class T> requires(sizeof(T) < 4) (T) { return 1; };
  auto d = [](auto x) requires Small<decltype(x)> { return 1; }; auto e = []<Small T>(T) { return 1; };
  printf("%d%d %d%d %d%d %d%d\n", (int)Calls<decltype(a), char>, (int)Calls<decltype(a), int>, (int)Calls<decltype(b), char>, (int)Calls<decltype(b), int>, (int)Calls<decltype(d), char>, (int)Calls<decltype(d), int>, (int)Calls<decltype(e), char>, (int)Calls<decltype(e), int>);
  over o{[]<class T>(T) requires(sizeof(T) < 4) { return 1; }, []<class T>(T) requires(sizeof(T) >= 4) { return 2; }}; printf("%d%d\n", o('a'), o(1));
  over q{[]<class T> requires(sizeof(T) < 4) (T) { return 1; }, [](auto) { return 2; }}; printf("%d%d\n", q('a'), q(1));
  auto u = [](Small auto) { return 1; }; auto v = [](Small auto x) { return 1; }; auto w = [](const Small auto &) { return 1; }; auto x = [](Le<int> auto) { return 1; };
#define R(l) (int)Calls<decltype(l), char>, (int)Calls<decltype(l), long>
  printf("%d%d %d%d %d%d %d%d\n", R(u), R(v), R(w), R(x)); printf("%d%d%d%d%d%d%d%d\n", f1('a'), f1(1), f3('a'), f4(1, 'a'), f4(1, 1), u('a'), v('a'), x(1));
}
