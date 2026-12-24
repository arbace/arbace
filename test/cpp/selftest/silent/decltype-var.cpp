// cpp-null-const-1224: a namespace-scope variable in a dependent decltype, `L <mangled-name> E` in the function template's name;
// before, gen refused it ("a dependent decltype's variable N")
extern "C" int printf(const char *, ...);
constexpr int N = 0;
int G = 3;
template <class T> auto e2(T p) -> decltype(p + N, 1) { return 1; }
template <class T> auto e3(T p) -> decltype(p + G, 1) { return 2; }
int main() { printf("%d %d\n", e2(5), e3(4)); }
