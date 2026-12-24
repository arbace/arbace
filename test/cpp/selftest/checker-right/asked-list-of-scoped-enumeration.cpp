enum class S : int { a, b }; struct P { int a; };
struct O { static int m(const P (&)[2]) { return 4; } static int q(const P &) { return 3; } };
#define T(e) if constexpr (requires { O::e; }) n++;
template <class I, class Q> static int run(I i) { int n = 0; S s = S::a; T(m({s})); T(m({P{1}})); T(m({{s}, {2}})); T(q({s})); return n; }
int main() { return run<int, int>(0); }
